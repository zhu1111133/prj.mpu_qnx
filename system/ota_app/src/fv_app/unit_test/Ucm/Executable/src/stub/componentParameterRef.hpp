#ifndef UCM_EXECUTABLE_COMPONENT_PARAMETER_REF_STUB_HPP
#define UCM_EXECUTABLE_COMPONENT_PARAMETER_REF_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
struct ComponentParameterRef
{
    explicit ComponentParameterRef(swupdate::log::Logger::Ptr& loggerRef)
        : log(loggerRef)
    {
    }

    swupdate::log::Logger::Ptr& log;
};
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
