/**
 * @file        fill_img.c
 * @brief       fill the image to the specified size
 * @details     fill the image to the specified size by specified byte data
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-15
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include <stdarg.h>
#include <linux/limits.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define DEFAULT_SIZE   64 * 1024
#define DEFAULT_VALUE  0
#define ALIGN_SPACE    10

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
char g_file[PATH_MAX];
char g_padding_value = DEFAULT_VALUE;
size_t g_size = DEFAULT_SIZE;
bool g_verbose = false;
bool g_debug = false;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
/**
 * @brief help interface
 */
void help(void)
{
    printf("Usage: ./pkg_img <-f file> [-c char] [-s size] [-h]\n");
    printf("\t-f <file>: specifies file\n");
    printf("\t-c <char>: specifies the padding character value(default 0)\n");
    printf("\t-s <size>: specifies the file target size, unit: KB (default 64KB)\n");
    printf("\t-h help\n");
}

/**
 * @brief only for debug interface
 */
void opt_verbose(char opt, char** argv)
{
    printf("opt = %-*c\t", ALIGN_SPACE, opt);
    printf("optarg = %-*s\t", ALIGN_SPACE, optarg);
    printf("optind = %-*d\t", ALIGN_SPACE, optind);
    printf("argv[optind] = %-*s\t\n", ALIGN_SPACE, argv[optind]);
}

/**
 * @brief parse user input parameter
 */
int command_line_parse(int argc, char** argv)
{
    char opt = 0;
    bool is_file_path = false;
    int count = 0;

    while ((opt = getopt(argc, argv, "f:c:s:vdh")) != -1) {
        switch (opt) {
            case 'f':
                count = sscanf(optarg, "%s", g_file);
                if (1 != count) {
                    fprintf(stderr, "f parameter %s: error\n", g_file);
                    return -1;
                }
                is_file_path = true;
                break;
            case 'c':
                count = sscanf(optarg, "%hhd", &g_padding_value);
                if (1 != count) {
                    fprintf(stderr, "c parameter %d: error\n", g_padding_value);
                    return -1;
                }
                break;
            case 's':
                count = sscanf(optarg, "%lx", &g_size);
                if (1 != count) {
                    fprintf(stderr, "c parameter %lx: error\n", g_size);
                    return -1;
                }
                g_size *= 1024;
                break;
            case 'v':
                g_verbose = true;
                break;
            case 'd':
                g_verbose = true;
                g_debug = true;
                break;
            case 'h':
            default:
                help();
                return -1;
        }

        if (g_debug)
            opt_verbose(opt, argv);
    }

    if (!is_file_path) {
        fprintf(stderr, "Please specifies file path by -f parameter!\n");
        help();
        return -1;
    }

    return 0;
}

/**
 * @brief show information about parameter
 */
void show_info(size_t file_size)
{
    printf("******************************Fill Information*******************************\n");
    printf("target file : %s\n", g_file);
    printf("padding char : %1d\n", g_padding_value);
    printf("target size : %ld\n", g_size);
    printf("file size : %ld\n", file_size);
    printf("****************************************************************************\n");
}

/**
 * @brief main interface
 */
int main(int argc, char** argv)
{
    FILE *fp = NULL;
    size_t padding_size = 0;
    size_t file_size = 0;

    // argv parse
    if (command_line_parse(argc, argv)) {
        return -1;
    }

    fp = fopen(g_file, "ab+");
    if (!fp) {
        fprintf(stderr, "%s open fail!!\n", g_file);
        return -1;
    }

    // get file size
    fseek(fp, 0L, SEEK_END);
    file_size = ftell(fp);

    if (g_verbose)
        show_info(file_size);

    if (g_size >= file_size) {
        padding_size = g_size - file_size;

        for (int i = 0; i < padding_size; i++) {
            fwrite(&g_padding_value, 1, 1, fp);
        }
    } else {
        fprintf(stderr, "\033[031m%s target size less file size!\n\033[0m", g_file);
        goto err;
    }

    fclose(fp);
    // fprintf(stdout, "Filled %s Successfully!\n", file);
    return 0;

err:
    fprintf(stderr, "\033[031mFilled Failed!\n\033[0m");
    return -1;
}
