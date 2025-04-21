#include <iostream>
#include <stdio.h>
#include <stdexcept>
#if defined(__QNX__)
#include <process.h>
#else
#include <syscall.h>
#endif
#include "monitor_utils.hpp"
#include "file_utils.hpp"

resource_monitor_thread::resource_monitor_thread(bool start_on_create, int32_t thread_pid)
    : m_thread_pid(thread_pid)
    , m_monitor_thread_run(true)
{
    if (m_thread_pid == INVALID_THREAD_ID) {
#if defined(__QNX__)
        m_thread_pid = gettid();
#else
        m_thread_pid = syscall(SYS_gettid);
#endif
    }

    if (start_on_create) {
        run();
    }
}

resource_monitor_thread::~resource_monitor_thread()
{
    m_monitor_thread_run = false;

    if (m_monitor_thread.joinable()) {
        m_monitor_thread.join();
    }
}

void resource_monitor_thread::run()
{
    m_monitor_thread = std::thread(&resource_monitor_thread::monitor_func, this);
}

void resource_monitor_thread::monitor_func(void)
{
    int32_t loop_times = 0;
    size_t max_sys_command_str_len = 300;
    std::string sys_command = "top -H -b -n 1 -p " +
                  std::to_string(m_thread_pid) +
                  "| grep " +
                  std::to_string(m_thread_pid) +
                  " | awk '{print $9}'";
    std::string sys_command_ret(max_sys_command_str_len, '\0');
    const int32_t thread_sleep_time_for_top = 2; // 2 seceonds
    std::ios_base::fmtflags oldfmtflags;

    while (m_thread_pid >= 0 && m_monitor_thread_run) {
        // get cpu info
        ++loop_times;
        do_sys_command(sys_command.c_str(), const_cast<char *>(sys_command_ret.c_str()), max_sys_command_str_len);
        std::this_thread::sleep_for(std::chrono::seconds(thread_sleep_time_for_top));

        try {
            monitor_info[monitor_info::CPU].val += std::stof(sys_command_ret);
        } catch (const std::bad_exception &bex){
            std::cout << "Caught bad exeption:"
                  << bex.what()
                  << sys_command_ret
                  << __FILE__
                  << __LINE__
                  << __func__
                  << std::endl;
            return;
        }
    }

    monitor_info[monitor_info::CPU].val /= loop_times;

    oldfmtflags = std::cout.setf(std::ios_base::fixed | std::ios_base::left, std::ios_base::floatfield);
    std::cout << "Thread(pid) " + std::to_string(m_thread_pid) + " info :" << std::endl;
    for (auto info : monitor_info) {
        std::cout.width(info_str_width);
        std::cout << std::left << info.description << ":";
        std::cout.setf(std::ios_base::fixed | std::ios_base::right, std::ios_base::floatfield);
        std::cout.width(info_str_width);
        std::cout.precision(6);
        std::cout << std::right << info.val << std::endl;
        std::cout.setf(std::ios_base::fixed | std::ios_base::left, std::ios_base::floatfield);
    }

    std::cout.setf(std::ios_base::adjustfield, oldfmtflags);
    std::cout << std::endl;
}