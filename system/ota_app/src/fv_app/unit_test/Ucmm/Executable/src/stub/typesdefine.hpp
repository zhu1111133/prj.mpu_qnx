#ifndef UCMM_EXECUTABLE_TYPESDEFINE_STUB_HPP
#define UCMM_EXECUTABLE_TYPESDEFINE_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ara
{
namespace exec
{
enum class ExecutionState : UInt8
{
	kRunning = 0U,
};

class ReportResult
{
public:
	explicit ReportResult(bool hasValue)
		: m_hasValue(hasValue)
	{
	}

	bool HasValue() const
	{
		return m_hasValue;
	}

private:
	bool m_hasValue{true};
};

class ExecutionClient
{
public:
	explicit ExecutionClient(bool reportSuccess = true)
		: m_reportSuccess(reportSuccess)
	{
	}

	virtual ~ExecutionClient() = default;

	virtual ReportResult ReportExecutionState(ExecutionState)
	{
		++callCount;
		return ReportResult(m_reportSuccess);
	}

	mutable UInt32 callCount{0U};

private:
	bool m_reportSuccess{true};
};
}  // namespace exec
}  // namespace ara
}  // namespace bsw
}  // namespace bosch

namespace ara
{
namespace exec
{
using ExecutionState = ::bosch::bsw::ara::exec::ExecutionState;
using ExecutionClient = ::bosch::bsw::ara::exec::ExecutionClient;
}  // namespace exec
}  // namespace ara

#endif
