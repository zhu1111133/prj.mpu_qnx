#pragma once
#include "mock_core_base.hpp"
#include "datamgr.hpp"
#include "log/logcontextcapturer.hpp"
#include "persistence.hpp"

namespace bosch { namespace bsw { namespace otaclient {
class ComponentParameterRef {
public:
    using LoggerPtr  = swupdate::log::Logger::Ptr;
    using PersistPtr = swupdate::per::Persistence::Ptr;
    ComponentParameterRef(LoggerPtr& l, PersistPtr& p, DataMgr::Ptr& d)
        : log(l), persistence(p), dataMgr(d) {}
    LoggerPtr  log;
    PersistPtr persistence;
    DataMgr::Ptr dataMgr;
    int componentId{0};
};
}}}