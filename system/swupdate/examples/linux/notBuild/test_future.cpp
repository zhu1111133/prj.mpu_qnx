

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

/// @file         examples/linux/test_future.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include <thread>
#include <future>
#include <iostream>

using namespace std;

future<int> test()
{
	promise<int> p;
	future<int> f = p.get_future();

	static thread t{
		[&](){
			this_thread::sleep_for(chrono::seconds(10));
			p.set_value(2);
		}
	};
	f.wait();
	return f;
}

int main()
{
	auto f = test();
	std::cout << f.get() <<std::endl;

	this_thread::sleep_for(chrono::seconds(1000));
	return 0;
}