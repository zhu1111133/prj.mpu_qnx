#ifndef EPL_REPORTER_HPP
#define EPL_REPORTER_HPP

#include "pm/IErrorReporter.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace pm
{

class EPLReporter : public IErrorReporter
{
public:
    EPLReporter();
    ~EPLReporter() noexcept = default;  /*PRQA S 2135*/
    void Report(ReportId report_id, evt::SupervisionType type) override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(EPLReporter);

};

}  // namespace pm
}  // namespace stm

#endif // _HWMON_EPL_REPORTER_H_
