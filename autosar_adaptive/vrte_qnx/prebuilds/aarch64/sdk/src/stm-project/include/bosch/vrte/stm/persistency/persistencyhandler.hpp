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
/// @file      include/bosch/vrte/stm/persistency/persistencyhandler.hpp
/// @brief     Implementation header of persistency handler
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef BOSCH_VRTE_STM_PERSISTENCY_PERSISTENCYHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_PERSISTENCY_PERSISTENCYHANDLER_HPP_INCLUDED

#include "bosch/vrte/stm/persistency/ipersistencyhandler.hpp"

#include "ara/core/instance_specifier.h"
#include "ara/per/key_value_storage.h"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <mutex>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{
/// @brief Implement in project for CIPersistencyHandler interface
class CPersistencyHandler : public CIPersistencyHandler
{
public:
    /// @brief constructor
    /// @param[in] f_storagePortName : Required port configured in component description
    explicit CPersistencyHandler(const ara::core::StringView f_storagePortName);

    /// @brief default destructor
    ~CPersistencyHandler() override = default;

    // delete default, copy and move constructor and assignment ops
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPersistencyHandler);
    CPersistencyHandler() = delete;

    /// @brief This function shall implement the logic to write a value to the file for a given key
    /// @param[in] f_key  :  Key
    /// @param[in] f_value :  Value
    /// @returns Result of operation (success/failure)
    bool writeToFile(const ara::core::StringView f_key, const ara::core::StringView f_value) override;

    /// @brief This function shall implement the logic to retrieve data from the file identified by a key
    /// @param[in] f_key   : Key
    /// @param[out] f_value : Value
    /// @returns Result of operation (success/failure)
    bool readFromFile(const ara::core::StringView f_key, String& f_value) const override;

    /// @brief This function shall implement the logic to reset a key
    /// @param[in] f_key : Key
    /// @returns Result of operation (success/failure)
    bool resetValue(const ara::core::StringView f_key) override;

    /// @brief This function triggers syncToStorage()
    /// @returns Result of operation (success/failure)
    bool flush() override;

    /// @brief This function shall check the result of KVS initialization
    /// @return: True if initialization is successful, false for other
    bool isInitializedSuccess() override;

private:
    /// @brief This function shall implement the initialization routine for establishing the connection with underlying
    /// persitency manager
    void initialize() override;

    //! Attribute to store the storage port name. This name is configured in the deployed arxml as required port and is
    //! used to get the file handle from ara::per
    String m_storagePortName;
    //! Key-value storage handle
    ara::per::SharedHandle<ara::per::KeyValueStorage> m_kvsHandle;
};
}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PERSISTENCY_PERSISTENCYHANDLER_HPP_INCLUDED
