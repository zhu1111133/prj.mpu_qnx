SECTIONS
{
        . = 0x00000000;
        .rodata : {
                KEEP(*(.boardid_layout_LSB))
                KEEP(*(.boardid_layout_MSB))
        }
        /DISCARD/ : {
        *(.commnet)
        *(.symtab)
        *(.strtab)
        *(.shstrtab)
        *(.note.gnu.propert)
        *(.text)
        *(.data)
        *(.iplt)
        *(.got)
        *(.note.gnu.property)
        *(.rela.dyn)
        *(.rela.got)
        *(.rela.iplt)
        *(.bss)
        *(.got.plt)
    }
 
}
