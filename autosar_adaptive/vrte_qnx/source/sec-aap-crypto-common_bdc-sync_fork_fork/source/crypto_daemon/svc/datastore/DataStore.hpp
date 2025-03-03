/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_DATASTORE_DATASTORE_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_DATASTORE_HPP_

#include <mutex>
#include <unordered_map>

#include "HashFunc.hpp"
#include "Kdf.hpp"
#include "KeyWrapper.hpp"

namespace svc
{
namespace crypto
{
namespace datastore
{
template<typename T>
class DataStore
{
public:
    /// @brief adds data
    /// @param[in] id the identifier of required data
    void Add(std::uint64_t id)
    {
        // coverity[autosar_cpp14_m0_1_9_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        std::unique_lock<std::mutex> l{mMutex};
        mData[id] = std::make_shared<T>();
    }

    /// @brief removes data
    /// @param[in] id the identifier of required data
    void Remove(std::uint64_t id)
    {
        // coverity[autosar_cpp14_m0_1_9_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        std::unique_lock<std::mutex> l{mMutex};
        static_cast<void>(mData.erase(id));
    }

    /// @brief gets data
    /// @param[in] id the identifier of required data
    /// @returns map between context id and its data
    std::shared_ptr<T> Get(std::uint64_t id)
    {
        // coverity[autosar_cpp14_m0_1_9_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        std::unique_lock<std::mutex> l{mMutex};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto it = mData.find(id);
        if (it == mData.end())
        {
            return {};
        }
        return it->second;
    }

private:
    /// @brief sincronizes access to data
    std::mutex mMutex{};

    /// @brief mapping between context id and its data
    std::unordered_map<std::uint64_t, std::shared_ptr<T>> mData{};
};

class Instance
{
public:
    /// @brief kdf::DataWrapper instance
    DataStore<kdf::DataWrapper> Kdf{};

    /// @brief hashfunc::DataWrapper instance
    DataStore<hashfunc::DataWrapper> HashFunc{};

    /// @brief keywrapper::DataWrapper instance
    DataStore<keywrapper::DataWrapper> KeyWrapper{};
};

/// @brief gets instance type
/// @returns @c Instance (kdf, hashFunc, keyWrapper)
inline Instance& GetInstance()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static Instance obj{};
    return obj;
}

} // namespace datastore

} // namespace crypto
} // namespace svc
#endif
