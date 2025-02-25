#ifndef COMMON_ISTARTUP_PHASE_NOTIFIER_HPP
#define COMMON_ISTARTUP_PHASE_NOTIFIER_HPP

namespace stm
{
class IStartupPhaseNotifier
{
public:
    /// @brief means that init phase has passed
    /// @param state 
    virtual void InitDone() = 0;

    virtual ~IStartupPhaseNotifier() noexcept = default;
};

}  // namespace stm


#endif // COMMON_ISTARTUP_PHASE_NOTIFIER_HPP
