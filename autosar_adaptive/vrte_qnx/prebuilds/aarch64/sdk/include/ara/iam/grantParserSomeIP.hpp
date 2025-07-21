// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTPARSERSOMEIP_HPP
#define GRANTPARSERSOMEIP_HPP

#include "grantCOMPSomeIP.hpp"
#include "grantParser.hpp"
#include "grantstore.hpp"
#include <memory>
namespace ara {
namespace iam {
namespace config {

class GrantParserSomeIP : private IGrantParser {
public:
  GrantParserSomeIP(
      std::shared_ptr<
          ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
          SomeIP_store);
  ~GrantParserSomeIP() = default;
  GrantParserSomeIP();

  /*Fix for Rule of Five*/
  GrantParserSomeIP(const GrantParserSomeIP &);
  GrantParserSomeIP &operator=(const GrantParserSomeIP &);
  GrantParserSomeIP(GrantParserSomeIP &&);
  GrantParserSomeIP &operator=(GrantParserSomeIP &&rhs);

  bool parse(const IAMFlatBuffer::IAMEcuCfg *buffer) override;

private:
  std::shared_ptr<
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>
      m_SomeIPStore;
};
} // namespace config
} // namespace iam
} // namespace ara

#endif // GRANTPARSERSOMEIP_HPP
