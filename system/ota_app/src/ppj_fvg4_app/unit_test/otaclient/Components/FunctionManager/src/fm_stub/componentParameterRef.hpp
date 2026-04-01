#pragma once
#include "fm_types.hpp"
#include "datamgr.hpp"

namespace bosch {
namespace bsw {
namespace otaclient {

struct ComponentParameterRef {
    ComponentParameterRef(swupdate::log::Logger::Ptr& l, swupdate::per::Persistence::Ptr& p, DataMgr::Ptr& d)
        : log{l}, persistence{p}, dataMgr{d} {}
    swupdate::log::Logger::Ptr& log;
    swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
