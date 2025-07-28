//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/doxygen.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB__DOXYGEN_H_
#define UCM_AAP_LIBRARY__UCM_LIB__DOXYGEN_H_

namespace bosch {
namespace vrte {
namespace ucm {

/// @addtogroup bosch_vrte_ucm_lib
/// @{
///
/// The UCM Core API library defines a set of components which are used
/// across the entire implementation. They either implement a common for UCM
/// functionality or define API required for UCM modules to implement.
///
/// It is only possible to modify aspects of UCM behavior (variation points) by
/// implementing the components defined by the APIs in the core library.

/// @namespace bosch::vrte::ucm::lib
/// @brief UCM Core API library
namespace lib {

/// @defgroup bosch_vrte_ucm_lib_fun Fundamental components
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_mem Memory allocation
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_utl Utility classes
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_ctx Update context tracing and profiling
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_log Logging service
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_buf Flexible buffers
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_mod Modules and services management
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_cfg Configuration table
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_sys Life-cycle management
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_rte Runtime environment (RTE) interface
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_dbs UCM transaction safe database
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_arc Archives processing
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_zip Compression processing
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_swc Software cluster processing
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_pkg Software Package processing
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_dev Non-volatile memory handling
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_ppl Processing pipeline service
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_upd Update management
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_app Application skeleton
/// @ingroup  bosch_vrte_ucm_lib

/// @defgroup bosch_vrte_ucm_lib_fbs Flatbuffers wrappers
/// @ingroup  bosch_vrte_ucm_lib

}  // namespace lib

/// @}

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB__DOXYGEN_H_
