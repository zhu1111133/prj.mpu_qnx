#include "datastore/DataStore.hpp"

namespace svc
{
namespace crypto
{
namespace datastore
{
Instance& GetInstance()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static Instance obj;
    return obj;
}

} // namespace datastore
} // namespace crypto
} // namespace svc
