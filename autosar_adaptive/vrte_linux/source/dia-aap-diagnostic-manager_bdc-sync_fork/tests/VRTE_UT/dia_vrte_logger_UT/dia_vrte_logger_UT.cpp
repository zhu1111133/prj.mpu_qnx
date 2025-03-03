/**
 * \file       dia_vrte_logger_UT.cpp
 *
 * \brief      Contains unit tests for class dia::dia_vrte_logger
 *
 * \details
 *
 * \component  dia_vrte_logger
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
#include "LoggingMock.h"
#include "dia_vrte_logger.h"

using ::testing::Return;
using ::testing::_;

namespace dia{

//-----------------------------------------------------------------------------

class dia_vrte_logger_UT : public ::testing::Test{
/*!
 * \class   dia_vrte_logger_UT
 *
 * \brief   base class for unittest related to dia_vrte_logger,
 * and logging
 *
 * \see     ::testing::Test
 *
 * \ingroup dia_vrte_logger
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
 * \ingroup    dia_vrte_logger
 *
 */
void
dia_vrte_logger_UT::SetUp ( void )
{
}

//-----------------------------------------------------------------------------

/*!
 *
 * tear down unit test
 *
 * \ingroup    dia_vrte_logger
 *
 */
void
dia_vrte_logger_UT::TearDown ( void )
{
}

/*
 * *************************************************************************************************************************
 * 													dia_vrte_logger test cases
 * *************************************************************************************************************************
*/

/*!
 *
 * test dia_vrte_logger with getFormatSpecifiers
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_vrte_logger_UT, getFormatSpecifiers)
{
	std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>("TestSample");
	std::list<ukernel::LogFormatSpecifier> formatSpec;
	std::string separator;
	test->getFormatSpecifiers(formatSpec, separator);
	ASSERT_TRUE(separator.compare(":") == 0);
	int count = 0;
	for (ukernel::LogFormatSpecifier n :formatSpec) {
		if (n == ukernel::LogFormatSpecifier::APPNAME)
			count++;
		if (n == ukernel::LogFormatSpecifier::CONTEXTNAME)
			count++;
		if (n == ukernel::LogFormatSpecifier::THREADID)
			count++;
		if (n == ukernel::LogFormatSpecifier::PAYLOAD)
			count++;
	}
	ASSERT_EQ(count, 4);
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_vrte_logger with logError
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_vrte_logger_UT, logError)
{
	std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>("TestSample");
	std::string str = "logErrorr";
	ASSERT_NO_FATAL_FAILURE(test->logError(str));
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_vrte_logger with logWarning
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_vrte_logger_UT, logWarning)
{
	std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>("TestSample");
	std::string str = "logWarning";
	ASSERT_NO_FATAL_FAILURE(test->logWarning(str));
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_vrte_logger with logMinimal
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_vrte_logger_UT, logMinimal)
{
	std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>("TestSample");
	std::string str = "logMinimal";
	ASSERT_NO_FATAL_FAILURE(test->logMinimal(str));
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_vrte_logger with logInfo
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_vrte_logger_UT, logInfo)
{
	std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>("TestSample");
	std::string str = "logInfo";
	ASSERT_NO_FATAL_FAILURE(test->logInfo(str));
}

//-----------------------------------------------------------------------------

/*!
 *
 * test dia_vrte_logger with logDebug
 *
 * \ingroup    dia_vrte_logger
 *
 */
TEST_F(dia_vrte_logger_UT, logDebug)
{
	std::shared_ptr<dia_vrte_logger> test = std::make_shared<dia_vrte_logger>("TestSample");
	std::string str = "logDebug";
	ASSERT_NO_FATAL_FAILURE(test->logDebug(str));
}

}  // namespace dia
