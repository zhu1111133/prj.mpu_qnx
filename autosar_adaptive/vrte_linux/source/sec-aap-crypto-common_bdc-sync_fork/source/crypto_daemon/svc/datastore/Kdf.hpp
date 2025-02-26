#ifndef CRYPTO_SERVICE_SVC_DATASTORE_KDF_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_KDF_HPP_

#include <memory>
#include <mutex>
#include <vector>

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace kdf
{
struct Data
{
    std::vector<std::uint8_t> Salt{};
    std::uint32_t SrcKmId{0U};
    std::uint64_t AlgId{0UL};
    std::size_t KeySize{0U};
    std::uint32_t Iterations{0U};
};

class DataWrapper
{
public:
    using Sptr = std::shared_ptr<DataWrapper>;

    void Set(const Data& data);
    void SetSalt(const std::uint8_t* buf, std::size_t len);
    void SetSrcKMId(std::uint32_t srcKMId);
    void SetAlgId(std::uint64_t algId);
    void SetKeySize(std::size_t keySize);
    void SetIterations(std::uint32_t iterations);

    Data Get() const;

private:
    mutable std::mutex mMutex{};
    Data mData{};
};

} // namespace kdf
} // namespace datastore
} // namespace crypto
} // namespace svc

#endif
