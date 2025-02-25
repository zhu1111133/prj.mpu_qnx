#ifndef UTILITIES_INCLUDE_CONDITION_MET_HELPER_HPP
#define UTILITIES_INCLUDE_CONDITION_MET_HELPER_HPP

#include <vector>
#include <algorithm>
#include <type_traits>

namespace stm
{

enum class CheckState : uint8_t
{
    CHECKING,
    CHECK_FAILED,
    CHECK_OK
};
template<typename Owner, typename EConditionT, typename = std::enable_if_t<std::is_enum<EConditionT>::value>>
class ConditionMetHelper
{
public:
    explicit ConditionMetHelper(Owner &owner)
    : _owner{owner}
    {

    }

    ~ConditionMetHelper() noexcept
    {
        constexpr uint32_t unused = 0;
        std::ignore = unused;
    }
    ConditionMetHelper(const ConditionMetHelper&) = delete;
    ConditionMetHelper(ConditionMetHelper&& that) = delete;
    ConditionMetHelper& operator=(const ConditionMetHelper& that) = delete;
    ConditionMetHelper& operator=(ConditionMetHelper&&) = delete;

    /// @brief add condition which is used as restriction
    /// @param condition
    template<EConditionT condition> 
    void AddCondition()
    {
        if (_startup_state != CheckState::CHECKING) {
            return;
        }
        _conditions.push_back(condition);
    }

    void Run()
    {
        checkIfDone();
    }

    CheckState GetState() const
    {
        return _startup_state;
    }

    bool Meet(EConditionT condition)
    {
        if (_startup_state != CheckState::CHECKING) {
            return false;
        }

        const auto iter = std::find(_conditions.begin(), _conditions.end(), condition);

        if (iter == _conditions.end()) {
            return false;
        }

        std::ignore = _conditions.erase(iter);

        checkIfDone();

        return true;
    }

    bool SetFailed()
    {
        if (_startup_state != CheckState::CHECKING) {
            return false;
        }
        _startup_state = CheckState::CHECK_FAILED;

        _conditions.clear();

        return true;
    }

private:
    void checkIfDone()
    {
        if (_conditions.empty() && _startup_state == CheckState::CHECKING) {
            _startup_state = CheckState::CHECK_OK;
            _owner.ConditionSatifiedNotify();
        }
    }
private:
    Owner &_owner;
    std::vector<EConditionT> _conditions;
    CheckState _startup_state{CheckState::CHECKING};
};

}  // namespace stm

#endif /* UTILITIES_INCLUDE_CONDITION_MET_HELPER_HPP */
