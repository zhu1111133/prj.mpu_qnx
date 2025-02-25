#ifndef INCLUDE_PM_IPROCESS_INTEGRITY_NOTIFIER_HPP
#define INCLUDE_PM_IPROCESS_INTEGRITY_NOTIFIER_HPP
#include <cstdint>
namespace stm
{
namespace pm
{

class IProcessIntegrityNotifier
{
public:
    virtual void NotifyProcessIntegrity(uint8_t state) = 0;
    virtual ~IProcessIntegrityNotifier() noexcept = default;
};

}  // namespace pm
}  // namespace stm
#endif /* INCLUDE_PM_IPROCESS_INTEGRITY_NOTIFIER_HPP */
