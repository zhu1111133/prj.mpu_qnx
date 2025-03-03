// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <iostream>

// Include the flatbuffer-header for the used configurations
// This can also be multiple includes
#include "IamFlatcfgReader.hpp"
#include "IamFlatcfgReader_mock.hpp"

IamFlatcfgReaderMock *IamFlatcfgReaderMock::IamFlatcfgReaderMockPtr = nullptr;
namespace ara {
namespace iam {
namespace config {
IamFlatcfgReader::IamFlatcfgReader(
    std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> PIPC_store,
    std::shared_ptr<grantstore::GrantStore<grant::GrantSomeIP>> SomeIP_store)
    : m_grantPIPCParser(PIPC_store), m_grantSomeIPParser(SomeIP_store) {}

bool IamFlatcfgReader::ReadEcuCfgConfig(void) {
  return IamFlatcfgReaderMock::IamFlatcfgReaderMockPtr->ReadEcuCfgConfig();
}
bool IamFlatcfgReader::IslocalComAccessControlEnabled(void) const {
  return IamFlatcfgReaderMock::IamFlatcfgReaderMockPtr
      ->IslocalComAccessControlEnabled();
}

bool IamFlatcfgReader::IsRemoteComAccessControlEnabled(void) const {
  return IamFlatcfgReaderMock::IamFlatcfgReaderMockPtr
      ->IsRemoteComAccessControlEnabled();
}

} // namespace config
} // namespace iam
} // namespace ara
