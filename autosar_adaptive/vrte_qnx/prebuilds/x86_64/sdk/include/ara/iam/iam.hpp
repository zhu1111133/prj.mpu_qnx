// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef IAM_H
#define IAM_H

#include "IamFlatcfgReader.hpp"
#include "ara/core/result.h"
#include "grantCOMPIPC.hpp"
#include "grantCOMPSomeIP.hpp"
#include "grantRequest.hpp"
#include "grantRequestPIPC.hpp"
#include "grantRequestSomeIP.hpp"
#include "grantstore.hpp"
#include "iam_error.h"
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace ara {
namespace iam {

/*Making Iam class final to fix AUTOSAR.12.4.2A-advisory*/
class Iam final {
public:
  Iam();

  ~Iam() = default;

  ara::core::Result<bool> Init(void);

  /// @brief Generates a PIPC grant request.
  ///
  /// @returns A unique pointer to the generated IGrantRequest object.
  std::shared_ptr<grantrequest::IGrantRequest<uint64_t>>
  GenerateGrantRequestPIPC(void);

  /// @brief Generates a SomeIP grant request.
  ///
  /// @returns A unique pointer to the generated IGrantRequest object.
  std::shared_ptr<grantrequest::IGrantRequest<std::string>>
  GenerateGrantRequestSomeIP(void);

  Iam(const Iam &) = delete;
  Iam &operator=(const Iam &rhs) = delete;
  Iam(Iam &&) = delete;
  Iam &operator=(Iam &&rhs) = delete;

private:
  std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> m_PIPCStore;
  std::shared_ptr<grantstore::GrantStore<grant::GrantSomeIP>> m_SomeIPStore;

  ara::iam::config::IamFlatcfgReader m_ConfigReader;
  bool m_isLocalAccessControlEnabled{false};
  bool m_isRemoteAccessControlEnabled{false};
};

} // namespace iam
} // namespace ara

#endif // IAM_H
