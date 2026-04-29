#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_
//PRQA S 2300,1800,2120,2203 EOF
extern bool g_programming_session;

#include <diagapp/dataidentifier_myport.h>
#include <ara/diag/internal/sessioncontrol_proxy.h>

void waitForServiceAndTrigger(uint16_t clientAddress);

namespace diagapp {

class MyReadWrite : public DataIdentifier_MyPort {
public:
     MyReadWrite(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class Read_OTA_Mode : public DataIdentifier_MyPort {
public:
     Read_OTA_Mode(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class Read_Active_Session : public DataIdentifier_MyPort {
public:
     Read_Active_Session(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

} // namespace diagapp

#endif