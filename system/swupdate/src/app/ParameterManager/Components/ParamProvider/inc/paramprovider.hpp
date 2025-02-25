

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/pkg_manager_test/Components/ParamProvider/ParamProvider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ParamProvider_HPP
#define ParamProvider_HPP
#include "ara/com/types.h"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "com/bosch/wave3/param/paraminterfacepackage_skeleton.h"
#include "com/bosch/wave3/param/paraminterfacepackage_common.h"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using com::bosch::wave3::param::OutputFinish;
using com::bosch::wave3::param::OutputGetInfo;
using com::bosch::wave3::param::OutputInstall;
using com::bosch::wave3::param::OutputRollback;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class ParamProvider : public EventService, public com::bosch::wave3::param::skeleton::ParamInterfacePackageSkeleton
{
public:
    using Ptr = std::unique_ptr<ParamProvider>;
    /// Explicit parameterized constructor
    ParamProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode);

    /// Copy Semantics
    ParamProvider(const ParamProvider&) = delete;
    /// Move Semantics
    ParamProvider(ParamProvider&& that) noexcept = delete;
    /// Copy Semantics
    ParamProvider& operator=(const ParamProvider& that) = delete;
    /// Move Semantics
    ParamProvider& operator=(ParamProvider&&) = delete;

    /// Virtual destructor
    ~ParamProvider() override;

public:
    void start() override;
    void stop() override;

    ara::core::Future<OutputGetInfo> GetInfo(void) override;
    ara::core::Future<OutputInstall> Install(const ParamPackagePathType packagePath, const ParamManifestPathType manifestPath) override;
    ara::core::Future<OutputFinish> Finish(void) override;
    ara::core::Future<OutputRollback> Rollback(void) override;

    using DoPromiseType = ara::core::Variant<ara::core::Promise<OutputGetInfo>,
                                             ara::core::Promise<OutputInstall>,
                                             ara::core::Promise<OutputFinish>,
                                             ara::core::Promise<OutputRollback>>;  /// using ara::core::Variant

private:
    void InstallRes(Message& msg);
    void FinishRes(Message& msg);
    void RollbackRes(Message& msg);

    void logCnt() const;
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "ParamProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    ara::com::InstanceIdentifier m_id;
    PkgMgr::Ptr m_pkgMgr;
    // UcmReqCounter m_reqCounter{};
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //ParamProvider_HPP
