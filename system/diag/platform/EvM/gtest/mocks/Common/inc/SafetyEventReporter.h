#ifndef SAFETY_EVENT_REPORTER
#define SAFETY_EVENT_REPORTER

namespace Diag
{

class SafetyEventReporter
{
private:
    // constexpr static const uint16_t EVM_MODULE_ID = 0x1002;

    // SafetyEventReporter() = default;
    // ~SafetyEventReporter() = default;
    // SafetyEventReporter(const SafetyEventReporter& copy) = delete;
    // SafetyEventReporter& operator=(const SafetyEventReporter& assign) = delete;
public:
    constexpr static const uint16_t EVM_EINC_FAILED = 0x1006;
    constexpr static const uint16_t EVM_FID_FAILED = 0x1008;

    static SafetyEventReporter& getInstance()
    {
        static SafetyEventReporter instance;
        return instance;
    }
    void reportEvent(uint16_t eventId, uint8_t status){};
};

} // namespace Diag

#endif
