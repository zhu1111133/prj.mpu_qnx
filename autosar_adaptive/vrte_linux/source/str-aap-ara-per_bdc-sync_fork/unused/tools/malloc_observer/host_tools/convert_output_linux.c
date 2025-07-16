//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      convert_output_linux.c
/// @brief     little Linux tool to get some line information of the QNX memory observers output
/// @copyright Robert Bosch GmbH  2020

#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

static const char* addr2line_cmd = "addr2line";

static int
check_command(const char* cmd)
{
    char cmdline[1024];
    strcpy(cmdline, cmd);
    strcat(cmdline, " 2>/dev/null");
    int ret = system(cmdline);
    return (ret == 256);
}

/**
 * @brief parse one line, enhance the output if it is possible
 */

void
parse_line(char* line, const char* exe_name, const char* name_to_searchs)
{
    char cmdline[1024];
    char output[1024];
    uint64_t offset;
    if (strstr(line, name_to_searchs) != 0)
    {
        char* offset_pos = strstr(line, "() [");
        if (offset_pos)
        {
            if (sscanf(offset_pos, "() [0x%lx", &offset) == 1)
            {
                sprintf(cmdline, "%s -e %s 0x0%lx", addr2line_cmd, exe_name, offset);
                FILE* f = popen(cmdline, "r");
                char* newline_pos = strchr(line, '\n');
                /* get rid of the newline to print output of the addr2libne tool after the input line */
                if (newline_pos)
                {
                    *newline_pos = 0;
                }
                while (fgets(output, sizeof(output), f) != NULL)
                {
                    printf("%s : %s", line, output);
                }
                fclose(f);
                return;
            }
        }
    }
    printf("%s", line);
}

/**
 * @brief create the name that is used for searching the list. Extra pathes an suffixes will be removed
 * @param searchname : buffer to old the name
 * @param name : name of the path
 */

void
create_search_name(char* searchname, const char* name)
{
    char* pos;
    pos = strrchr(name, '/');
    if (!pos)
    {
        pos = strrchr(name, '\\');
    }
    if (pos)
    {
        strcpy(searchname, pos + 1);
    }
    else
    {
        strcpy(searchname, name);
    }
    pos = strchr(searchname, '.');
    if (pos)
    {
        *pos = 0;
    }
}

/**
 * @brief main function
 * @param argc : argument count
 * @param argv : array of argument parameters
 */

int
main(int argc, char** argv)
{
    char line[1024];
    char searchname[1024];
    FILE* f;
    if (argc < 3)
    {
        printf("usage : %s <log> <exe>\n", argv[0]);
        return -1;
    }
    if (!check_command(addr2line_cmd))
    {
        printf("cannot find \"%s\", adjust your PATH\n", addr2line_cmd);
        exit(-1);
    }
    f = fopen(argv[1], "r");
    if (!f)
    {
        printf("cannot open %s\n", argv[1]);
        return -1;
    }
    create_search_name(searchname, argv[2]);
    while (!feof(f))
    {
        if (fgets(line, sizeof(line), f))
        {
            parse_line(line, argv[2], searchname);
        }
    }
    fclose(f);
    return 0;
}
