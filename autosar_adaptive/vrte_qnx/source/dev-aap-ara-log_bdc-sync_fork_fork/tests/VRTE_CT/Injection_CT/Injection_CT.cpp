//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <dlt/dlt_client.h>
#include <err.h>

#include <thread>
#include <fcntl.h>

DltClient g_dlt_client;

static void init_dlt_client(const char *host, int port) {
    auto rt = dlt_client_init_port(&g_dlt_client, port, 0);
    if (rt != DLT_RETURN_OK) errx(1, "ERROR: dlt_client_init_port() ret=%d", rt);

    rt = dlt_client_set_server_ip(&g_dlt_client, const_cast<char *>(host));
    if (rt != DLT_RETURN_OK) errx(1, "ERROR: dlt_client_set_server_ip() ret=%d", rt);

    rt = dlt_client_connect(&g_dlt_client, 0);
    if (rt != DLT_RETURN_OK) errx(1, "ERROR: dlt_client_connect() ret=%d - maybe dlt-daemon is not started yet?", rt);
}

void wait_for_creating_control_fifo(pid_t pid) {
    // create path string
    int pid_int = static_cast<int>(pid);
    ara::core::String pid_str = std::to_string(pid_int);
    ara::core::StringView path = getenv("TEST_CTRL_FIFO_PATH");
    ara::core::String path_pid_str = ara::core::String(path) + pid_str;

    // create count limit
    ara::core::StringView wait_time_strview = getenv("WAIT_TIME");
    ara::core::String wait_time_str(wait_time_strview);
    int count_limit = static_cast<int>(ara::core::stoi(wait_time_str) * 60 / 2);

    int count = 0;
    while (count < count_limit) {
        int fd = open(path_pid_str.c_str(), O_RDONLY);
        if (fd > 0) {
            std::cout << "found ctrl-fifo!!: " << path_pid_str << std::endl;
            break;
        }
        else {
            std::cout << "NOT found ctrl-fifo: " << path_pid_str << std::endl;
        }
        count ++;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    std::cout << "Search ctrl-fifo END: " << path_pid_str << std::endl;

}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        errx(1, "USAGE: %s IP PORT", argv[0]);
    }

    const char *host = argv[1];
    const int port = atoi(argv[2]);
    init_dlt_client(host, port);

    ara::core::Initialize();

    ara::log::Logger &main_ctx = ara::log::CreateLogger("CHNG", "Injection_CT", ara::log::LogLevel::kInfo);
    main_ctx.LogWarn() << "Warn log #1";
    main_ctx.LogInfo() << "Info log #1";
    main_ctx.LogDebug() << "Debug log #1";

    usleep(1000 * 1000);
    char apid[] = "IJCT";
    char ctid[] = "CHNG";
    // wait for control fifo to be created
    pid_t pid = getpid();
    std::cout << "Inject_SCT PID: " << pid << std::endl;
    // This is only for information checking and wait until CTRL FIFO is created
    std::thread thread1(wait_for_creating_control_fifo, pid);
    thread1.join();

    dlt_client_send_log_level(&g_dlt_client, apid, ctid, DLT_LOG_WARN);
    usleep(1000 * 1000);

    main_ctx.LogWarn() << "Warn log #2";
    main_ctx.LogInfo() << "Info log #2";
    main_ctx.LogDebug() << "Debug log #2";

    ara::core::Deinitialize();
    dlt_client_cleanup(&g_dlt_client, 0);
    return 0;
}
