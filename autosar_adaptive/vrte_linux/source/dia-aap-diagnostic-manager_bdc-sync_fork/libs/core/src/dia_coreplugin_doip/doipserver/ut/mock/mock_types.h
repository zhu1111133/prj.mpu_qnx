/*!
 * \file       mock_types.h
 *
 * \brief      mock for doip-specific types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_TYPES_H
#define MOCK_TYPES_H

#include "gtest/gtest.h"

#define private     public
#define protected   public

namespace dia {
namespace doip {

void DoIP_Trace( int priority, const char* string_buffer );

} // namespace doip
} // namespace dia

#endif
