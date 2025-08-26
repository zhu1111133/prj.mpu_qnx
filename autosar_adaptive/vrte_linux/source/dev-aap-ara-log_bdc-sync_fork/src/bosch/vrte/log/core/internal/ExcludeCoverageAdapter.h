// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_INTERNAL_EXCLUDECOVERAGEADAPTER_H_
#define BOSCH_VRTE_LOG_CORE_INTERNAL_EXCLUDECOVERAGEADAPTER_H_

#ifdef __CTC__
#define EXCLUDE_COVERAGE_START(justification) _Pragma("CTC ANNOTATION justification") _Pragma("CTC SKIP")
#else
#define EXCLUDE_COVERAGE_START(justification)
#endif

#ifdef __CTC__
#define EXCLUDE_COVERAGE_END _Pragma("CTC ENDSKIP")
#else
#define EXCLUDE_COVERAGE_END
#endif

#endif  // BOSCH_VRTE_LOG_CORE_INTERNAL_EXCLUDECOVERAGEADAPTER_H_
