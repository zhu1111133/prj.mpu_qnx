#pragma once
#include "mock_core_base.hpp"
#include "persistence.hpp"

namespace bosch { namespace bsw { namespace otaclient {

struct OtaPersistence {
    static UInt32 getTransStateFlag(swupdate::per::Persistence::Ptr&, UInt32 def){ return def; }
    static void   setTransStateFlag(swupdate::per::Persistence::Ptr&, UInt32){}

    static swupdate::com::UpgradeResultType getUcmState(swupdate::per::Persistence::Ptr&, swupdate::com::UpgradeResultType def){
        return def;
    }
    static void setUcmState(swupdate::per::Persistence::Ptr&, swupdate::com::UpgradeResultType){}

    static String getRequestedPackage(swupdate::per::Persistence::Ptr&, const String& def){
        return def;
    }
};

}}} // namespaces