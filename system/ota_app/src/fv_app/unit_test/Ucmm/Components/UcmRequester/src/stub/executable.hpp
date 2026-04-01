#ifndef UCMM_UCMREQUESTER_EXECUTABLE_STUB_HPP
#define UCMM_UCMREQUESTER_EXECUTABLE_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
struct Executable
{
    static std::atomic<bool> stopMain;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
