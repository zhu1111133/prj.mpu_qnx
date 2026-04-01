#ifndef PKGFUNCTIONMANAGER_COMMON_TYPES_STUB_HPP
#define PKGFUNCTIONMANAGER_COMMON_TYPES_STUB_HPP

#include "test_types.hpp"
#include "fileUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
inline ArtifactType str2ArtifactType(const String& type)
{
	if (type == "master_soc") {
		return ArtifactType::kMasterSoc;
	}
	if (type == "slave_soc") {
		return ArtifactType::kSlaveSoc;
	}
	if (type == "master_soc_parameter") {
		return ArtifactType::kMasterSocParameter;
	}
	if (type == "slave_soc_parameter") {
		return ArtifactType::kSlaveSocParameter;
	}
	return ArtifactType::kUnknown;
}
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
