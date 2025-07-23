//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef ARA_CORE_INTERNAL_EXCLUDECOVERAGEADAPTER_H_
#define ARA_CORE_INTERNAL_EXCLUDECOVERAGEADAPTER_H_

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

#endif  // ARA_CORE_INTERNAL_EXCLUDECOVERAGEADAPTER_H_
