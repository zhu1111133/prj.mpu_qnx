#ifndef BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED

namespace stm
{
namespace sh
{

class ISupervisionHandler
{
public:
    /// @brief The alive supervision reports a heartbeat
    virtual void reportAliveSupervisionHeartbeat() = 0;
    virtual ~ISupervisionHandler() noexcept = default;
};

}  // namespace sh
}  // namespace stm

#endif  // BOSCH_VRTE_STM_SH_ISUPERVISIONHANDLER_HPP_INCLUDED
