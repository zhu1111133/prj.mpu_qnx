/*!
 * \file
 *
 * \brief      Trace Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_trace.h>
#include <dia_ThreadMonitor.h>
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


#if defined( DIA_ENABLE_DBG_TRACE )
void DIA_STD_TRACER()
{
   std::cout << std::endl;
}

#endif
