#ifndef COMMON_EINC_IEINC_STATE_OBSERVER_HPP
#define COMMON_EINC_IEINC_STATE_OBSERVER_HPP

namespace stm
{
namespace ipc
{
class IEincStateObserver
{
public:
    /// @brief when first time connected, report only once
    virtual void Online() = 0;

    virtual ~IEincStateObserver() noexcept = default;
};

}  // namespace ipc
}  // namespace stm


#endif // COMMON_EINC_IEINC_STATE_OBSERVER_HPP
