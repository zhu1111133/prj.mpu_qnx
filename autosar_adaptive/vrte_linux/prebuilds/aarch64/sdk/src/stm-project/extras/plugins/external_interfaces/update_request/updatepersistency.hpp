//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_request/updatepersistency.hpp
/// @brief     Handling persisted SOTA values.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    STM Team
//
//=============================================================================

#ifndef UPDATEPERSISTENCY_HPP_INCLUDED
#define UPDATEPERSISTENCY_HPP_INCLUDED

#include <string>
#include <vector>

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
    bool isUpdateSessionActive();

    /// @brief Clear stored verify step fg list and unset active update session.
    ///
    /// @param f_updateActive   Whether an active update session shall be persisted.
    void clear(bool f_updateActive);

    /// @brief Add given list of function group names to the already stored list.
    ///
    /// @param f_fgs            List of function group names
    void addVerifyUpdateFGs(const std::vector<std::string>& f_fgs);

    /// @brief Get all function group names used in the verify update calls
    ///        of this update session.
    ///
    /// @return                 List of function group names.
    std::vector<std::string> getVerifyUpdateFGs() const;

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
