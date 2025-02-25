#ifndef ESM_INCLUDE_ESM_ERROR_REPORTER_HPP
#define ESM_INCLUDE_ESM_ERROR_REPORTER_HPP

namespace stm
{
namespace ecu
{

class ErrorReporter
{
public:
    virtual void Init() = 0;
    virtual ~ErrorReporter() noexcept = default;
    /// @brief means that peer ecu mode is received
    virtual void reportEcuModeSyncSuccess() = 0;

    /// @brief implied that sync is successful, and peer ecu mode
    ///        is same as the current ecu
    virtual void reportEcuModeMatched() = 0;

    /// @brief implied that sync is successful, but peer ecu mode
    ///        is not same like the current ecu    
    virtual void reportEcuModeNotMatched() = 0;

    /// @brief means that peer ecu mode is unable to retrieve
    virtual void reportEcuModeSyncFailed() = 0;

};

}  // namespace eh
}  // namespace stm


#endif // ESM_INCLUDE_ESM_ERROR_REPORTER_HPP
