#ifndef UCMM_VPKGFUNCTIONMANAGER_COMPONENT_PARAMETER_REF_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_COMPONENT_PARAMETER_REF_STUB_HPP

#include "typesdefine.hpp"
#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

struct ComponentParameterRef
{
    explicit ComponentParameterRef(swupdate::log::Logger::Ptr& logRef)
        : log(logRef)
        , persistence(std::make_shared<swupdate::per::Persistence>())
    {
    }

    swupdate::log::Logger::Ptr& log;
    swupdate::per::Persistence::Ptr persistence;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
