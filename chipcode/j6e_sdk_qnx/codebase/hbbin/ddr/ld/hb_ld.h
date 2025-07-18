/**
 * @file        hb_ld.h
 * @brief       header file for linker generate
 * @details     For compatibility with multiple platforms, include macro define and so on
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef HB_LD_H_
#define HB_LD_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include<generated/autoconf.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#ifdef __aarch64__
#define STRUCT_ALIGN	8
#else
#define STRUCT_ALIGN	4
#endif

/*
 * .rela.dyn needs to come after .data for the read-elf utility to parse
 * this section correctly.
 */
#ifdef __aarch64__
#define RELA_DYN_NAME		.rela.dyn
#define RELOC_SECTIONS_PATTERN	*(.rela*)
#else
#define RELA_DYN_NAME		.rel.dyn
#define RELOC_SECTIONS_PATTERN	*(.rel*)
#endif

#ifdef CONFIG_FVP
#define STACK_SIZE		0x1000
#else
#define STACK_SIZE		0x0
#endif

#define RELA_SECTION					\
	RELA_DYN_NAME : ALIGN(STRUCT_ALIGN) {		\
		__RELA_START__ = .;			\
		RELOC_SECTIONS_PATTERN			\
		__RELA_END__ = .;			\
	}

// SP aligned to a 16-byte boundary
#define STACK_SECTION					\
	.stack (NOLOAD) : { /* NOLINT */		\
		. = ALIGN(16);				\
		__STACK_START = .;			\
		. = . + STACK_SIZE;			\
		. = ALIGN(16);				\
		__STACK_END = .;			\
	}

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif // HB_LD_H_
