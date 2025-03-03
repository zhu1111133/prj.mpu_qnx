

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/adapter-autosar/test_ara_log.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ara/log/logger.h"
#include "ara/log/log_stream.h"
#include "ara/core/initialization.h"
#include "ara/runtime.h"

struct MyType
{
	uint8_t a;
	ara::core::String b;
};

ara::log::LogStream& operator << (ara::log::LogStream& out,const MyType& type)
{
	return (out << type.a << type.b);
}

int main()
{
	ara::core::Result<void> resut{ara::core::Initialize()};

	ara::log::Logger logger = ara::log::CreateLogger("test","this is log test");
	static_cast<void>(ara::Runtime::GetInstance("test_ara_log")); // This function initialises COM-Runtime

	logger.LogDebug() << "hello world";

	MyType myType{1,"hello"};

	logger.LogInfo() << myType;

	return 0;
}
