// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef GRANTPARSER_HPP
#define GRANTPARSER_HPP

#include "grantCOMObject.hpp"
#include "iam_flatcfg_generated.h"
#include <unordered_map>

namespace ara {
namespace iam {
namespace config {

class IGrantParser {
public:
  IGrantParser() = default;
  virtual ~IGrantParser() = default;
  virtual bool parse(const IAMFlatBuffer::IAMEcuCfg *buffer) = 0;

protected:
  /*Fix for Rule of Five*/
  IGrantParser(const IGrantParser &) = default;

  /*RULECHECKER_comment(1, 6, check_clang_warning, " A.x.y warning are ignored
   * for the Q-release of the package,need to solve later", false) */
  /*https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_wiki/wikis/VRTE-Infrastructure.wiki/25499/2023-12-11-Meeting-Minutes#*/

  /* RULECHECKER_comment(1, 2, check_member_function_missing_const, "Copy*
   * assigment operator should not be const.", false) */
  IGrantParser &operator=(const IGrantParser &) = default;
  IGrantParser(IGrantParser &&) = default;

  /*RULECHECKER_comment(1, 3, check_clang_warning, " A.x.y warning are ignored
   * for the Q-release of the package,need to solve later", false) */
  /*https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_wiki/wikis/VRTE-Infrastructure.wiki/25499/2023-12-11-Meeting-Minutes#*/
  IGrantParser &operator=(IGrantParser &&) = default;

  const std::unordered_map<std::string, ara::iam::grant::Operations>
      operationTypeMap = {
          {"Offer", ara::iam::grant::Operations::offerService},
          {"Find", ara::iam::grant::Operations::findService},
          {"Method", ara::iam::grant::Operations::MethodEventField},
          {"Event", ara::iam::grant::Operations::MethodEventField},
          {"FieldNotifier", ara::iam::grant::Operations::MethodEventField},
          {"FieldGetter", ara::iam::grant::Operations::MethodEventField},
          {"FieldSetter", ara::iam::grant::Operations::MethodEventField},
          {"FieldGetterSetter", ara::iam::grant::Operations::MethodEventField}};

private:
};
} // namespace config
} // namespace iam
} // namespace ara
#endif // GRANTPARSER_HPP
