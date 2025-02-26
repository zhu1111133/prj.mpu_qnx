// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include "grantParserPIPC.hpp"
#include "FlatCfgUtils.hpp"
#include <iostream>

namespace ara {
namespace iam {
namespace config {

GrantParserPIPC::GrantParserPIPC(
    std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> PIPC_store)
    : IGrantParser(), m_PIPCStore(PIPC_store) {}

// Copy constructor
GrantParserPIPC::GrantParserPIPC(const GrantParserPIPC &rhs)
    : IGrantParser(rhs), m_PIPCStore(rhs.m_PIPCStore) {}

GrantParserPIPC::GrantParserPIPC() : IGrantParser(), m_PIPCStore(nullptr) {}

GrantParserPIPC::GrantParserPIPC(GrantParserPIPC &&rhs)
    : IGrantParser(std::move(rhs)), m_PIPCStore(std::move(rhs.m_PIPCStore)) {}
GrantParserPIPC &GrantParserPIPC::operator=(GrantParserPIPC const &rhs) {
  if (this != &rhs) {
    // IGrantRequest::operator=(rhs);
    m_PIPCStore = rhs.m_PIPCStore;
  }
  return *this;
}
// Move assignment operator
GrantParserPIPC &GrantParserPIPC::operator=(GrantParserPIPC &&rhs) {
  if (this != &rhs) {
    m_PIPCStore = std::move(rhs.m_PIPCStore);
  }
  return *this;
}
bool GrantParserPIPC::parse(const IAMFlatBuffer::IAMEcuCfg *buffer) {
  if (buffer == nullptr) {
    std::cout << "Flatcfg Buffer is NULL" << std::endl;
    return false;
  }
  
  auto* processes_ptr {buffer->process()};
  if(processes_ptr == nullptr) {
    std::cout << "Empty configurations, No processes to parse" << std::endl;
    return true;

  }
  const auto& processes {*buffer->process()};

  //coverity[cert_exp34_c_violation] Processes is not a pointer to do null check
  //coverity[dereference] Processes is not a pointer to do null check 
  if (processes.size() == 0U) {
    std::cout << "Empty configurations, No processes to parse" << std::endl;
    return true;
  }

  for (auto single_process : processes) {
    // Skip if there are no configured grants
    if (single_process->comUserDefinedGrantCont() == nullptr) {
      std::cout << "There are no configured grants for the process with UID = "
                << single_process->uid() << std::endl;
      continue;
    }

    for (auto grant_element : *(single_process->comUserDefinedGrantCont())) {
      std::cout << "Process ID = " << single_process->uid() << std::endl;
      std::cout << "ServiceID = " << grant_element->serviceID() << std::endl;
      std::cout << "Instance ID = " << grant_element->instanceID() << std::endl;
      std::cout << "Operation ID = " << grant_element->comOperationID() << std::endl;
      std::string operationTypeStr{outputString(grant_element->comOperationType())};
      std::cout << "Operation Type = " << operationTypeStr << std::endl;

      auto it {this->operationTypeMap.find(operationTypeStr)};
      if (it == this->operationTypeMap.end()) {
        std::cout << "Unsupported type in DSL" << std::endl;
        return false;
      }

      ara::iam::grant::Operations operationTypeEnum {it->second};
      ara::iam::grant::GrantPIPC grant_1{
          single_process->uid(), grant_element->serviceID(),
          grant_element->instanceID(), grant_element->comOperationID(),
          operationTypeEnum};

      m_PIPCStore->InjectGrant(grant_1);
    }
  }

  return true;
}
} // namespace config
} // namespace iam
} // namespace ara
