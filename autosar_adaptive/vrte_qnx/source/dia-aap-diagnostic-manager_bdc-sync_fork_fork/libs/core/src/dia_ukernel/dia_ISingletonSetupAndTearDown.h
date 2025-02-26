/*!
 * \file
 *
 * \brief      Interface for Setup and TearDown of Singleton Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ISINGLETON_SETUP_AND_TEARDOWN_H_INCLUDED
#define DIA_UCORE_ISINGLETON_SETUP_AND_TEARDOWN_H_INCLUDED
// project headers
#include <dia_types.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class ISingletonSetupAndTearDown
{
   virtual tDiaResult setupSingleton()    = 0;
   virtual tDiaResult tearDownSingleton() = 0;
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_ISINGLETON_SETUP_AND_TEARDOWN_H_INCLUDED
