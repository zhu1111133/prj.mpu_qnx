#ifndef BOSCH_VRTE_STM_PERSISTENCY_PERSISTENCYHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_PERSISTENCY_PERSISTENCYHANDLER_HPP_INCLUDED

#include "persistency/ipersistencyhandler.hpp"

#include "ara/core/instance_specifier.h"
#include "ara/per/key_value_storage.h"
#include "utilitymacros.hpp"

#include <mutex>
#include <string>

namespace stm
{
namespace persistency
{
class CPersistencyHandler : public CIPersistencyHandler
{
public:
    /// @brief: constructor
    /// @param[in] : f_storagePortName : Required port configured in component description
    explicit CPersistencyHandler(const std::string& f_storagePortName);

    /// @brief: default destructor
    ~CPersistencyHandler() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }
    // delete default, copy and move constructor and assignment ops
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPersistencyHandler);
    CPersistencyHandler() = delete;

    /// @brief: This function shall implement the logic to write a value to the file for a given key
    /// @param[in]: f_key   : Key
    /// @param[in]: f_value : Value
    /// @returns: Result of operation (success/failure)
    bool WriteToFile(const std::string& f_key, const std::string& f_value) override;

    /// @brief: This function shall implement the logic to retrieve data from the file identified by a key
    /// @param[in]:  f_key   : Key
    /// @param[out]: f_value : Value
    /// @returns: Result of operation (success/failure)
    bool ReadFromFile(const std::string& f_key, std::string& f_value) const override;

    /// @brief: This function triggers syncToStorage()
    bool Flush() override;

    /// @brief: This function shall check the result of KVS initialization
    /// @return: True if initialization is successful, false for other
    bool IsInitializedSuccess() override;

    /// @brief: This function shall implement the initialization routine for establishing the connection with underlying
    /// persitency manager
    void Initialize() override;

private:

    // Attribute to store the storage port name. This name is configured in the deployed arxml as required port and is
    // used to get the file handle from ara::per
    std::string m_storagePortName;
    // Key-value storage handle
    ara::per::SharedHandle<ara::per::KeyValueStorage> m_kvsHandle;
};
}  // namespace persistency
}  // namespace stm

#endif  // BOSCH_VRTE_STM_PERSISTENCY_PERSISTENCYHANDLER_HPP_INCLUDED
