// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTPARSERPIPC_HPP
#define GRANTPARSERPIPC_HPP

#include "grantParser.hpp"
// core types
#include "ara/core/string.h"

#include "ara/core/map.h"
#include "ara/core/vector.h"

// Include the flatcfg header. This is needed always.
#include "FlatCfgUtils.hpp"
#include "flatcfg/flatcfg.h"
#include "grantCOMPIPC.hpp"
#include "grantCOMPSomeIP.hpp"
#include "grantstore.hpp"

#include <cstdint>
#include <unordered_map>
namespace ara {
namespace iam {
namespace config {
class GrantParserPIPC final : public IGrantParser {
public:
  GrantParserPIPC(
      std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> PIPC_store);

  ~GrantParserPIPC() = default;
  GrantParserPIPC();

  /*Fix for Rule of Five*/
  GrantParserPIPC(const GrantParserPIPC &);
  /* RULECHECKER_comment(1, 3, check_inherited_member_function_hidden,"AZB-
    58869 -The function signature is different from the base class, so
    it's not hiding.", false); */
  GrantParserPIPC &operator=(const GrantParserPIPC &);

  GrantParserPIPC(GrantParserPIPC &&);
  /* RULECHECKER_comment(1, 3, check_inherited_member_function_hidden,"AZB-
     58869 -The function signature is different from the base class, so
     it's not hiding.", false); */
  GrantParserPIPC &operator=(GrantParserPIPC &&);

  bool parse(const IAMFlatBuffer::IAMEcuCfg *buffer) override;

private:
  std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> m_PIPCStore;
};

} // namespace config
} // namespace iam
} // namespace ara

#endif // GRANTPARSERPIPC_HPP
