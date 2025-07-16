//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      SesReporter.hpp
/// @brief     Declaration/Definition of SesReporter
/// @copyright DENSO Corporation 2024
/// @author    Yuki Yasui
//=============================================================================
#ifndef EXM_SESREPORTER_HPP_INCLUDED
#define EXM_SESREPORTER_HPP_INCLUDED

#ifdef __PHM_ACTIVATED__
#include "ara/phm/supervised_entity.h"

// Include the generated header files for the Supervised Entities
#include "ara/phm/supervised_entities/se_alive_supervision_exm.h"
#include "ara/phm/supervised_entities/InstanceSpecifiers/se_exm.h"
#endif

#include "ISesReporter.hpp"

namespace exm
{
namespace ses
{

/// @brief Class for reporting checkpoints to phm.
class SesReporter : public ISesReporter 
{
public:
    /// @brief Destructor.
    ~SesReporter() = default;

    /// @brief Constructor
    SesReporter();

    // rule of five
    /// @brief Copy constructor that creates the SesReporter.
    SesReporter(const SesReporter&) = delete;

    /// @brief Move constructor that creates the SesReporter.
    SesReporter(SesReporter&&) = delete;

    /// @brief Disable copy-assign another SesReporter to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    SesReporter& operator=(const SesReporter&) = delete;

    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    SesReporter& operator=(SesReporter&&) = delete;

    /// @brief enable notification flg
    /// @param None.
    /// @return void
    void enableNotification() override;

    /// @brief disable notification flg
    /// @param None.
    /// @return void
    void disableNotification() override;

    /// @brief notification checkpoint
    /// @return void
    void notificateCheckpoint() override;

private:
    bool m_notificationFlg; ///< @brief notification flg
    bool m_seCreateFailed; ///< @brief SupervisedEntity create failed flg
};

} // namespace ses
} // namespace exm

#endif //
