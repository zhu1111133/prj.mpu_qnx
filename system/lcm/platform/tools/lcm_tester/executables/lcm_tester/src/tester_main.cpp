#include <poll.h>

#include <iostream>
#include <map>
#include <csignal>
#include <atomic>
#include <sstream> 

#include "CommandSet.hpp"
#include "LcmTester.hpp"
#include "logging.hpp"

namespace stm
{
static std::atomic<bool> g_stop_flag{false};
void signalHandler(int32_t signal)
{
    static_cast<void>(signal);
    g_stop_flag = true;
}


#define LOG_TAG "Lcm_Tester"
#define LOG_ERROR stm::ScopedCout(LOG_TAG)
#define LOG_INFO stm::ScopedCout(LOG_TAG)
#define log_info stm::ScopedCout("")

const std::map<int32_t, FullCommandType> g_index_2_full_command_map
{
    {4, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_On)},         // sys_mode set On
    {5, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_HOL)},        // sys_mode set HOL
    {6, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_HIL)},        // sys_mode set HIL
    {7, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_SWUpdate)},   // sys_mode set SWUpdate
    {8, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_DV)},         // sys_mode set DV
    {9, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_CF)},         // sys_mode set CF
    {10, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_EOL)},       // sys_mode set EOL
    {24, g_func_FullCmd_Set_Soc_Mode_With(Arg_Soc_Mode_RCM)},       // sys_mode set RCM
    {33, g_FullCmd_Get_Vm_State},                                   // vm_state get
    {36, g_FullCmd_Get_Ecu_State},                                  // ecu_state get
    {37, g_FullCmd_Set_Update_Session},                             // update_session set
    {40, g_FullCmd_Set_Custom_Reset},                               // custom_reset set
    {61, g_FullCmd_Set_Diag_Active},                                // diag_active set
    {1101, g_FullCmd_Set_Diag_Reset_Request_With(Arg_HardReset)},             // diag_reset_request
    {1103, g_FullCmd_Set_Diag_Reset_Request_With(Arg_SoftReset)},             // diag_reset_request
};

void prompt()
{
    std::cout << ">> " << std::flush;
}

void printHelp()
{
    log_info << " --------------------------------------------------";
    log_info << "Please input Integer value: 1 ~ 60 ";
    log_info << " --------------------------------------------------";
    log_info << "Integer value: 0 exit test client" ;
    log_info << " --------------------------------------------------";
    log_info << "Please select the test mode by input Integer value: ";
    log_info << "|SysMode FG: On = 4, HOL = 5, HIL = 6, SWUpdate = 7";
    log_info << "             DV = 8, CF = 9, EOL = 10, RCM = 24"    ;
    log_info << " !!!!slave side only support set sysmode to RCM, not support other mode"    ;
    log_info << "|GetVMState   : 33";
    log_info << "|GetECUState  : 36";
    log_info << "|Reset ECU    : 40";
    log_info << "|Hard Reset   : 1101";
    log_info << "|Soft Reset   : 1103";
    log_info << " --------------------------------------------------";
    prompt();
}

void Execute(int32_t index, std::shared_ptr<tester::LcmTester> lcm_tester)
{
    auto iter = g_index_2_full_command_map.find(index);
    if (iter == g_index_2_full_command_map.end()) {
        log_info << "index: " << index << " NOT valid, pls check";
        return;
    }

    auto& variant_full_cmd = iter->second;
    if (variant_full_cmd.index() == 0) {
        auto* full_cmd = variant_full_cmd.get_at_index<0>();
        lcm_tester->Execute(*full_cmd);
    } else if (variant_full_cmd.index() == 1) {
        auto* full_cmd = variant_full_cmd.get_at_index<1>();
        lcm_tester->Execute(*full_cmd);
    }
}

void InteractWith(std::shared_ptr<tester::LcmTester> lcm_tester)
{
    struct pollfd fds[1];
    fds[0].fd = STDIN_FILENO;
    fds[0].events = POLLIN;

    printHelp();

    std::string input;
    while (not g_stop_flag) {
        int ret = poll(fds, 1, 2000);
        if (ret > 0 && (fds[0].revents & POLLIN)) {
            std::getline(std::cin, input);

            // quit signal
            if (input == "0") {
                g_stop_flag = true;
                break;
            }

            std::stringstream ss(input);
            int32_t index{0};
            ss >> index;

            // take 0 as error
            if (index == 0) {
                printHelp();
                continue;
            }

            Execute(index, lcm_tester);

            prompt();
        } else if (ret == 0) {
            // timeout
        } else if (ret < 0) {
            if (g_stop_flag) {
                log_info << "Interrupted by SIGINT, exiting...";
                break;
            }
        }
    }
}

} // namespace stm

int32_t main(int32_t argc, char *argv[])
{
    if (argc > 2) {
        LOG_INFO << "Invalid input arguments, argc > 2";
        exit(EXIT_FAILURE);
    }

    auto tester = std::make_shared<stm::tester::LcmTester>();

    std::signal(SIGINT, &stm::signalHandler);

    tester->Init();
    tester->Run();

    if (argc <= 1) { // interactive mode
        stm::InteractWith(tester);
    } else if (argc == 2) { // command mode
        std::string input = argv[1];

        std::stringstream ss(input);
        int32_t index;
        ss >> index;
        
        stm::Execute(index, tester);
    }

    LOG_INFO << "Main: Shutting down!";

    tester->Shutdown();

    tester.reset();

    LOG_INFO << "Main: Terminated OK";

    return 0;
}
