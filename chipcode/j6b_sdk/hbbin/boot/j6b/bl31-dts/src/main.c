/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <getopt.h>
#include <errno.h>  /* ERANGE errno */
#include <time.h>
#include <hb_bl31_config.h>

#define CHIP_NAME "j6x"
#define HEADER    "header"

bl31_config_t *bl31_conf_vector[CONF_NUM_MAX] = { NULL };

static void *hb_bl31_config_open(const char *file, size_t *new_size)
{
    FILE *fp = fopen(file, "rb");
    void *fdt = NULL, *new_fdt = NULL;
    size_t size, i;
    int ret = 0;

    if (fp == NULL) {
        perror("Failed to open dtb file");
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (file_size <= 0L) {
        perror("Failed to get dtb size");
        fclose(fp);
        return NULL;
    }

    fdt = malloc(file_size);
    if (fdt == NULL) {
        perror("Failed to allocate memory");
        fclose(fp);
        return NULL;
    }

    size = fread(fdt, 1, file_size, fp);
    if (size < file_size) {
        perror("Read dtb failed");
        fclose(fp);
        free(fdt);
        return NULL;
    }

    /* Add header, config and node size */
    *new_size = file_size + sizeof(conf_header_t) + \
                sizeof(hb_bl31_config_t) + sizeof(HEADER);
    for(i = 1UL; i < (size_t) top_level_num; ++i) {
        *new_size += sizeof(bl31_conf_vector[i]->name);
    }

    new_fdt = malloc(*new_size);
    if (new_fdt == NULL) {
        perror("Failed to allocate new memory");
        free(fdt);
        fclose(fp);
        return NULL;
    }

    ret = fdt_open_into(fdt, new_fdt, *new_size);
    if (ret < 0) {
        fprintf(stderr, "move to new dtb mem failed: %s\n",
                fdt_strerror(ret));
        free(fdt);
        fclose(fp);
        free(new_fdt);
        return NULL;
    }

    free(fdt);
    fclose(fp);

    if (fdt_check_header(new_fdt) != 0) {
        fprintf(stderr, "Invalid DTB file\n");
        free(new_fdt);
        return NULL;
    }

    return new_fdt;
}

static void bl31_conf_header_version_populate(char *version, size_t size)
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char *chip_name = getenv("HR_TARGET_PROJECT");
    int n;

    if (chip_name != NULL) {
        n = snprintf(version, sizeof(chip_name) + 1, "%s ", chip_name);
    } else {
        printf("env HR_TARGET_PROJECT not found.\n");
        n = snprintf(version, sizeof(CHIP_NAME) + 1, "%s ", CHIP_NAME);
    }

    snprintf(version + n, size - n,
             "bl31 dtb, build time: %04d-%02d-%02d %02d:%02d:%02d",
             tm.tm_year + 1900, // 年需要加1900
             tm.tm_mon + 1,     // 月需要加1
             tm.tm_mday,        // 日
             tm.tm_hour,        // 时
             tm.tm_min,         // 分
             tm.tm_sec);        // 秒
}

static int bl31_conf_header_populate(void *fdt, int offset)
{
    conf_header_t header;
    int ret = 0;

    header.magic = HB_CONF_MAGIC;
    header.size = sizeof(hb_bl31_config_t);
    bl31_conf_header_version_populate(header.conf_version, sizeof(header.conf_version));

    ret = fdt_setprop(fdt, offset, HEADER, &header, sizeof(conf_header_t));
    if (ret < 0) {
        fprintf(stderr, "Set header node failed: %s\n", fdt_strerror(ret));
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    void *fdt = NULL;
    FILE *fp = NULL;
    int opt;
    size_t size, count, i;
    int offset;
    int ret = 0;

    while (-1 != (opt = getopt(argc, argv, "f:h"))) {
        switch (opt) {
        case 'f':
            fdt = hb_bl31_config_open(optarg, &size);
            if (fdt == NULL) {
                printf("Read dtb file failed\n");
                return -1;
            }

            fp = fopen((const void *) optarg, "wb");
            if (fp == NULL) {
                perror("Open dtb file failed");
                return -1;
            }
            break;

        default:
            printf("hexdump [f:o:h] [file]\n" \
                "  -f PATH  path to dtb file\n" \
                "  -o PATH  path to output bin file\n" \
                "\n"
            );

            return (opt == 'h') ? 0 : -1;
        }
    }

    offset = hb_bl31_fconf_root_get(fdt);
    if (offset < 0) {
        fprintf(stderr, "Can't find /chosen node: %s\n", fdt_strerror(offset));
        ret = -1;
        goto err;
    }
    ret = bl31_conf_header_populate(fdt, offset);
    if (ret < 0)
        goto err;

   for(i = 1UL; i < (size_t) top_level_num; ++i) {
        ret = bl31_conf_vector[i]->func(fdt);
        if (ret < 0) {
            printf("Parse %s config failed\n", bl31_conf_vector[i]->name);
            goto err;
        }
    }

    rewind(fp);
    count = fwrite(fdt, size, 1UL, fp);
    if (count != 1UL) {
        perror("Write back dtb file failed");
        ret = -1;
    }

err:
    fclose(fp);
    free(fdt);
    return ret;
}
