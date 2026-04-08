#!/usr/bin/env python3
import sys
import os
from elftools.elf.elffile import ELFFile
from elftools.dwarf.descriptions import describe_form_class
from elftools.dwarf.dwarf_expr import DWARFExprParser

# param list
VARIABLES = [
    "Fls_Config",
    "Fls_ModeConfig",
    "Fls_SectorConfig",
    "Fls_LldConfig",
    "Fls_SectorCfgHwAddress",
    "Fls_SectorCfgEndAddr",
    "Fls_SectorCfgSize",
    "Fls_SectorCfgPageSize",
    "Fls_SectorCfgFlag",
    "Fls_FlashConfig",
    "Fls_XspiConfig",
    "Fls_FlashInfor",
    "DsCfg",
    "Fls_FlashTable",
]

# cfg output path
OUTPUT_DIR = "out"

# for system bit width
SYSTEM_32BIT = 4
SYSTEM_64BIT = 8


# ---------------------------------------------------------
# ELF helpers
# ---------------------------------------------------------
def find_symbol(elf, name):
    symtab = elf.get_section_by_name(".symtab")
    if not symtab:
        raise RuntimeError("No .symtab found")

    for sym in symtab.iter_symbols():
        if sym.name == name or sym.name.startswith(name + ".."):
            return sym["st_value"], sym["st_size"]
    raise RuntimeError(f"Symbol '{name}' not found")


def read_elf_memory(elf, addr, size):
    for seg in elf.iter_segments():
        if seg["p_type"] != "PT_LOAD":
            continue
        start = seg["p_vaddr"]
        end = start + seg["p_filesz"]
        if start <= addr < end:
            off = addr - start
            return seg.data()[off: off + size]
    raise RuntimeError(f"Address 0x{addr:x} not mapped")


# ---------------------------------------------------------
# DWARF helpers
# ---------------------------------------------------------
def resolve_type(die):
    while die.tag in (
                "DW_TAG_typedef",
                "DW_TAG_const_type",
                "DW_TAG_volatile_type"
                ):
        die = die.get_DIE_from_attribute("DW_AT_type")
    return die


def get_type_size(die):
    die = resolve_type(die)
    if die.tag == "DW_TAG_pointer_type":
        return SYSTEM_32BIT  # system bit width
    if "DW_AT_byte_size" in die.attributes:
        return die.attributes["DW_AT_byte_size"].value
    raise RuntimeError(f"Type '{die.tag}' has no byte size")


def get_member_offset(attr, dwarfinfo):
    form = describe_form_class(attr.form)
    if form == "constant":
        return attr.value
    if form in ("exprloc", "block"):
        parser = DWARFExprParser(dwarfinfo.structs)
        ops = parser.parse_expr(attr.value)
        for op in ops:
            if op.op_name == "DW_OP_plus_uconst":
                return op.args[0]
            if op.op_name == "DW_OP_constu":
                return op.args[0]
        raise RuntimeError(
                        f"Unsupported DWARF expr for member "
                        f"offset: {[op.op_name for op in ops]}"
                        )
    raise RuntimeError(
                    f"Unsupported DW_AT_data_member_location "
                    f"form: {form}"
                    )


def flatten_type(die, dwarfinfo, base_offset=0, prefix=""):
    die = resolve_type(die)
    items = []

    if die.tag == "DW_TAG_structure_type":
        for child in die.iter_children():
            if child.tag != "DW_TAG_member":
                continue
            name = child.attributes["DW_AT_name"].value.decode()
            offset = get_member_offset(
                    child.attributes["DW_AT_data_member_location"],
                    dwarfinfo)
            mtype = child.get_DIE_from_attribute("DW_AT_type")
            items += flatten_type(
                                mtype,
                                dwarfinfo,
                                base_offset + offset,
                                f"{prefix}.{name}" if prefix else name)

    elif die.tag == "DW_TAG_array_type":
        elem_type = die.get_DIE_from_attribute("DW_AT_type")
        elem_size = get_type_size(elem_type)
        length = 1
        for child in die.iter_children():
            if child.tag == "DW_TAG_subrange_type":
                if "DW_AT_count" in child.attributes:
                    length = child.attributes["DW_AT_count"].value
                elif "DW_AT_upper_bound" in child.attributes:
                    length = child.attributes["DW_AT_upper_bound"].value + 1
        for i in range(length):
            items += flatten_type(
                                elem_type,
                                dwarfinfo,
                                base_offset + i * elem_size,
                                f"{prefix}[{i}]")
    else:
        size = get_type_size(die)
        items.append({
                    "name": prefix,
                    "offset": base_offset,
                    "size": size})
    return items


def find_variable_die(dwarfinfo, var_name):
    for cu in dwarfinfo.iter_CUs():
        for die in cu.iter_DIEs():
            if die.tag == "DW_TAG_variable" and "DW_AT_name" in die.attributes:
                if die.attributes["DW_AT_name"].value.decode() == var_name:
                    return die
    raise RuntimeError(f"DWARF variable '{var_name}' not found")


# ---------------------------------------------------------
# Main
# ---------------------------------------------------------
def main():
    if len(sys.argv) != 2:
        print("Usage: python mcu_elf2bin.py mcu.elf")
        sys.exit(1)

    elf_path = sys.argv[1]

    if not os.path.exists(OUTPUT_DIR):
        os.makedirs(OUTPUT_DIR)

    with open(elf_path, "rb") as f:
        elf = ELFFile(f)
        dwarfinfo = elf.get_dwarf_info()

        for var_name in VARIABLES:
            try:
                var_addr, var_size = find_symbol(elf, var_name)
                var_die = find_variable_die(dwarfinfo, var_name)
                type_die = var_die.get_DIE_from_attribute("DW_AT_type")
                items = flatten_type(type_die, dwarfinfo)

                out_file = os.path.join(OUTPUT_DIR, f"{var_name}.bin")
                with open(out_file, "wb") as out:
                    for it in items:
                        data = read_elf_memory(
                                    elf,
                                    var_addr + it["offset"],
                                    it["size"]
                                    )
                        out.write(data)

                print(
                    f"[+] {var_name} written to "
                    f"{out_file} ({len(items)} members)")

            except Exception as e:
                print(f"[!] Skipped {var_name}: {e}")


if __name__ == "__main__":
    main()
