#ifndef LCM_CLIENT_INC_LCM_CLIENT_CB_H_
#define LCM_CLIENT_INC_LCM_CLIENT_CB_H_

#include <string>
#include <functional>

namespace prd
{

namespace lcm
{
class ILcmStateReceiver;
class LcmClientCb
{
public:
    explicit LcmClientCb(ILcmStateReceiver &lcm_state_receiver);
    ~LcmClientCb() = default;
    LcmClientCb(LcmClientCb&) = delete;
    LcmClientCb(const LcmClientCb&) = delete;
    LcmClientCb& operator=(const LcmClientCb&) = delete;

    void onshutdown_prepare();
    void onshutdown();
    void onsuspending();
    void onresuming();

private:
    ILcmStateReceiver &lcm_state_receiver_;
};

}  // namespace lcm
}  // namespace prd

#endif /* LCM_CLIENT_INC_LCM_CLIENT_CB_H_ */
