#ifndef _IMOCKIPIDCOLLECTOR_HPP_INCLUDED
#define _IMOCKIPIDCOLLECTOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include "get_pid/IPidCollector.hpp"

namespace prd
{
namespace testing
{
class Moke_IPidCollector : public IPidCollector
{
public:
    MOCK_METHOD(lock_fd_operation, void, (), (override));
    MOCK_METHOD(unlock_fd_operation, void, (), (override));
    MOCK_METHOD(ProcessResult, handle_process_info, (const std::string& process_info, pid_t pid), (override));
    MOCK_METHOD(void, first_collect_done, (), (override));
};
}
}

#endif