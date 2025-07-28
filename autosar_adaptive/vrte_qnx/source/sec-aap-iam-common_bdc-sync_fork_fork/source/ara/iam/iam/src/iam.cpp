// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "iam.hpp"

namespace ara {
namespace iam {
Iam::Iam()
    : m_PIPCStore{std::make_shared<
          ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>>()},
      m_SomeIPStore{std::make_shared<
          ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>()},
      m_ConfigReader(m_PIPCStore, m_SomeIPStore) {}

std::shared_ptr<grantrequest::IGrantRequest<uint64_t>>
Iam::GenerateGrantRequestPIPC(void) {
  return std::make_shared<ara::iam::grantrequest::GrantRequestPIPC>(
      m_PIPCStore, m_isLocalAccessControlEnabled);
}

std::shared_ptr<grantrequest::IGrantRequest<std::string>>
Iam::GenerateGrantRequestSomeIP(void) {
  return std::make_shared<ara::iam::grantrequest::GrantRequestSomeIP>(
      m_SomeIPStore, m_isRemoteAccessControlEnabled);
}

ara::core::Result<bool> ara::iam::Iam::Init(void) {
  /*Clear all grants in the store, in case of grants manifest update.*/
  m_PIPCStore->ClearStore();
  m_SomeIPStore->ClearStore();

  /*Start parsing the grants manifest.*/
  auto result {m_ConfigReader.ReadEcuCfgConfig()};
  if (!result) {
    return ara::core::Result<bool>::FromError(
        ara::iam::IamErrorDomain::Errc::KParsingFailure);
  }
  /*Get access control permissions.*/
  m_isLocalAccessControlEnabled =
      m_ConfigReader.IslocalComAccessControlEnabled();
  m_isRemoteAccessControlEnabled =
      m_ConfigReader.IsRemoteComAccessControlEnabled();

  return true;
}

} // namespace iam
} // namespace ara