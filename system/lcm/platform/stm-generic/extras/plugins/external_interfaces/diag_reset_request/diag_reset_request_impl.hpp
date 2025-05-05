#ifndef DIAGRESETREQUESTIMPL_HPP_INCLUDED
#define DIAGRESETREQUESTIMPL_HPP_INCLUDED

#include "ecucfg/iconfigmanager.hpp"
#include "ecucfg/specificprojectconfig.hpp"

#include "global_config.hpp"
#include "utilitymacros.hpp"

#include "ara/sm/triggerin_diag_reset_request_skeleton.h"

#include <string>
#include <atomic>

namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

class CDiagResetRequestImpl : public ara::sm::skeleton::TriggerIn_Diag_Reset_RequestSkeleton
{
public:
    CDiagResetRequestImpl(
        const ecucfg::CIConfigManager &f_ecucfg,
        persistency::CIPersistencyHandler &f_persistency);

    ~CDiagResetRequestImpl() noexcept
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    void Stop();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CDiagResetRequestImpl);

    ara::core::Future<ara::sm::OutputDiagResetRequest> DiagResetRequest(const ara::sm::diagResetType reqResetType) override;

private:

    void handleResetRequestToMcu() const;

    uint8_t _reset_type;
    std::atomic<bool> _request_flag;
};

}  // namespace eh
}  // namespace stm

#endif  // DIAGRESETREQUESTIMPL_HPP_INCLUDED
