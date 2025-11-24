/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Bosch Global Software Technologies Company Limited. 
/// All rights reserved.
/// ==============================================================================

/// @brief
/// @copyright  Bosch Global Software Technologies Company Limited
/// @author             Nguyen Huu Nghia (MS/EDS12-XC)
/// @remarks

#ifndef OTAPERSISTENCE_HPP
#define OTAPERSISTENCE_HPP
#include "mock_core_base.hpp"
#include "../persistence.hpp"
#include "log/logcontextcapturer.hpp"
#include "event.hpp"
#include "eventservice.hpp"

namespace bosch { namespace bsw { namespace otaclient {

struct OtaPersistence {
    static UInt32 getTransStateFlag(swupdate::per::Persistence::Ptr&, UInt32 def){ return def; }
    static void   setTransStateFlag(swupdate::per::Persistence::Ptr&, UInt32){}

    static swupdate::com::UpgradeResultType getUcmState(swupdate::per::Persistence::Ptr&,
                                                        swupdate::com::UpgradeResultType def){ return def; }
    static void setUcmState(swupdate::per::Persistence::Ptr&, swupdate::com::UpgradeResultType){}

    static bosch::bsw::String getRequestedPackage(swupdate::per::Persistence::Ptr&,
                                                  const bosch::bsw::String& def){ return def; }

    static void setStartUpdateFlag(swupdate::per::Persistence::Ptr&, bool) {}
    static void setStartActivateFlag(swupdate::per::Persistence::Ptr&, bool) {}
    static void setSystemModeFlag(swupdate::per::Persistence::Ptr&, bool) {}
};

}}}

namespace bosch { namespace bsw { namespace ucm {
using OtaPersistence = bosch::bsw::otaclient::OtaPersistence;
struct DataMgr { using Ptr = std::shared_ptr<DataMgr>; DataMgr(swupdate::log::Logger::Ptr, swupdate::per::Persistence::Ptr){} };
struct ComponentParameterRef {
    ComponentParameterRef(bosch::bsw::swupdate::log::Logger::Ptr& log, bosch::bsw::swupdate::per::Persistence::Ptr& per, DataMgr::Ptr& dataMgr)
        : log{log}
        , persistence{per}
        , dataMgr{dataMgr}
    {
    }
    bosch::bsw::swupdate::log::Logger::Ptr& log;
    bosch::bsw::swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};
class FunctionManager : public swupdate::app::EventService 
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;
    explicit FunctionManager(ComponentParameterRef&, std::unique_ptr<swupdate::com::Event>);
    void start() override;
    void stop() override;
protected:
    void Recv() override;

};

}}}

namespace bosch { namespace bsw { namespace ucmm {
using OtaPersistence = bosch::bsw::otaclient::OtaPersistence;
struct DataMgr { using Ptr = std::shared_ptr<DataMgr>; explicit DataMgr(swupdate::log::Logger::Ptr){} };
struct ComponentParameterRef
{
    ComponentParameterRef(bosch::bsw::swupdate::log::Logger::Ptr& log, bosch::bsw::swupdate::per::Persistence::Ptr& per, DataMgr::Ptr& dataMgr)
        : log{log}
        , persistence{per}
        , dataMgr{dataMgr}
    {
    }
    bosch::bsw::swupdate::log::Logger::Ptr& log;
    bosch::bsw::swupdate::per::Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};
class FunctionManager : public swupdate::app::EventService 
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;
    explicit FunctionManager(ComponentParameterRef&, std::unique_ptr<swupdate::com::Event>);
    void start() override;
    void stop() override;
protected:
    void Recv() override;

};

}}}

#endif  //OTAPERSISTENCE_HPP
