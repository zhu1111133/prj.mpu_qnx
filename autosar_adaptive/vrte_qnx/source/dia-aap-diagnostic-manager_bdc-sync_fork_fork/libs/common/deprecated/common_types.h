//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIB_LIBDMCOMMON_INCLUDE_COMMON_COMMON_TYPES_H_
#define LIB_LIBDMCOMMON_INCLUDE_COMMON_COMMON_TYPES_H_

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ara {
namespace diag {

/**
 * \brief Type for Connection IDs used by the
 * ara::diag::dcm::connection::Connection
 */
typedef int ConnectionID;

/**
 * \brief Type for Byte Vectors used by e.g. message payload fields
 */
typedef std::vector<uint8_t> ByteVector;

/**
 * \brief Type for the Protocol ID number used by
 * ara::diag::dcm::connection::Connection
 */
enum ProtocolID {
  kUnknownProtocol = 0,
  kDoIp,
  kCanTp,
  kFrTp,
};

} /* namespace diag */
} /* namespace ara */

#endif /* LIB_LIBDMCOMMON_INCLUDE_COMMON_COMMON_TYPES_H_ */
