#ifndef INCLUDE_PM_IERROR_REPORTER_HPP
#define INCLUDE_PM_IERROR_REPORTER_HPP

#include "evt/message_power_manager.hpp"


namespace stm
{
namespace pm
{

enum class ReportId : uint16_t
{
    PHM_SUPERVISION_FAILED = 0x2204,
    VM_OPERATION_FAILED_REPORT = 0x2205
};

class IErrorReporter 
{
public:
    virtual void Report(ReportId report_id, evt::SupervisionType type) = 0;
    virtual ~IErrorReporter() = default;
};

class ErrorReporterFactory
{
public:
    static IErrorReporter* Create();
    ErrorReporterFactory() = delete;
    ~ErrorReporterFactory() = default;
};

}  // namespace pm
}  // namespace stm

#endif // INCLUDE_PM_IERROR_REPORTER_HPP
