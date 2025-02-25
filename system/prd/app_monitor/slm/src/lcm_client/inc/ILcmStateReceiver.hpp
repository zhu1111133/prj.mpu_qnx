#ifndef SRC_LCM_CLIENT_INC_ILCM_STATE_RECEIVER_HPP
#define SRC_LCM_CLIENT_INC_ILCM_STATE_RECEIVER_HPP

namespace prd
{
namespace lcm
{

/// @brief execute actions as a lcm client
class ILcmStateReceiver
{
public:
    virtual void shutdown_prepare() = 0;
    virtual void shutdown() = 0;

    virtual void suspending() = 0;
    virtual void resuming() = 0;

    /// @brief Destructor
    virtual ~ILcmStateReceiver() noexcept = default;
    
};

}  // namespace lcm
}  // namespace prd

#endif // SRC_LCM_CLIENT_INC_ILCM_STATE_RECEIVER_HPP
