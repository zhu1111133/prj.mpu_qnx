#ifndef RB_DIAG_H
#define RB_DIAG_H

#include "ara/diag/generic_data_identifier.h"
#include "ara/diag/generic_routine.h"
#include "ara/diag/service_validation.h"
#include "ara/diag/generic_uds_service.h"
#include "ara/diag/conversation.h"

namespace Diag
{
namespace MDiag
{

class DiagServer : public ara::diag::GenericDataIdentifier, ara::diag::GenericRoutine, ara::diag::ServiceValidation, ara::diag::GenericUDSService
{
private:
    
    DiagServer(const DiagServer&) = delete;
    DiagServer& operator=(const DiagServer&) = delete;
    static DiagServer* mDiagServicePtr;
    std::atomic<bool> invoked_28;               // whether 28 req was handled before
    std::atomic<bool> invoked_85;               // whether 85 req was handled before
    ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
    Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;
    
    ara::core::Future<void> Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData,
                                  const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                          const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
        const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;
         
    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                                   const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;
    
    ara::core::Future<ara::diag::GenericUDSService::OperationOutput> HandleMessage(std::uint8_t sid,
                                                                                   ara::core::Span<const std::uint8_t> requestData,
                                                                                   const ara::diag::MetaInfo& metaInfo,
                                                                                   ara::diag::CancellationHandler cancellationHandler) override;
    
    ara::core::Future<void> Validate(ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo) override;
    ara::core::Future<void> Confirmation(ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& metaInfo) override;

    int32_t vProcessMessage(const std::tuple<uint8_t, uint8_t, uint16_t>& msgId, std::vector<uint8_t>& req, std::vector<uint8_t>& response);
    void subscribeSessionNotifier();
    void sessionChangedNotifier(ara::diag::SessionControlType type);

public:
    DiagServer(const ara::core::InstanceSpecifier& didSpecifier, 
            const ara::core::InstanceSpecifier& ridSpecifer, 
            const ara::core::InstanceSpecifier& valSpecifer, 
            const ara::core::InstanceSpecifier& udsSpecifer);
    ~DiagServer(); /*PRQA S 2135 # RB_DEVIATION_PJ-W3_qac_2135*/
    static DiagServer* createInstance();
    static DiagServer* getInstance();
    void start();
    void stop();
};

}   // end of namespace MDiag
}   // end of namespace Diag

#endif
