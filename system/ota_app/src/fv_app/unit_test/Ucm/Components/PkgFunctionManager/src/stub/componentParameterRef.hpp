#ifndef PKGFUNCTIONMANAGER_COMPONENTPARAMETERREF_STUB_HPP
#define PKGFUNCTIONMANAGER_COMPONENTPARAMETERREF_STUB_HPP

#include "test_types.hpp"
#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
struct ComponentParameterRef
{
    ComponentParameterRef(swupdate::log::Logger::Ptr& logger,
                          swupdate::per::Persistence::Ptr& per,
                          std::shared_ptr<DataMgr>& dataMgrRef)
        : log{logger}
        , persistence{per}
        , dataMgr{dataMgrRef}
    {
    }

    swupdate::log::Logger::Ptr& log;
    swupdate::per::Persistence::Ptr& persistence;
    std::shared_ptr<DataMgr>& dataMgr;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
