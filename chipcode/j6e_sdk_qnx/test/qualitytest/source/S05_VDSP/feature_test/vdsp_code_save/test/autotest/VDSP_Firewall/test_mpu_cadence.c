
/*
 * Copyright (c) 2019 by Cadence Design Systems, Inc.  ALL RIGHTS RESERVED.
 * These coded instructions, statements, and computer programs are the
 * copyrighted works and confidential proprietary information of
 * Cadence Design Systems Inc.  They may be adapted and modified by bona fide
 * purchasers for internal use, but neither the original nor any adapted
 * or modified version may be disclosed or distributed to third parties
 * in any manner, medium, or form, in whole or in part, without the prior
 * written consent of Cadence Design Systems Inc.  This software and its
 * derivatives are to be executed solely on products incorporating a Cadence
 * Design Systems processor.
 */
/* main.c -- Example main program
 *
 * This program provides both an example and a useful utility for configuring the MPU.
 * Refer to Xtensa System Software Reference Manual for more information on MPU.
 *
 * The program first configures MPU entries to match an example memory map.
 * The maps before and after are printed using a utility function.
 * Finally, code is generated to the file mpu_map.c which configures MPU at boot time.
 *
 * See the README.txt file for more information.
 */

#include <stdio.h>
#include <stdlib.h>
#include <xtensa/config/core.h>
#include <xtensa/hal.h>
#include <xtensa/core-macros.h>
#include <xtensa/xtensa-versions.h>

// UNCOMMENT to use our sample memory definitions. See README.txt for instructions
// #define USE_SAMPLE_MEMORIES

xthal_MPU_entry map[XCHAL_MPU_ENTRIES];

/* printable strings for MPU attributes */

struct
{
    const char *short_name;
    const char *long_name;
} attribute_info[16] =
{
{ "NONE", "0x0 no access" },
{ "INVALID", "0x1 Not a valid attribute value" },
{ "INVALID", "0x2 Not a valid attribute value" },
{ "INVALID", "0x3 Not a valid attribute value" },
{ "R", "0x4 Kernel read, User no access" },
{ "RX", "0x5 Kernel read/execute, User no access" },
{ "RW", "0x6 Kernel read/write, User no access" },
{ "RWX", "0x7 Kernel read/write/execute, User no access" },
{ "Ww", "0x8 Kernel write, User write" },
{ "RWrwx", "0x9 Kernel read/write , User read/write/execute" },
{ "RWr", "0xA Kernel read/write, User read" },
{ "RWXrx", "0xB Kernel read/write/execute, User read/execute" },
{ "Rr", "0xC Kernel read, User read" },
{ "RXrx", "0xD Kernel read/execute, User read/execute" },
{ "RWrw", "0xE Kernel read/write, User read/write" },
{ "RWXrwx", "0xF Kernel read/write/execute, User read/write/execute" } };

/*  return long access rights description  */
const char *mpu_access_long(int access_idx)
{
    if (access_idx < 0 || access_idx > 15)
        return "Index out of range";
    return attribute_info[access_idx].long_name;
}

/*  return short access rights description  */
const char *mpu_access_short(int access_idx)
{
    if (access_idx < 0 || access_idx > 15)
        return "Index out of range";
    return attribute_info[access_idx].short_name;
}


void dump_mpu_map(xthal_MPU_entry *map)
{
    int ret;
    int i = 0;

    printf("Alignment:  %d\n", XCHAL_MPU_ALIGN);

    printf("#   AS        AT       VALID  START        ACCESS  DEV   MEMTYPE    \n");

    for (i = 0; i < XCHAL_MPU_ENTRIES; ++i)
    {
        int memtype = XTHAL_MPU_ENTRY_GET_MEMORY_TYPE(map[i]);
        int access = XTHAL_MPU_ENTRY_GET_ACCESS(map[i]);
        char device =  xthal_is_device(memtype)? 'Y' : 'N';

        if (XTHAL_MPU_ENTRY_GET_VALID(map[i]))
        {
            printf("%2.2d: %08.8x  %08.8x  %s     %08.8x  %8s   %c    %08.8x\n", i, map[i].as, map[i].at,
                    (XTHAL_MPU_ENTRY_GET_VALID(map[i]) ? "Y" : "N"),
                    XTHAL_MPU_ENTRY_GET_VSTARTADDR(map[i]),
                    mpu_access_short(access),
                    device,
                    memtype);

//            printf("AS %08.8x  AT %08.8x\n", map[i].as, map[i].at);
// Use for debugging
        }
    }
}

void save_mpu_map(const char *filename)
{
    int ret;
    FILE *f;
    int i = 0;
    int n_valid;
    xthal_MPU_entry map[XCHAL_MPU_ENTRIES];

    ret = xthal_read_map(map);

    if (ret != 0)
    {
        fprintf(stderr, "mputest: error: xthal_read_map returns %d\n", ret);
        exit(1);
    }
    if ((f = fopen(filename, "w")) == NULL)
    {
        fprintf(stderr, "Cannot open %s for writing\n", filename);
        exit(2);
    }

    // print initial MPU table
    fprintf(f, "#include <xtensa/hal.h>\n\n");
    fprintf(f, "const  struct xthal_MPU_entry __xt_mpu_init_table[] __attribute__((section(\".ResetHandler.text\"))) =\n{\n");

    for (i = 0, n_valid = 0; i < XCHAL_MPU_ENTRIES; ++i)
    {
        /* find the next entry so we know how big this one is */
        if (XTHAL_MPU_ENTRY_GET_VALID(map[i]))
        {
            ++n_valid;  // count valid entries
            fprintf(f, "    { 0x%08.8x,  0x%08.8x },\n", map[i].as, map[i].at);
        }
    }

    fprintf(f, " };\n\nconst unsigned int\n"
            "    __xt_mpu_init_table_size __attribute__((section(\".ResetHandler.text\")))\n"
            "      = %d;\n",  n_valid
            );
    fclose(f);
}

/* external references to various memories */

extern char _memmap_mem_iram0_start[0], _memmap_mem_iram0_end[0];
extern char _memmap_mem_dram0_start[0], _memmap_mem_dram0_end[0];
extern char _memmap_mem_dram1_start[0], _memmap_mem_dram1_end[0];
extern char _memmap_seg_srom0_start[0], _memmap_seg_srom0_end[0];
extern char _memmap_mem_dio_start[0], _memmap_mem_dio_end[0];
extern char _memmap_mem_bootrom_start[0], _memmap_mem_bootrom_end[0];


// put something in the segments, otherwise they are not in the link map

__attribute__((section(".dram0.bss"))) long long accum;
volatile __attribute__((section(".dram0.bss"))) long long out[8192];

__attribute__((section(".dram1.bss"))) long long accum2;
volatile __attribute__((section(".dram1.bss"))) long long out2[8192];

void __attribute__((section(".iram0.text"))) iramcode(void)
{
    int i;

    for (i = 0; i < 5; ++i)
    {
        long long tmp = (accum >> 20);
        accum <<= 5;
        accum ^= tmp;
        tmp >>= 25;
        accum ^= tmp;
        out[accum & 0x1FFF] = accum;
    }
}

void __attribute__((section(".text"))) textcode(void)
{
    int i;

    for (i = 0; i < 5; ++i)
    {
        long long tmp = (accum >> 20);
        accum <<= 5;
        accum ^= tmp;
        tmp >>= 25;
        accum ^= tmp;
        out[accum & 0x1FFF] = accum;
    }
}

int32_t mpu_test_cadence(void)
{
    int32_t ret = 0;

    int i = 0;
    int fgmap = 0;
    xthal_MPU_entry entry;

    printf("          *** Starting map ***\n\n");

    ret = xthal_read_map(map);
    dump_mpu_map(map);

    // Set maps according to the modified sample_controller map XTOS_MPU_util_map
#if defined(USE_SAMPLE_MEMORIES)

    // Device I/O setup

    xthal_mpu_set_region_attribute((void*) _memmap_mem_dio_start,
            _memmap_mem_dio_end - _memmap_mem_dio_start,
        XTHAL_AR_RW,                   /* attributes */
        XTHAL_MEM_DEVICE,       /* cache mode */
        XTHAL_CAFLAG_EXACT);

    // Boot ROM setup

    xthal_mpu_set_region_attribute((void*) _memmap_mem_bootrom_start,
            _memmap_mem_bootrom_end - _memmap_mem_bootrom_start,
        XTHAL_AR_RX,                       /* attributes */
        XTHAL_MEM_WRITETHRU_NOALLOC,       /* cache mode */
        XTHAL_CAFLAG_EXACT);
#endif

    // run test code in IRAM
//    xt_iss_client_command("trace", "level 6");
    iramcode();
    textcode();
//    xt_iss_client_command("trace", "level 0");

    printf("HW: %d.%d  \n", XCHAL_HW_VERSION_MAJOR, XCHAL_HW_VERSION);

    printf("\n Adding IRAM0 restrictions\n\n");


    // get the MPU map entry by start address - alternate way to modify the map
    // this doesn't change the region size, though.

    entry = xthal_get_entry_for_address(_memmap_mem_iram0_start, &fgmap);

    /* update the region access rights */

    XTHAL_MPU_ENTRY_SET_ACCESS(entry, XTHAL_AR_RXrx); /* read and execute, do this after code is loaded there */
    xthal_mpu_set_entry(entry);

    printf("          ***  map with IRAM0  ***\n\n");
    ret = xthal_read_map(map);
    dump_mpu_map(map);

    printf("          ***  run test code in IRAM  ***\n\n");

    // run test code in IRAM
    // xt_iss_client_command("trace", "level 6");
    iramcode();
    // xt_iss_client_command("trace", "level 0");

    ret = xthal_read_map(map);
    dump_mpu_map(map);

    // Save the updated MPU map to a file
    // This can be included in a project to build in the new map

	return 0;
}
