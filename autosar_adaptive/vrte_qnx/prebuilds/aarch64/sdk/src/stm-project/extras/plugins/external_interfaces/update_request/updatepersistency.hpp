//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_request/updatepersistency.hpp
/// @brief     Handling persisted SOTA values.
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    STM Team
//
//=============================================================================

#ifndef UPDATEPERSISTENCY_HPP_INCLUDED
#define UPDATEPERSISTENCY_HPP_INCLUDED

#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

/// @brief This class shall make accessing the persisted SOTA values
///        easier to store and receive.
class CUpdatePersistency
{
public:
    /// @brief Constructor
    ///
    /// @param f_persistency    Reference to PersistencyManager
    CUpdatePersistency(persistency::CIPersistencyHandler& f_persistency);

    /// @brief Check if an update session is activated in persistency.
    ///
    /// @return                 returns false, if no update session persisted OR if
    ///                         reading from persistency failed.
    bool isUpdateSessionActive() const;

    /// @todo Rename this to setUpdateSessionActive(bool f_updateActive);
    /// @brief Clear stored verify step fg list and unset active update session.
    ///
    /// @param f_updateActive   Whether an active update session shall be persisted.
    /// @return                 false on write error
    bool clear(bool f_updateActive);

    /// @brief Check if persistency is initialized successfully
    ///
    /// @return Result of persistency initialization.
    bool isInitPerSuccess();

protected:
    // Reference to PersistencyHandler
    persistency::CIPersistencyHandler& m_persistency;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // UPDATEPERSISTENCY_HPP_INCLUDED
