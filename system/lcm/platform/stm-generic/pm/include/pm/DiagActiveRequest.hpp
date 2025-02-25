#ifndef EXT_IF_DIAG_ACTIVE_REQUEST_IMPL_HPP_INCLUDED
#define EXT_IF_DIAG_ACTIVE_REQUEST_IMPL_HPP_INCLUDED

#include "ara/sm/triggerin_diag_active_request_skeleton.h"
#include "utilitymacros.hpp"

namespace stm{
namespace eh{


class DiagActiveRequestImpl : public ara::sm::skeleton::TriggerIn_Diag_Active_RequestSkeleton 
{
public:
    /// @brief DiagActiveRequestImpl constructor
    /// @details Constructor of swupdatestate interface function implementation
    DiagActiveRequestImpl();

    /// @brief DiagActiveRequestImpl constructor
    ~DiagActiveRequestImpl() override = default;   /*PRQA S 2135 */
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(DiagActiveRequestImpl);
    void Stop();
#ifndef VRTE_R2408
    void DiagActiveRequest() override;
#else
    ara::core::Future<ara::sm::OutputDiagActiveRequest> DiagActiveRequest() override;
#endif
private:
};

}  // namespace eh
}  // namespace stm

#endif  // ECURESETREQUESTIMPL_HPP_INCLUDED
