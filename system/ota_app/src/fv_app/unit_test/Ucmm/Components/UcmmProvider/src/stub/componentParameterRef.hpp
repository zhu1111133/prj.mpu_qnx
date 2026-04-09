#ifndef UCMM_PROVIDER_COMPONENT_PARAMETER_REF_STUB_HPP
#define UCMM_PROVIDER_COMPONENT_PARAMETER_REF_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
struct ComponentParameterRef
{
    ComponentParameterRef(swupdate::log::Logger::Ptr& logRef,
                          swupdate::per::Persistence::Ptr& perRef,
                          DataMgr::Ptr& dataMgrRef)
        : log(logRef)
        , persistence(perRef)
        , dataMgr(dataMgrRef)
    {
    }

    swupdate::log::Logger::Ptr& log;
    swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
