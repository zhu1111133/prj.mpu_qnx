#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <string>
#include <string_view>
#include <thread>

class resource_monitor_thread {
public:
    const static int32_t INVALID_THREAD_ID = -1;

    resource_monitor_thread(bool start_on_create = true, int32_t thread_pid = INVALID_THREAD_ID);
    ~resource_monitor_thread();

    void run(void);

    int32_t m_thread_pid;

private:
    struct monitor_info {
        enum monitor_info_index {
            CPU,
            TOTAL_INFO
        };
        std::string description;
        double val;
    } monitor_info[monitor_info::TOTAL_INFO] = {
        {
            "CPU(\%)",
            0.0,
        }
    };
    const int32_t info_str_width = 30;

    void monitor_func(void);
    std::thread m_monitor_thread;
    bool m_monitor_thread_run;
};