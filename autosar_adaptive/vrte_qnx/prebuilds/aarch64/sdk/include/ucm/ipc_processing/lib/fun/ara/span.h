//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ara/span.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN_ARA__SPAN_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN_ARA__SPAN_H_

#include <ara/core/span.h>

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {
namespace lib {
namespace fun {

template <typename T, std::size_t Extent = ::ara::core::dynamic_extent>
using span     = ::ara::core::Span<T, Extent>;

using ByteSpan = span<const uint8_t>;

}  // namespace fun
}  // namespace lib
}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN_ARA__SPAN_H_
