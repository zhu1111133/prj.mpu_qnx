#ifndef CRYPTO_SERVICE_SVC_DATASTORE_HASHFUNC_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_HASHFUNC_HPP_

#include <memory>
#include <mutex>
#include <vector>

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace hashfunc
{
struct Data
{
    std::vector<std::uint8_t> Digest{};
};

class DataWrapper
{
public:
    using Sptr = std::shared_ptr<DataWrapper>;

    void Set(const Data& data);
    void SetDigest(const std::vector<std::uint8_t>& digest);

    Data Get() const;

    // Get digest value and size
    // returns: true if digest not empty, false otherwise
    bool GetDigest(std::uint8_t* digest, size_t& digestSize) const;

private:
    mutable std::mutex mMutex{};
    Data mData{};
};

} // namespace hashfunc
} // namespace datastore
} // namespace crypto
} // namespace svc

#endif
