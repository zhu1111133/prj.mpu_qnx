//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   SesReporter.cpp
/// @brief  Declaration/Definition of SesReporter
/// @copyright DENSO Corporation 2024
/// @author Yuki Yasui
//=============================================================================

#include "SesReporter.hpp"
#include "log/ILog.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"

namespace exm
{
namespace ses
{
//clang-format off
#ifdef __PHM_ACTIVATED__
// The generator call of vrteb_generate_phm() the file "se_exm.cpp" is
// not generated at the time the related CMakeLists.txt file the build .
// So for the moment we use the below
// copy/paste code from "se_exm.cpp".
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
ara::core::StringView        g_se_alive_sup_exm_rportInstancePath("exm/RootSwComponentPrototype_exm/se_alive_sup_exm_RPort");
/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
// coverity[autosar_cpp14_m3_4_1_violation] Scope cannot be reduced because it would result in dead code
// This heap allocation is reported on a global variable, which is initialized at compile time, thus it's not after exm is running.
ara::core::InstanceSpecifier g_se_alive_sup_exm_rportInstance = ara::core::InstanceSpecifier::Create(g_se_alive_sup_exm_rportInstancePath).Value();
/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
// coverity[autosar_cpp14_m3_4_1_violation] Scope cannot be reduced because it would result in dead code
exm::utils::PmrUniquePtr<
        ara::phm::SupervisedEntity<ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints>,
        exm::utils::DaemonMemoryPool>
        g_pseAliveSupervisionExm{};
#endif
//clang-format on

SesReporter::SesReporter() : ISesReporter(), m_notificationFlg(false), m_seCreateFailed(false) {}

void SesReporter::enableNotification()
{
    m_notificationFlg = true;
    log::Log(Severity::INFO, "SesReporter::enableNotification: Enable checkpoint notifications to phm.");
}

void SesReporter::disableNotification()
{
    m_notificationFlg = false;
    log::Log(Severity::INFO, "SesReporter::disableNotification: Disable checkpoint notifications to phm.");
}

void SesReporter::notificateCheckpoint()
{
#ifdef __PHM_ACTIVATED__
    if (m_notificationFlg != false)
    {
        if (!g_pseAliveSupervisionExm && m_seCreateFailed == false)
        {
            try
            {
                log::Log(Severity::INFO, "g_pseAliveSupervisionExm object create");
                // ara::phm::SupervisedEntity may throw a runtime_error or bad_alloc exception in its constructor.
                g_pseAliveSupervisionExm = exm::utils::exm_make_unique<
                        ara::phm::SupervisedEntity<ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints>,
                        exm::utils::DaemonMemoryPool>(g_se_alive_sup_exm_rportInstance);
            }
            catch (const std::runtime_error& e)
            {
                exm::log::MessageString log_message;
                static_cast<void>(
                        log_message.TryPrintIntoAsFarAsPossible("std::runtime_error caught when creating SupervisedEntity: %s ", e.what()));
                log::Log(Severity::ERROR, log_message.AsStr());
                m_seCreateFailed = true;
            }
            catch (const std::bad_alloc& e)
            {
                exm::log::MessageString log_message;
                static_cast<void>(
                        log_message.TryPrintIntoAsFarAsPossible("std::bad_alloc caught when creating SupervisedEntity: %s ", e.what()));
                log::Log(Severity::ERROR, log_message.AsStr());
                m_seCreateFailed = true;
            }
        }

        if (g_pseAliveSupervisionExm)
        {
            g_pseAliveSupervisionExm->ReportCheckpoint(
                    ara::phm::supervised_entities::se_alive_supervision_exm::Checkpoints::TimeoutServerAliveCheck_0);
        }
    }
    else
    {
        if (g_pseAliveSupervisionExm)
        {
            g_pseAliveSupervisionExm.reset();
        }
    }
#endif
}

} // namespace ses
} // namespace exm
