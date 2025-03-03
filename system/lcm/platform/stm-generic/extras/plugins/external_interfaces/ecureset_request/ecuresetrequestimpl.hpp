#ifndef ECURESETREQUESTIMPL_HPP_INCLUDED
#define ECURESETREQUESTIMPL_HPP_INCLUDED

#include "ecucfg/iconfigmanager.hpp"
#include "ecucfg/specificprojectconfig.hpp"

#include "ara/diag/cancellation_handler.h"
#include "ara/diag/ecu_reset_request.h"
#include "ara/diag/meta_info.h"

#include "FutureEventHelper.hpp"
#include "global_config.hpp"
#include "utilitymacros.hpp"

#include <string>

namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{


class CEcuResetRequestImpl : public ara::diag::EcuResetRequest
{
public:
    CEcuResetRequestImpl(
        const ecucfg::CIConfigManager &f_ecucfg,
        const std::string &f_port,
        persistency::CIPersistencyHandler &f_persistency);

    ~CEcuResetRequestImpl() noexcept    /*PRQA S 2135*/
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CEcuResetRequestImpl);

    ara::core::Future<void> EnableRapidShutdown(
        bool enable,
        const ara::diag::MetaInfo &metaInfo,
        ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<void> RequestReset(
        ara::diag::ResetRequestType resetType,
        ara::core::Optional<std::uint8_t> id,
        const ara::diag::MetaInfo& metaInfo,
        ara::diag::CancellationHandler cancellationHandler) override;

    void ExecuteReset(const ara::diag::MetaInfo &metaInfo) override;

    void Stop();
private:

    void handleResetRequestToMcu() const;

    void handleAliveTokenReqMsg(Message &msg);
    void handleRequestReset(ara::diag::ResetRequestType reset_type, msg_loop::SeqId seq_id);

private:
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<void>>;
    
    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;

    uint8_t _reset_type{INVALID_RESET};
};

}  // namespace eh
}  // namespace stm

#endif  // ECURESETREQUESTIMPL_HPP_INCLUDED
