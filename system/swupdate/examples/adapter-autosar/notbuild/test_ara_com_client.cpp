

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

/// @file         examples/adapter-autosar/test_ara_com_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include <fstream>

#include "test/demotest_common.h"
#include "test/demotest_proxy.h"

#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannelbase.hpp"

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;


using namespace std;
using namespace test;

int main()
{

	ara::core::Result<void> rt{ ara::core::Initialize()};
	if (rt.HasValue() == false)
	{
		cout << "Initialize failed" << endl;
		return  -1;
	}
	LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa",LogLevel::LError);
	FileChannelBase::Ptr filechannel = make_shared<FileChannelBase>("filechannel","./test.log");

	Logger::get()->add(logChannel);
	Logger::get()->add(filechannel);
	// 可以统一设置log等级，也可以单独设置log等级
	Logger::get()->setLevel(LogLevel::LDebug);

	ThreadHelper::setThreadName("test_log");

	ara::exec::ExecutionClient exec_client;
	static_cast<void>(ara::Runtime::GetInstance("test_ara_com_client"));    // This function initialises COM-Runtime

	ara::com::InstanceIdentifier l_instance("1");
	// Do a onetime shot to find service
	auto serviceHandlesResult = test::proxy::DemoTestProxy::FindService(l_instance);
	if (serviceHandlesResult.HasValue())
	{
		// Take the service that was found first
		auto serviceHandles = serviceHandlesResult.Value();

		if (0 != serviceHandles.size())
		{
			cout << "Service found size:" <<serviceHandles.size() <<  endl;
			std::unique_ptr<proxy::DemoTestProxy> araproxy = std::unique_ptr<proxy::DemoTestProxy>(new proxy::DemoTestProxy(serviceHandles[0]));
			if (araproxy != nullptr)
			{
				auto result = araproxy->Add(1,2);
				auto res = result.get();
				cout<< "get sum value:" << res.sum;
				std::fstream is("/cache/update/xqu7sgh/test",std::ifstream::binary|std::ifstream::in);
				if (is)
				{
					is.seekg (0, is.end);
					std::uint64_t length = is.tellg();
					is.seekg (0, is.beg);

					const int blocksize = 200000;
					std::uint64_t  blocknum = length / blocksize + 1;
					InfoL << "=== start transfer package ===" << endl;

                                        char * buffer = new char [blocksize];
					for (int num =0; num < blocknum; num++)
					{
						std::uint64_t  readsize = is.read (buffer,blocksize).gcount();
						ByteVectorType buff;
						buff.insert(buff.begin(),buffer,buffer + readsize);
						araproxy->TransferData(num, buff, buff.size());
					}

					DebugL << "Total Size:" << length << "Bytes "<< endl;
					InfoL << "=== end transfer package ===" << endl;

					is.close();
				}



			}
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
		}

	}
	return 0;
}
