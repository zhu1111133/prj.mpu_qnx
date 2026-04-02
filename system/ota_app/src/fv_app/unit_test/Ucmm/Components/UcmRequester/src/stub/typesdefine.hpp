#ifndef UCMM_UCMREQUESTER_TYPESDEFINE_STUB_HPP
#define UCMM_UCMREQUESTER_TYPESDEFINE_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using UcmId = String;
using InstanceId = UInt32;
using TransferIdType = Vector<UInt8>;
using ByteVectorType = Vector<UInt8>;
using UCMIdentifierType = String;

enum class ApplicationErrorsType : Int32
{
	Ok = 0,
	Failed = 1,
};

enum class ApplicationErrorType : Int32
{
	Ok = 0,
	Failed = 1,
};

enum class PackageManagerStatusType : UInt32
{
	kIdle = 0U,
	kBusy = 1U,
};

enum class CM_UpgradeResultType : UInt32
{
	kInvalid = 0U,
	kIdle = 1U,
};

using SwClusterInfoVectorType = Vector<Int32>;
using SwPackageInfoVectorType = Vector<Int32>;
using UpgradeResultVectorType = Vector<CM_UpgradeResultType>;
using GetHistoryVectorType = Vector<Int32>;

struct CampaignHistoryType
{
	struct HistoryContainer
	{
		Vector<Int32> HistoryVector{};
	};

	HistoryContainer HistoryVector{};
};

namespace ARATypes
{
using SwClusterInfoVectorType = Vector<Int32>;
using SwPackageInfoVectorType = Vector<Int32>;
using UpgradeResultVectorType = Vector<CM_UpgradeResultType>;
using PackageManagerStatusType = ::bosch::bsw::ucmm::PackageManagerStatusType;
}  // namespace ARATypes

class DataMgr
{
public:
	using Ptr = std::shared_ptr<DataMgr>;
};

template <typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
