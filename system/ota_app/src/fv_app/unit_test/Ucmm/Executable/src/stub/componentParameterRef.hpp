#ifndef UCMM_EXECUTABLE_COMPONENT_PARAMETER_REF_STUB_HPP
#define UCMM_EXECUTABLE_COMPONENT_PARAMETER_REF_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
struct ComponentParameterRef
{
    explicit ComponentParameterRef(swupdate::log::Logger::Ptr& loggerRef)
        : log(loggerRef)
    {
    }

    swupdate::log::Logger::Ptr& log;
};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
