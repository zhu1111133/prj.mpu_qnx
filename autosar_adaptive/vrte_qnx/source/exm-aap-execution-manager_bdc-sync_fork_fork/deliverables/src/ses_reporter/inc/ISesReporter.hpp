//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ISesReporter.hpp
/// @brief     Declaration/Definition of ISesReporter
/// @copyright DENSO Corporation 2024
/// @author    Yuki Yasui
//=============================================================================
#ifndef EXM_ISESREPORTER_HPP_INCLUDED
#define EXM_ISESREPORTER_HPP_INCLUDED

namespace exm
{
namespace ses
{

/// @brief Class for reporting checkpoints to phm.
class ISesReporter
{
public:
    /// @brief Destructor.
    ~ISesReporter() = default;

    /// @brief Constructor
    ISesReporter() = default;

    // rule of five
    /// @brief Copy constructor that creates the ISesReporter.
    ISesReporter(const ISesReporter&) = delete;

    /// @brief Move constructor that creates the ISesReporter.
    ISesReporter(ISesReporter&&) = delete;

    /// @brief Disable copy-assign another ISesReporter to this instance.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ISesReporter& operator=(const ISesReporter&) = delete;

    /// @brief Move operation disabled for this class.
    /// @param other  the other instance
    /// @returns *this, containing the contents of @a other
    ISesReporter& operator=(ISesReporter&&) = delete;

    /// @brief enable notification flg
    /// @param None.
    /// @return void
    virtual void enableNotification() = 0;

    /// @brief disable notification flg
    /// @param None.
    /// @return void
    virtual void disableNotification() = 0;

    /// @brief notification checkpoint
    /// @return void
    virtual void notificateCheckpoint() = 0;

};

} // namespace ses
} // namespace exm

#endif //
