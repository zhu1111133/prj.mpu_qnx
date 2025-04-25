/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_slogger2.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#include <stdlib.h>
#include <stdio.h>
#include <sys/slog2.h>
#include <slog2_parse.h>

int my_callback(slog2_packet_info_t* info, void* payload, void* param)
{
    printf("      Processing packet %d of size %d\n", info->sequence_number, info->data_size);
    switch (info->severity) {
    case SLOG2_SHUTDOWN:
        printf("         SHUTDOWN: ");
        break;
    case SLOG2_CRITICAL:
        printf("         CRITICAL: ");
        break;
    case SLOG2_ERROR:
        printf("         ERROR: ");
        break;
    case SLOG2_WARNING:
        printf("         Warning: ");
        break;
    case SLOG2_NOTICE:
        printf("         Notice: ");
        break;
    case SLOG2_INFO:
        printf("         Info: ");
        break;
    case SLOG2_DEBUG1:
        printf("         debug1: ");
        break;
    case SLOG2_DEBUG2:
        printf("         debug2: ");
        break;
    default:
        printf("         Unknown: ");
    }
    printf("%s\n", (char*)payload);
    return 0;
}

int main(int argc, char* argv[])
{
    // 检查命令行参数
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char log_path[PATH_MAX];  //"/dev/shmem/slogger2/slogger_two.184341";
    strncpy(log_path, argv[1], PATH_MAX - 1);
    log_path[PATH_MAX - 1] = '\0';  // 确保字符串以 null 结尾
    slog2_log_t my_log;
    slog2_log_info_t log_info = SLOG2_LOG_INFO_INIT;
    int buffer_index;
    slog2_packet_info_t packet_info = SLOG2_PACKET_INFO_INIT;
    slog2_buffer_info_t buffer_info = SLOG2_BUFFER_INFO_INIT;

    /* Open a log file */
    my_log = slog2_open_log(log_path);
    if (my_log == 0) {
        printf("Couldn't open %s.\n", log_path);
        return EXIT_FAILURE;
    }

    /* What do we know about the log? */
    if (slog2_get_log_info(my_log, &log_info) == -1) {
        printf("Couldn't get information about the log.\n");
        return EXIT_FAILURE;
    }
    printf("Log information:\n");
    printf("  Num buffers: %d\n", log_info.num_buffers);
    printf("  Owner: %d\n", log_info.owner_pid);
    printf("  Buffer set name: %s\n", log_info.buffer_set_name);
    printf("  Verbosity: %d\n", log_info.verbosity_level);

    /* Parse the log file. */
    printf("\nBuffers:\n");
    for (buffer_index = 0; buffer_index < log_info.num_buffers; buffer_index++) {
        if (slog2_get_buffer_info(my_log, buffer_index, &buffer_info) == -1) {
            printf("Couldn't get info about buffer %d.\n", buffer_index);
            return EXIT_FAILURE;
        }
        printf("  Buffer %d: size: %d  Name: %s\n", buffer_index, buffer_info.buffer_size, buffer_info.buffer_name);

        if (slog2_parse_static_buffer(my_log, buffer_index, &packet_info, my_callback, NULL) == -1) {
            printf("slog2_parse_static_buffer() failed.\n");
            return EXIT_FAILURE;
        }
    }
    /* Close the log file. */
    slog2_close_log(my_log);

    return EXIT_SUCCESS;
}
