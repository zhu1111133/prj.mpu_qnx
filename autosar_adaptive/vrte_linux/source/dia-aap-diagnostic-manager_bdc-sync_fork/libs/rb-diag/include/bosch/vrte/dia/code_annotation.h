/*!
 * \file       code_annotation.h
 *
 * \brief      Macros to encapsulate #pragmas
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
 */

#ifndef ARA_DIAG_CODE_ANNOTATION_H_INCLUDED
#define ARA_DIAG_CODE_ANNOTATION_H_INCLUDED

#ifdef DIA_C_CTC_OPTION
#define _STRINGIFY( x )                   #x
#define STRINGIFY( x )                    _STRINGIFY( x )
#define NONCOVERED_BRANCH( annotation )   _Pragma( STRINGIFY( CTC ANNOTATION annotation ) )
#define WRITE_COVERAGE_DATA()             _Pragma(STRINGIFY(CTC APPEND))
#else
#define NONCOVERED_BRANCH( annotation )
#define WRITE_COVERAGE_DATA()
#endif // DIA_C_CTC_OPTION

#endif
