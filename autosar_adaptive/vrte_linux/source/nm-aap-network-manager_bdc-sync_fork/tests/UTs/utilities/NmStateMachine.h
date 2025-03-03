#ifndef NMSTATEMACHINE_H_INCLUDED
#define NMSTATEMACHINE_H_INCLUDED

#include <NmMessage.h>

namespace nm
{

///@brief state type definition for NM StateMachine
enum class ENmStateType
{
    noCom,
    fullCom,
};

///@brief common interface of Vlan / PN state machine
class CNmStateMachine
{
public:
    CNmStateMachine() : m_nmMessageReceivedHandler(nullptr) {}
    virtual ~CNmStateMachine() { m_nmMessageReceivedHandler = nullptr; }

    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());
    MOCK_METHOD0(getCurrentState, ENmStateType());
    MOCK_METHOD1(setRequestedState, void(ENmStateType));
    MOCK_METHOD0(updateState, ENmStateType());
    MOCK_METHOD1(onNmMessageReceived, void(const CNmMessageData&));
    MOCK_METHOD1(onNmMessageSent, void(const CNmMessageData&));
    MOCK_METHOD0(removeNmMessageReceivedHandler, void());

    virtual void getLocalNodeIdentifier(ara::core::Vector<uint8_t>&) {};

    void addNmMessageReceivedHandler(const std::function<void(const CNmMessageData&)>& f_nmMessageReceivedHandler)
    {
        m_nmMessageReceivedHandler = f_nmMessageReceivedHandler;
        std::cout << "addNmMessageReceivedHandler" << std::endl;
    }
    void triggerNmMessageReceivedHandler(const CNmMessageData& f_message)
    {
        if (m_nmMessageReceivedHandler)
        {
            std::cout << "call m_nmMessageReceivedHandler" << std::endl;
            m_nmMessageReceivedHandler(f_message);
        }
        else
        {
            std::cout << "m_nmMessageReceivedHandler is null" << std::endl;
        }
    }
private:
    std::function<void(const CNmMessageData&)> m_nmMessageReceivedHandler;
};

} // namespace nm

#endif