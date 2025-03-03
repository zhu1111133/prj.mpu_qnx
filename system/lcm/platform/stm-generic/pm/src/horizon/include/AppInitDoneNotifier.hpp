#ifndef PM_SRC_HORIZON_INCLUDE_APP_INIT_DONE_NOTIFIER_HPP
#define PM_SRC_HORIZON_INCLUDE_APP_INIT_DONE_NOTIFIER_HPP

#include "pm/IAppInitDoneNotifier.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace pm
{

class AppInitDoneNotifier : public IAppInitDoneNotifier
{
public:
    AppInitDoneNotifier() = default;
    ~AppInitDoneNotifier() noexcept override = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(AppInitDoneNotifier);
    void AppInitPhaseFinished(ecu::SysModeType sys_mode) override
    {
        std::ignore = sys_mode;
    }
};

}  // namespace pm
}  // namespace stm

#endif // PM_SRC_HORIZON_INCLUDE_APP_INIT_DONE_NOTIFIER_HPP
