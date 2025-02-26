#ifndef NM_TIMER_H_INCLUDED
#define NM_TIMER_H_INCLUDED

#include "ara/core/string.h"

#include "gmock/gmock.h"
#include <chrono>
#include <functional>

#define DEFAULT_INVOKER_COUNT 5     // default invoker count

namespace nm
{
using NmTimerDurationValue = double;
using NmTimerDuration      = std::chrono::duration<NmTimerDurationValue>;

class CNmTimer
{
public:
    static const uint16_t m_nmTimerInvalidId = 0U;

public:
    CNmTimer(){};
    ~CNmTimer(){};

    MOCK_METHOD1(initialize, void(uint16_t));
    MOCK_METHOD0(terminate, void(void));
    MOCK_METHOD1(startTimer, bool(uint16_t));
    MOCK_METHOD1(restartTimer, bool(uint16_t));
    MOCK_METHOD1(stopTimer, void(uint16_t));
    MOCK_METHOD4(registerTimer,
                 uint16_t(const ara::core::String, const NmTimerDuration&, std::function<void(void)>, const bool));
    MOCK_METHOD1(isValidId, bool(uint16_t));
    MOCK_METHOD1(isRunning, bool(uint16_t));

    void initialize()
    {
        initialize(DEFAULT_INVOKER_COUNT);
    }
};

extern CNmTimer s_nmTimer;
} // namespace nm


#endif
