#ifndef BOSCH_VRTE_STM_SH_SUPERVISIONHANDLER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_SUPERVISIONHANDLER_HPP_INCLUDED

#include <chrono>
#include <cstdint>
#include <string>


#include "alivesupervision.hpp"
#include "isupervisionhandler.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace sh
{

class SupervisionHandler : public ISupervisionHandler
{
public:
    /// @brief Constructor
    /// @param f_eh                        : Reference to the event handler
    /// @param f_heartbeatTimeoutMs        : Heartbeat timer used for the alive supervision
    SupervisionHandler(EventId event_id, std::chrono::milliseconds f_heartbeatTimeoutMs);

    ~SupervisionHandler() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(SupervisionHandler);

    void Run();

    void Stop() const;
    void DeInit();
    void handleEvent(uint64_t f_event, const std::string& f_data);
protected:
    AliveSupervision    m_alivesupervison;
};

}  // namespace sh
}  // namespace stm

#endif  // BOSCH_VRTE_STM_SH_SUPERVISIONHANDLER_HPP_INCLUDED
