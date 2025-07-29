#ifndef CRYPTO_SERVICE_SVC_DATASTORE_KEYWRAPPER_HPP_
#define CRYPTO_SERVICE_SVC_DATASTORE_KEYWRAPPER_HPP_

#include <memory>
#include <mutex>

namespace svc
{
namespace crypto
{
namespace datastore
{
namespace keywrapper
{
struct Data
{
    std::uint32_t KeyId{0U};
};

class DataWrapper
{
public:
    using Sptr = std::shared_ptr<DataWrapper>;

    void Set(const Data data);
    void SetKey(std::uint32_t id);

    Data Get() const;

private:
    mutable std::mutex mMutex{};
    Data mData{};
};

} // namespace keywrapper
} // namespace datastore
} // namespace crypto
} // namespace svc

#endif
