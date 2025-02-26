/**
 * \file       dia_VrteTraceAdapter_UT.cpp
 *
 * \brief      Contains unit tests for class dia::dia_VrteTraceAdapter
 *
 * \details
 *
 * \component  dia_VrteTraceAdapter
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <iostream>
#include <ctime>
#include <string>


#include "dia_vrte_logger/dia_VrteTraceAdapter.h"

using ::testing::Return;
using ::testing::_;

namespace dia{

//-----------------------------------------------------------------------------

class dia_VrteTraceAdapter_UT : public ::testing::Test{
/*!
 * \class   dia_VrteTraceAdapter_UT
 *
 * \brief   base class for unittest related to dia_VrteTraceAdapter,
 * dia_vrte_logger and logging,
 *
 * \see     ::testing::Test
 *
 * \ingroup dia_VrteTraceAdapter
 *
 */
public:
protected:
   virtual void SetUp ( void );
   virtual void TearDown ( void );

};

//-----------------------------------------------------------------------------

/*!
 *
 * set up unit test
 *
 * \ingroup    dia_VrteTraceAdapter
 *
 */
void
dia_VrteTraceAdapter_UT::SetUp ( void )
{
}

//-----------------------------------------------------------------------------

/*!
 *
 * tear down unit test
 *
 * \ingroup    dia_VrteTraceAdapter
 *
 */
void
dia_VrteTraceAdapter_UT::TearDown ( void )
{
}

/*
 * *************************************************************************************************************************
 * 													dia_VrteTraceAdapter test cases
 * *************************************************************************************************************************
*/

/*!
 *
 * test dia_VrteTraceAdapter with setup
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_VrteTraceAdapter_UT, setup)
{
	std::shared_ptr<dia_VrteTraceAdapter> test = std::make_shared<dia_VrteTraceAdapter>();
	ASSERT_EQ(test->setup(), DIA_SUCCESS);
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_VrteTraceAdapter with shutdown
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_VrteTraceAdapter_UT, shutdown)
{
	std::shared_ptr<dia_VrteTraceAdapter> test = std::make_shared<dia_VrteTraceAdapter>();
	ASSERT_EQ(test->shutdown(), DIA_SUCCESS);
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_VrteTraceAdapter with install
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_VrteTraceAdapter_UT, install)
{
	std::shared_ptr<dia_VrteTraceAdapter> test = std::make_shared<dia_VrteTraceAdapter>();
	ASSERT_EQ(test->install(), DIA_SUCCESS);
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_VrteTraceAdapter with deinstall
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_VrteTraceAdapter_UT, deinstall)
{
	std::shared_ptr<dia_VrteTraceAdapter> test = std::make_shared<dia_VrteTraceAdapter>();
	ASSERT_EQ(test->deinstall(), DIA_SUCCESS);
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_VrteTraceAdapter with activate
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_VrteTraceAdapter_UT, activate)
{
	std::shared_ptr<dia_VrteTraceAdapter> test = std::make_shared<dia_VrteTraceAdapter>();
	ASSERT_EQ(test->activate(), DIA_SUCCESS);
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_VrteTraceAdapter with deactivate
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_VrteTraceAdapter_UT, deactivate)
{
	std::shared_ptr<dia_VrteTraceAdapter> test = std::make_shared<dia_VrteTraceAdapter>();
	ASSERT_EQ(test->deactivate(), DIA_SUCCESS);
}

} // namespace dia
