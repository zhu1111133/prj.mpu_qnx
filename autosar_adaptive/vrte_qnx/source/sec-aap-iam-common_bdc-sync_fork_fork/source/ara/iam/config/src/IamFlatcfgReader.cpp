// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include <iostream>

// Include the flatbuffer-header for the used configurations
// This can also be multiple includes
#include "IamFlatcfgReader.hpp"
#include "iam_flatcfg_generated.h"

namespace ara {
namespace iam {
namespace config {

IamFlatcfgReader::IamFlatcfgReader(
    std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> PIPC_store,
    std::shared_ptr<grantstore::GrantStore<grant::GrantSomeIP>> SomeIP_store)
    : m_grantPIPCParser(PIPC_store), m_grantSomeIPParser(SomeIP_store) {}

bool IamFlatcfgReader::ReadEcuCfgConfig(void) {
  bool status {false};
  std::cout << "ParseAll.....\n";
  std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
            << std::endl;
  std::cout << " IAM flatcfg : Loading and using a flatbuffer configuration "
            << std::endl;
  std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
            << std::endl;
  std::cout << std::endl;

  /* RULECHECKER_comment(1, 2, check_stdlib_use_getenv, "getenv is used to load
   * configuration file, see #31732.", true) */
  const char *configPathEnv {getenv("ECUCFG_ENV_VAR_ROOTFOLDER")};
 
  if (configPathEnv == nullptr)
  {
    std::cout << "config path is null" << std ::endl;
    return false;
  }
  flatcfg::FlatCfg m_flatcfg{flatbuffers::vrte::IAM{}};

  // Get the list of SWClusters that are available for the function cluster
  std::cout << "Getting getSwCluster" << std::endl;
  ara::core::Result<ara::core::Vector<ara::core::String>> listSwClusters{m_flatcfg.getSwClusterList()};

  if (!listSwClusters) {
    std::cout << "Getting SW Cluster failed with error: "
              << listSwClusters.Error().Message() << std::endl;
    return false;
  }
  // Check that the operation was successful
  else {
    std::cout << "GetSwCluster done " << std::endl;
  }
  // Check that there is at least one SWCluster available
  if (listSwClusters.Value().empty()) {
    std::cout << "No SW Cluster found - aborting" << std::endl;
    return false;
  } else {
    for (auto swClusterToLoad : listSwClusters.Value()) {
      std::cout << "SwClusterList found" << std::endl;
      ara::core::Result<std::shared_ptr<void>> configResult {m_flatcfg.load(swClusterToLoad)};

      if (!configResult || !configResult.Value()) {
        std::cout << "LoadConfig failed" << std::endl;
        return false;
      } else {
        std::cout << "LoadConfig success " << std::endl;
        status = WriteConfigToGrantStore(configResult.Value());
      }
    }
  }
  return status;
}

bool IamFlatcfgReader::WriteConfigToGrantStore(
    const std::shared_ptr<void> buffer_sptr) {

  const IAMFlatBuffer::IAMEcuCfg *buffer{IAMFlatBuffer::GetIAMEcuCfg(buffer_sptr.get())};
  if (buffer == nullptr)
  {
    std::cout << "GetIAMEcuCfg buffer is null" << std::endl;
    return false;
  }
  if (buffer->IAMModuleInstantiation() == nullptr) {
    std::cout
        << "No IamModuleInstantiation is defined on the Machine, Access "
           "Control is disabled, All requests to the to IAM will return true"
        << std::endl;
    return true;
  }
  else{
  GetAccessControlPermissions(*buffer);
  }

  if (m_isLocalAccessControlEnabled) {
    if (!m_grantPIPCParser.parse(buffer)) {
      std::cout << "Parsing ECUCFG PIPC configurations fail" << std::endl;
      return false;
    }
    std::cout << "Parsing ECUCFG PIPC configurations success" << std::endl;
  } else {
    std::cout << "Local Access Control is disabled, IAM will always return "
                 "true on any local request"
              << std::endl;
  }
  if (m_isRemoteAccessControlEnabled) {
    if (!m_grantSomeIPParser.parse(buffer)) {
      std::cout << "Parsing ECUCFG SomeIP configurations fail" << std::endl;
      return false;
    }
    std::cout << "Parsing ECUCFG SomeIP configurations success" << std::endl;
  } else {
    std::cout << "Remote Access Control is disabled, IAM will always "
                 "return true on any remote request"
              << std::endl;
  }
  return true;
}
void IamFlatcfgReader::GetAccessControlPermissions(
    const IAMFlatBuffer::IAMEcuCfg &buffer) {

  for (auto ModuleInstantiationElement : *buffer.IAMModuleInstantiation()) {
    if (nullptr != ModuleInstantiationElement) {
      m_isLocalAccessControlEnabled =
          ModuleInstantiationElement->localComAccessControlEnabled();
      m_isRemoteAccessControlEnabled =
          ModuleInstantiationElement->remoteAccessControlEnabled();
    }
  }
}

bool IamFlatcfgReader::IslocalComAccessControlEnabled(void) const {
  return m_isLocalAccessControlEnabled;
}

bool IamFlatcfgReader::IsRemoteComAccessControlEnabled(void) const {
  return m_isRemoteAccessControlEnabled;
}

} // namespace config
} // namespace iam
} // namespace ara
