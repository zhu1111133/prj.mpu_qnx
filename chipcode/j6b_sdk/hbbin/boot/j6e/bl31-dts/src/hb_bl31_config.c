/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <common/fdt_wrappers.h>
#include <errno.h>
#include <hb_bl31_config.h>

int hb_bl31_tpd_write(FILE *file, tpd_t *data) {
    size_t count;

    count = fwrite(data, sizeof(tpd_t), 1UL, file);
    if (count != 1UL) {
        perror("Write file failed");
        return -1;
    }

    return 0;
}

int hb_bl31_fconf_root_get(void *fdt)
{
    static int offset = -1;

    if (0 < offset) {
        return offset;
    }

    offset = fdt_path_offset(fdt, "/chosen");
    if (offset < 0)
        offset = fdt_path_offset(fdt, "/chosen@0");
    if (offset < 0) {
        printf("Missing chosen node\n");
        return -1;
    }

    return offset;
}

int hb_bl31_config_populate(void *fdt, const char *name, void *value, size_t size)
{
    int offset = -1;
    int ret = 0;

    offset = hb_bl31_fconf_root_get(fdt);
    if (offset < 0) {
        return -1;
    }

    ret = fdt_setprop(fdt, offset, name, value, size);
    if (ret < 0) {
        fprintf(stderr, "Set node %s failed: %s\n",
                name, fdt_strerror(ret));
    }

    return 0;
}
