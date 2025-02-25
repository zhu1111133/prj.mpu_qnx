#ifndef FSMMACHINEFGIMPL_HPP_INCLUDED
#define FSMMACHINEFGIMPL_HPP_INCLUDED
#include <memory>
#include <string>

#include "fsmmachinefg.h"

#include "utilitymacros.hpp"
#include "EventHelper.hpp"

namespace stm
{
namespace fgm
{

class CIFunctionGroup;

class CFsmMachineFgImpl : public fsmmachinefg::FsmBehaviour
{
public:
    CFsmMachineFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup &func_group);
    ~CFsmMachineFgImpl() noexcept = default;    /*PRQA S 2135*/

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmMachineFgImpl);

    void acceptEvent(const uint64_t event, const std::string &fg_state) const;

    static const std::map<std::string, fsmmachinefg::FsmEvent>& getRequestEventMap() {
        return m_state2requestEvent;
    }

    static const std::map<std::string, std::array<fsmmachinefg::FsmEvent, 2>>& getResultEventMap() {
        return m_state2resultEvent;
    }
private:
    const char* getCurrentState() const;

    void entryMachineFgPrepareShutdown(void* pArg) override;
    void entryMachineFgShutdownOS(void* pArg) override;

private:
    enum class EShutdownTriggerType : uint32_t
    {
        kNone = 0,
        kShutdown,
        kShutdownOS
    };

    msg_loop::EventHelper &_event_helper;
    CIFunctionGroup &_func_group;
    std::unique_ptr<fsmmachinefg::Fsm> _fsm{nullptr};
    EShutdownTriggerType m_shutdownType;
    static const std::map<std::string, fsmmachinefg::FsmEvent> m_state2requestEvent;
    static const std::map<std::string, std::array<fsmmachinefg::FsmEvent, 2>> m_state2resultEvent;
};

}  // namespace fgm
}  // namespace stm


#endif  // FSMMACHINEFGIMPL_HPP_INCLUDED
