#ifndef COMMON_LAUNCH_IAPP_LAUNCH_RESULT_OBSERVER_HPP
#define COMMON_LAUNCH_IAPP_LAUNCH_RESULT_OBSERVER_HPP

namespace stm
{
namespace launch
{

class IAswLaunchResultObserver
{
public:

    /// @brief if all conditions met, then asw will be launched in that mode
    ///        like fg integrity checker, it need to know whether asw fg should check
    ///        like app report collector, it need to know when starting the timer
    /// @param is_ready_launch 
    virtual void AswLaunchResult(bool is_ready_launch) = 0;
    virtual ~IAswLaunchResultObserver() noexcept = default;
};

}  // namespace launch
}  // namespace stm
#endif /* COMMON_LAUNCH_IAPP_LAUNCH_RESULT_OBSERVER_HPP */
