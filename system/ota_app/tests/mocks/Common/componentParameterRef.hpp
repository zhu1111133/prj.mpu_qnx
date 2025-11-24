#pragma once
#include "mock_core_base.hpp"
#include "datamgr.hpp"
#include "log/logcontextcapturer.hpp"
#include "persistence.hpp"

namespace bosch { namespace bsw { namespace otaclient {

class ComponentParameterRef {
public:
    using LoggerPtr = swupdate::log::Logger::Ptr;
    using PersistPtr = swupdate::per::Persistence::Ptr;
    ComponentParameterRef(LoggerPtr& lg, PersistPtr& per, DataMgr::Ptr& dm)
        : logger(lg), persist(per), dataMgr(dm), componentId(0) {}
    LoggerPtr logger;
    PersistPtr persist;
    DataMgr::Ptr dataMgr;
    int componentId;
};

}}} // namespaces