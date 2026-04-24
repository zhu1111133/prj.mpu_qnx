#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_
//PRQA S 2300,1800,2120,2203 EOF
extern bool g_reset_flag;

#include <diagapp/dataidentifier_myport.h>
#include <ara/diag/internal/sessioncontrol_proxy.h>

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

} // namespace diagapp

namespace dia {

class ExternalSessionTriggerApp
{
public:
   ExternalSessionTriggerApp();

   ~ExternalSessionTriggerApp();

   void waitForServiceAndTrigger( uint16_t clientAddress );

private:
   void onServiceAvailable(
      ara::com::ServiceHandleContainer<ara::diag::internal::proxy::SessionControlProxy::HandleType> handles,
      ara::com::FindServiceHandle findHandle ); 

   std::unique_ptr<ara::diag::internal::proxy::SessionControlProxy> m_sessionControlProxy;
   std::mutex              m_mutex;
   std::condition_variable m_cv;
   bool                    m_triggered { false };
   uint16_t                m_clientAddress { 0x0767 };
};

} // namespace dia

#endif