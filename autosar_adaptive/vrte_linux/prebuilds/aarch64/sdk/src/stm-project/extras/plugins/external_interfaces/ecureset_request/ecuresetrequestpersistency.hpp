//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestpersistency.hpp
/// @brief     Header of persistency class for ecuresetrequest
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef ECURESETREQUESTPERSISTENCY_HPP_INCLUDED
#define ECURESETREQUESTPERSISTENCY_HPP_INCLUDED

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

/// @brief This class shall make accessing the persisted ecureset values
///        easier to store and receive.
class CEcuResetPersistency
{
public:
    /// @brief Constructor
    ///
    /// @param f_persistency    Reference to PersistencyManager
    CEcuResetPersistency(persistency::CIPersistencyHandler& f_persistency);

    /// @brief Check if rapid shutdown flag is set
    ///
    /// @return  returns rapid shutdown value that is stored persistently
    bool isRapidShutdownEnabled();

    /// @brief Change rapid shutdown flag value
    ///
    /// @param f_enabled the value that should be taken by the flag
    void changeRapidShutdownFlag(bool f_enabled);

protected:
    // Reference to PersistencyHandler
    persistency::CIPersistencyHandler& m_persistency;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // ECURESETREQUESTPERSISTENCY_HPP_INCLUDED
