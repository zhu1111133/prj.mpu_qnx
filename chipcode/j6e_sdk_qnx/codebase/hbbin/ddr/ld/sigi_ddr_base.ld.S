#include <hb_tables_defs.h>
#include <hb_module.h>
#include "hb_ld.h"

ENTRY(ddr_entrypoint)

MEMORY {
    SRAM(rwx) : ORIGIN = CONFIG_TEXT_BASE, LENGTH = CONFIG_LD_LENGTH
}
SECTIONS {
    . = ORIGIN(SRAM);
    ASSERT(. == ALIGN(PAGE_SIZE),
           "DDR_START address is not aligned on a page boundary.")
    __DDR_START__ = .;
    .text : {
        . = ALIGN(8);
	__TEXT_START__ = .;
	*hobot_ddr_entrypoint.o(.text*)
        *(.text)
        *(.text*)
	__TEXT_END__ = .;
    } >SRAM
    .hb_module : ALIGN(1) SUBALIGN(1) {
        KEEP(*(.hb_module))
    } >SRAM
    .rodata : {
        __RODATA_START__ = .;
        *(.rodata*)
        . = ALIGN(8);
        __GOT_START__ = .;
        *(.got)
        __GOT_END__ = .;
        . = ALIGN(8);
        __RODATA_END__ = .;
    } >SRAM
    .data : {
        . = ALIGN(8);
        __data_start = .;
        *(.data*)
        . = ALIGN(4);
        __data_end = .;
    } >SRAM

    RELA_SECTION >SRAM

    .bss : {
        . = ALIGN(8);
        __bss_start = .;
        *(.bss)
        *(.bss*)
        *(.noinit)
        *(.noinit*)
        *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
    } >SRAM

    STACK_SECTION >SRAM

    . = ALIGN(PAGE_SIZE);
    ASSERT(. == ALIGN(PAGE_SIZE),
           "DDR_END address is not aligned on a page boundary.")
    __DDR_END__ = .;
    __DDR_LIMIT__ = CONFIG_TEXT_BASE + CONFIG_LD_LENGTH;
    ASSERT(. <= __DDR_LIMIT__, "DDR image has exceeded its limit.")
}
