#ifndef BOSCH_VRTE_STM_PERSISTENCY_IPERSISTENCYHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_PERSISTENCY_IPERSISTENCYHANDLER_HPP_INCLUDED

#include <string>


namespace stm
{
namespace persistency
{

class CIPersistencyHandler
{
public:
    CIPersistencyHandler() = default;
    virtual ~CIPersistencyHandler() noexcept = default;

    /// @brief: This function shall implement the initialization routine for establishing the connection with underlying
    /// persitency manager
    virtual void Initialize() = 0;

    /// @brief: This function shall implement the logic to write a value to the file for a given key
    /// @param[in]: f_key   : Key
    /// @param[in]: f_value : Value
    /// @returns: Result of operation (success/failure)
    virtual bool WriteToFile(const std::string& f_key, const std::string& f_value) = 0;

    /// @brief: This function shall implement the logic to retrieve data from the file identified by a key
    /// @param[in]:  f_key   : Key
    /// @param[out]: f_value : Value
    /// @returns: Result of operation (success/failure)
    virtual bool ReadFromFile(const std::string& f_key, std::string& f_value) const = 0;

    /// @brief: This function shall implement the logic to sync the data from RAM to physical storage
    virtual bool Flush() = 0;

    /// @brief: This function shall check result of persistency initialization
    /// @returns: True if persistency initialization is successful, false for others.
    virtual bool IsInitializedSuccess() = 0;
};
}  // namespace persistency
}  // namespace stm

#endif  // BOSCH_VRTE_STM_PERSISTENCY_IPERSISTENCYHANDLER_HPP_INCLUDED
