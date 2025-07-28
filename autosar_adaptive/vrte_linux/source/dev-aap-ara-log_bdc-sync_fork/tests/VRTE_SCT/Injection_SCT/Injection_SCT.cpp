//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <dlt/dlt_client.h>
#include <err.h>

#include <thread>

DltClient g_dlt_client;

static void init_dlt_client(const char *host, int port) {
    auto rt = dlt_client_init_port(&g_dlt_client, port, 0);
    if (rt != DLT_RETURN_OK) errx(1, "ERROR: dlt_client_init_port() ret=%d", rt);

    rt = dlt_client_set_server_ip(&g_dlt_client, const_cast<char *>(host));
    if (rt != DLT_RETURN_OK) errx(1, "ERROR: dlt_client_set_server_ip() ret=%d", rt);

    rt = dlt_client_connect(&g_dlt_client, 0);
    if (rt != DLT_RETURN_OK) errx(1, "ERROR: dlt_client_connect() ret=%d - maybe dlt-daemon is not started yet?", rt);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        errx(1, "USAGE: %s IP PORT", argv[0]);
    }

    const char *host = argv[1];
    const int port = atoi(argv[2]);
    init_dlt_client(host, port);

    ara::core::Initialize();

    ara::log::Logger &main_ctx = ara::log::CreateLogger("CHNG", "Injection_QT", ara::log::LogLevel::kInfo);
    main_ctx.LogWarn() << "Warn log #1";
    main_ctx.LogInfo() << "Info log #1";
    main_ctx.LogDebug() << "Debug log #1";

    usleep(1000 * 1000);
    char apid[] = "IJCT";
    char ctid[] = "CHNG";
    dlt_client_send_log_level(&g_dlt_client, apid, ctid, DLT_LOG_WARN);
    usleep(1000 * 1000);

    main_ctx.LogWarn() << "Warn log #2";
    main_ctx.LogInfo() << "Info log #2";
    main_ctx.LogDebug() << "Debug log #2";

    ara::core::Deinitialize();
    dlt_client_cleanup(&g_dlt_client, 0);
    return 0;
}
