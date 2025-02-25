#include <iostream>

#include "get_pid/get_process_id.hpp"

int main(int argc, char** argv)
{
    std::string search_info("/usr/bin/ssh-agent -D -a /run/user/166145952/keyring/.ssh");

    // std::cout << "argc: " << argc << std::endl;
    if (argc != 2) {
        std::cout << "Format: " << argv[0] << " process name with args in pre-sequence order" << std::endl;
        return -1;
    }

    search_info = argv[1];
    try {
        pid_t pid = prd::getPidFromProcSys(search_info, true,
            [] (const std::string& search_info, const std::string& process_info)
            {
                return search_info == process_info;
            });
        std::cout << "pid: " << pid << std::endl;
    } catch(...) {

    }

    return 0;
}
