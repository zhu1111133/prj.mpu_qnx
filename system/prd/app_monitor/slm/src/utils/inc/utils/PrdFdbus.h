#ifndef PRD_FDBUS_H
#define PRD_FDBUS_H

#include <functional>
#include "CBaseWorker.h"
#include "CMethodLoopTimer.h"

#ifdef FDBUS_VERSION_5_4
    #define GENERIC_FDB_ST_MSG_DECODE_FAIL FDB_ST_MSG_DECODE_FAIL
#else
    #define GENERIC_FDB_ST_MSG_DECODE_FAIL NFdbBase::FDB_ST_MSG_DECODE_FAIL
#endif

#define STR_MODULE_CLIENT_ID "com.bosch.cm.prd"
#define STR_MODULE_PROC_NAME PRD_EXE_NAME

namespace prd
{
#ifdef FDBUS_VERSION_5_4
    using CBaseWorker = ipc::fdbus::CBaseWorker;
    using CBaseJob = ipc::fdbus::CBaseJob;
    template<typename T>
    using CMethodLoopTimer = ipc::fdbus::CMethodLoopTimer<T>;
#endif

class GenericJob : public CBaseJob
{
public:
    explicit GenericJob(const std::function<void()> &action)
        : CBaseJob()
        , action_(action)
    {}
protected:
#ifdef FDBUS_VERSION_5_4
    void run(Ptr& ref) override
#else 
    virtual void run(CBaseWorker* worker, Ptr& ref) override
#endif    
    {
        static_cast<void>(ref);
        action_();
    }

private:
    const std::function<void()> action_;     
};

} // namespace prd
#endif /* PRD_FDBUS_H */

