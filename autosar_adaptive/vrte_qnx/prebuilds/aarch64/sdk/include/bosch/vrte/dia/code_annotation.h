//! @file
//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef ARA_DIAG_CODE_ANNOTATION_H_INCLUDED
#define ARA_DIAG_CODE_ANNOTATION_H_INCLUDED

/* RULECHECKER_comment(1, 1, check_hash_macro,
      "Rule only advisory: # operator needed here in order to form a string for _Pragma.
      This will not lead to problems with operator precedence in this case.", true); */
#define _STRINGIFY( x )   #x

//! @brief Convert the parameter into a C string literal.
#define STRINGIFY( x )    _STRINGIFY( x )


//! @name Annotations for code coverage tools
//! @{
#ifdef __CTC__

#define NONCOVERED_BRANCH( annotation )   _Pragma( STRINGIFY( CTC ANNOTATION annotation ) )
#define WRITE_COVERAGE_DATA()             _Pragma(STRINGIFY(CTC APPEND))

#else // __CTC__

//! @brief Mark a branch as not being coverable by UT.
//! @param annotation   Reason why the branch is not coverable.
#define NONCOVERED_BRANCH( annotation )

//! @brief Write out coverage data before it is lost (e.g. because of application abortion).
//!
//! This shall be used directly before ara::core::Abort().
#define WRITE_COVERAGE_DATA()

#endif // __CTC__
//! @}


//! @name Annotations for static code analysis tools
//! @{
#ifdef __COVERITY__
#define COVERITY_DEVIATE( rule_, reason_ )          _Pragma(STRINGIFY(coverity compliance deviate rule_ reason_))
#define COVERITY_FALSE_POSITIVE( rule_, reason_ )   _Pragma(STRINGIFY(coverity compliance false_positive rule_ reason_))

// Any exception should be added as an additional line in both the begin and end macro.
// The rule needs to be in identifier syntax (all separator characters replaced by underscores)
// This is currently unused and only serves as a reference for the future.
#define AUTOSAR_API_BEGIN()   _Pragma(coverity compliance block                   \
   (false_positive autosar_cpp14_your_finding_key_violation "Defined by AUTOSAR") \
   )
#define AUTOSAR_API_END()     _Pragma(coverity compliance end_block \
   autosar_cpp14_your_finding_key_violation                         \
   )
#else // __COVERITY__

//! @brief Mark the next code line as deviating from the rule.
//! @param rule_     The rule that is being deviated from in normal syntax (e.g. "AUTOSAR C++14 A8-5-2").
//! @param reason_   The reason for the deviation.
#define COVERITY_DEVIATE( rule_, reason_ )

//! @brief Mark the next code line as a false positive being reported by the tool although there is no rule violation.
//! @param rule_     The rule that is falsely reported in normal syntax (e.g. "AUTOSAR C++14 A8-5-2").
//! @param reason_   The ID of the problem work item that tracks the issue and the reason why we think that the rule is
//!                  not violated.
#define COVERITY_FALSE_POSITIVE( rule_, reason_ )

//! @brief Mark the begin of an AUTOSAR API.
//!
//! This will disable some checks that concern issues that would force us to make incompatible changes to the interface.
//! This is currently unused and only serves as a reference for the future.
#define AUTOSAR_API_BEGIN()

//! @brief Mark the end of an AUTOSAR API.
#define AUTOSAR_API_END()

#endif // __COVERITY__
//! @}

#endif
