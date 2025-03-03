#ifndef FSMSYSMODEFGIMPL_HPP_INCLUDED
#define FSMSYSMODEFGIMPL_HPP_INCLUDED
#include <memory>
#include "fsmsysmodefg.h"
#include "EventHelper.hpp"
#include "utilitymacros.hpp"

#include <cstdint>
#include <string>


namespace stm
{

namespace fgm
{

class CIFunctionGroup;

class CFsmSysModeFgImpl : public fsmsysmodefg::FsmBehaviour
{
public:
    CFsmSysModeFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg);
    ~CFsmSysModeFgImpl() noexcept = default;    /*PRQA S 2135*/

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmSysModeFgImpl);

    // CIPluginFsmBase implementation
    const char* getCurrentState() const;
    void        acceptEvent(const uint64_t f_event, const std::string& f_data) const;

    static const std::map<std::string, fsmsysmodefg::FsmEvent>& getRequestEventMap() {
        return m_state2requestEvent;
    }

    static const std::map<std::string, std::array<fsmsysmodefg::FsmEvent, 2>>& getResultEventMap() {
        return m_state2resultEvent;
    }
protected:
    msg_loop::EventHelper &_event_helper;
    CIFunctionGroup&        m_fg;
    std::unique_ptr<fsmsysmodefg::Fsm> m_fsm{nullptr};

    void requestSetStateCalibrate(void* pArg) override;
    void requestSetStateVerify(void* pArg) override;
    void requestSetStateOff(void* pArg) override;
    void requestSetStateOn(void* pArg) override;
    void requestSetStateHIL(void* pArg) override;
    void requestSetStateHOL(void* pArg) override;
    void requestSetStateSWUpdate(void* pArg) override;
    void requestSetStateDV(void* pArg) override;
    void requestSetStateCF(void* pArg) override;
    void requestSetStateEOL(void* pArg) override;
    void requestSetStateRCM(void* pArg) override;

private:
    static const std::map<std::string, fsmsysmodefg::FsmEvent> m_state2requestEvent;
    static const std::map<std::string, std::array<fsmsysmodefg::FsmEvent, 2>> m_state2resultEvent;
};

}  // namespace fgm
}  // namespace stm


#endif  // FSMSYSMODEFGIMPL_HPP_INCLUDED
