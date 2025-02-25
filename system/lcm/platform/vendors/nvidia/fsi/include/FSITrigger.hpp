#ifndef INCLUDE_FSI_TRIGGER
#define INCLUDE_FSI_TRIGGER

#include "pm/IProcessIntegrityNotifier.hpp"
#include "pm/IPowerStateObserver.hpp"

#include "FSIMsgHandler.hpp"

namespace stm
{
namespace pm
{

class FSITrigger :  public IPowerStateObserver , public IProcessIntegrityNotifier 
{
public:
    FSITrigger() = default;
    ~FSITrigger() noexcept override
	{
		constexpr uint32_t unused = 0;
		std::ignore = unused;
	}

    FSITrigger(const FSITrigger&) = delete;
    FSITrigger(const FSITrigger&&) = delete;
    FSITrigger& operator=(const FSITrigger&) = delete;
    FSITrigger& operator=(FSITrigger&&) = delete;
protected:
    void NotifyProcessIntegrity(uint8_t state) override;
    void PowerStateNotify(StateNotifyType state_notify_type) override;
private:
    FSIHandler _fsi_handler;
};

}  // namespace pm
}  // namespace stm

#endif
