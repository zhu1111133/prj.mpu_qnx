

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

/// @file         examples/test_oncetoken.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "oncetoken.hpp"

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

int main()
{
	LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa");
	Logger::get()->add(logChannel);
	Logger::get()->setLevel(LogLevel::LWarn);

	// 程序运行时需要构造，程序退出时，需要析构
	static OnceToken s {[]() {
		WarnL << "Application Start" << endl;
	},[]() {
		WarnL << "Application Stop" << endl;
	}};


	{
		int *num = new int[100];

		// num 在析构时候需要释放
		OnceToken d{nullptr, [&]()
		{
			ErrorL << "delete num"<<endl;
			delete[] num;
			num = nullptr;
		}};
		// 此时还要用,所以不能析构
		ErrorL << "update num" << endl;
		num[1] = 1;
		num[2] = 2;

	}


}