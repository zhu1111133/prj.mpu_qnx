//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      convert_output_qnx.c
/// @brief     little Linux tool to get some line information of the QNX memory observers output
/// @copyright Robert Bosch GmbH  2020

#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

/**
 * @brief command line without PATH set
 */

static const char* addr2line_cmd1 = "~/qnx700/host/linux/x86_64/usr/bin/x86_64-pc-nto-qnx7.0.0-addr2line";

/**
 * @brief command line with PATH set
 */

static const char* addr2line_cmd2 = "x86_64-pc-nto-qnx7.0.0-addr2line";

/**
 * @brief command line with QNX_HOST set
 */

static char addr2line_cmd3[1024];

/**
 * @brief resulting command line, set by "select_command"
 */

static const char* addr2line_cmd = NULL;

/**
 * @brief check if command can be executed
 * @param cmd : string to command
 */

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
 * @brief selection for the command before using it
 */

static void
select_command()
{
    if (check_command(addr2line_cmd1))
    {
        addr2line_cmd = addr2line_cmd1;
    }
    else if (check_command(addr2line_cmd2))
    {
        addr2line_cmd = addr2line_cmd2;
    }
    else if (check_command(addr2line_cmd3))
    {
        addr2line_cmd = addr2line_cmd3;
    }
    else
    {
        printf("cannot find \"%s\", set your PATH\n", addr2line_cmd2);
        exit(-1);
    }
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
        char* offset_pos = strstr(line, "offset=");
        if (offset_pos)
        {
            if (sscanf(offset_pos, "offset=0x%lx", &offset) == 1)
            {
                sprintf(cmdline, "%s -e %s 0x0%lx", addr2line_cmd, exe_name, offset);
                FILE* f = popen(cmdline, "r");
                /* get rid of the newline to print output of the addr2libne tool after the input line */
                char* newline_pos = strchr(line, '\n');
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

    char* qnx_host = getenv("QNX_HOST");
    if (qnx_host)
    {
        strcpy(addr2line_cmd3, qnx_host);
#if defined(_WIN32) || defined(_WIN64) || defined(__WINDOWS__)
        strcat(addr2line_cmd3, "\\");
#else
        strcat(addr2line_cmd3, "/");
#endif
        /* take addr2line_cmd2 which is the tool name without the path */
        strcat(addr2line_cmd3, addr2line_cmd2);
    }
    else
    {
        /* fallback : use the same as "addr2line_cmd2" */
        strcpy(addr2line_cmd3, addr2line_cmd2);
    }
    if (argc < 3)
    {
        printf("usage : %s <log> <exe>\n", argv[0]);
        return -1;
    }
    select_command();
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
