// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef IAM_FLATCFG_READER_HPP
#define IAM_FLATCFG_READER_HPP

// core types
#include "ara/core/string.h"

#include "ara/core/map.h"
#include "ara/core/vector.h"

// Include the flatcfg header. This is needed always.
#include "FlatCfgUtils.hpp"
#include "flatcfg/flatcfg.h"
#include "grantCOMPIPC.hpp"
#include "grantCOMPSomeIP.hpp"
#include "grantParserPIPC.hpp"
#include "grantParserSomeIP.hpp"
#include "grantstore.hpp"
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace ara {
namespace iam {
namespace config {

/// @brief A class for reading and parsing flatcfg files for IAM configuration.
class IamFlatcfgReader {
public:
  IamFlatcfgReader(
      std::shared_ptr<grantstore::GrantStore<grant::GrantPIPC>> PIPC_store,
      std::shared_ptr<grantstore::GrantStore<grant::GrantSomeIP>> SomeIP_store);

  virtual ~IamFlatcfgReader() = default;

  IamFlatcfgReader(const IamFlatcfgReader &) = delete;
  IamFlatcfgReader &operator=(const IamFlatcfgReader &rhs) = delete;
  IamFlatcfgReader(IamFlatcfgReader &&) = delete;
  IamFlatcfgReader &operator=(IamFlatcfgReader &&rhs) = delete;

  /// @brief Parse the flatcfg bin file -and access config info
  /// during startup
  /// @param[in] path to flatcfg bin file-/opt/vrte/iam/etc/ecu-cfg
  /// @returns true if parsing is successful, else return false.

  ara::core::Result<bool> ReadEcuCfgConfig(void);
  bool IslocalComAccessControlEnabled(void) const;
  bool IsRemoteComAccessControlEnabled(void) const;

private:
  ara::core::Result<bool>
  WriteConfigToGrantStore(const std::shared_ptr<void> buffer_sptr);
  void GetAccessControlPermissions(const IAMFlatBuffer::IAMEcuCfg &buffer);
  bool m_isLocalAccessControlEnabled{false};
  bool m_isRemoteAccessControlEnabled{false};

  GrantParserPIPC m_grantPIPCParser;
  GrantParserSomeIP m_grantSomeIPParser;
};
} // namespace config
} // namespace iam
} // namespace ara

#endif
