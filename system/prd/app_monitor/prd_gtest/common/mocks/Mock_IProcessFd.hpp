#ifndef _MOCK_IPROCESSFD_HPP_
#define _MOCK_IPROCESSFD_HPP_

#include "gmock/gmock.h"

#include "fds/IProcessFd.hpp"

namespace prd {
namespace testing {

/// @brief class definition Mock_IProcessFd
///
/// Mocking class IProcessFd

class Mock_IProcessFd : public fds::IProcessFd {
public:
    MOCK_METHOD0(lock_fds,     bool());
    MOCK_METHOD0(unlock_fds,  bool());
};


}} // namespaces

#endif
