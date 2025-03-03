/*!
 * \file    dia_dyn_VrteTraceAdapter_UT.cpp
 *
 * \brief  	UT for class dia_dyn_VrteTraceAdapter
 *
 * \ingroup  test
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <memory>
#include <limits.h>
#include <iostream>

#include "dia_dyn_VrteTraceAdapter.h"

namespace dia {

TEST(Dyn_Trace_Adapter, Instatiation)
{
   Dyn_Trace_Adapter dynamicTraceAdapter;

}

}
