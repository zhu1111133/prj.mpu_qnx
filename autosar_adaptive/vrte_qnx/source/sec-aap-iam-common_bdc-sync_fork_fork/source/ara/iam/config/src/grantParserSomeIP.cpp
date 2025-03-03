// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include "grantParserSomeIP.hpp"
#include "FlatCfgUtils.hpp"

namespace ara {
namespace iam {
namespace config {

GrantParserSomeIP::GrantParserSomeIP(
    std::shared_ptr<
        ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
        SomeIP_store)
    : IGrantParser(), m_SomeIPStore(SomeIP_store) {}
// Copy constructor
GrantParserSomeIP::GrantParserSomeIP(const GrantParserSomeIP &rhs)
    : IGrantParser(rhs), m_SomeIPStore(rhs.m_SomeIPStore) {}

GrantParserSomeIP::GrantParserSomeIP(GrantParserSomeIP &&rhs)
    : IGrantParser(std::move(rhs)),
      m_SomeIPStore(std::move(rhs.m_SomeIPStore)) {}
GrantParserSomeIP::GrantParserSomeIP()
    : IGrantParser(), m_SomeIPStore(nullptr) {}
GrantParserSomeIP &GrantParserSomeIP::operator=(GrantParserSomeIP const &rhs) {
  // IGrantRequest::operator=(rhs);
  m_SomeIPStore = rhs.m_SomeIPStore;
  return *this;
}
// Move assignment operator
GrantParserSomeIP &GrantParserSomeIP::operator=(GrantParserSomeIP &&rhs) {

  m_SomeIPStore = std::move(rhs.m_SomeIPStore);
  return *this;
}

bool GrantParserSomeIP::parse(const IAMFlatBuffer::IAMEcuCfg *buffer) {
  /*below comment added to fix the SCA unused variable error*/
  if (!buffer) {
    std::cout << "Buffer is null" << std::endl;
  }
  return true;
}
} // namespace config
} // namespace iam
} // namespace ara