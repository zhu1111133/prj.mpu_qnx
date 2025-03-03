#include <poll.h>

#include <iostream>
#include <map>
#include <csignal>
#include <atomic>
#include <sstream> 

#include "CommandSet.hpp"
#include "LcmTesterCmdline.hpp"
#include "logging.hpp"

#define log_info stm::ScopedCout("")

void printHelp()
{
    log_info << "supported commands below:";
    log_info << "sys_mode set [mode]:";
    log_info << "    On";
    log_info << "    HOL";
    log_info << "    HIL";
    log_info << "    SWUpdate";
    log_info << "    DV";
    log_info << "    CF";
    log_info << "    EOL";
    log_info << "    RCM";
    log_info << "vm_state get";
    log_info << "ecu_state get";
    log_info << "update_session set";
    log_info << "custom_reset set";
    log_info << "diag_hard_reset set";
    log_info << "diag_soft_reset set";
    log_info << "diag_active set";
    exit(-1);
}

int32_t main(int32_t argc, char *argv[])
{
    if (argc < 3) {
        printHelp();
    }

    auto tester = std::make_shared<stm::tester::LcmTesterCmdline>();

    if (argc == 3) {
        tester->Execute<2>(&argv[1]);
    } else if (argc == 4) {
        tester->Execute<3>(&argv[1]);
    } else if (argc == 5) {
        tester->Execute<4>(&argv[1]);
    } else {
        printHelp();
    }

    tester.reset();

    return 0;
}
