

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

/// @file         examples/linux/test_NotificationQueue.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "Poco/Notification.h"
#include "Poco/NotificationQueue.h"
#include "Poco/ThreadPool.h"
#include "Poco/Thread.h"
#include "Poco/Runnable.h"
#include "Poco/Mutex.h"
#include "Poco/Random.h"
#include "Poco/AutoPtr.h"
#include "logwrapper.hpp"
#include "consolechannel.hpp"
#include <iostream>


using Poco::Notification;
using Poco::NotificationQueue;
using Poco::ThreadPool;
using Poco::Thread;
using Poco::Runnable;
using Poco::FastMutex;
using Poco::AutoPtr;

using namespace bosch::bsw::swupdate::log;

class WorkNotification: public Notification
	// The notification sent to worker threads.
{
public:
	typedef AutoPtr<WorkNotification> Ptr;

	WorkNotification(int data):
		_data(data)
	{
	}

	int data() const
	{
		return _data;
	}

private:
	int _data;
};


class Worker: public Runnable
	// A worker thread that gets work items
	// from a NotificationQueue.
{
public:
	Worker(const std::string& name, NotificationQueue& queue):
		_name(name),
		_queue(queue)
	{
	}

	void run()
	{
		Poco::Random rnd;
		for (;;)
		{

			Notification::Ptr pNf(_queue.waitDequeueNotification());
			if (pNf)
			{
				WorkNotification::Ptr pWorkNf = pNf.cast<WorkNotification>();
				if (pWorkNf)
				{
					{
						FastMutex::ScopedLock lock(_mutex);
						if (_name == "Worker 1")
						{
							InfoL << _name << " got work notification " << pWorkNf->data() << std::endl;
						}
						else if (_name == "Worker 2")
						{
							DebugL << _name << " got work notification " << pWorkNf->data() << std::endl;
						}
						else if (_name == "Worker 3")
						{
							WarnL << _name << " got work notification " << pWorkNf->data() << std::endl;
						}
						else
						{
							ErrorL << _name << " got work notification " << pWorkNf->data() <<"\n"<< std::endl;
						}

					}
					Thread::sleep(rnd.next(200));

				}
			}
			else break;
		}
	}

private:
	std::string        _name;
	NotificationQueue& _queue;
	static FastMutex   _mutex;
};


FastMutex Worker::_mutex;


int main(int argc, char** argv)
{

	LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa",LogLevel::LDebug);
	Logger::get()->add(logChannel);

	NotificationQueue queue;

	// create some worker threads
	Worker worker1("Worker 1", queue);
	Worker worker2("Worker 2", queue);
	Worker worker3("Worker 3", queue);
	Worker worker4("Worker 4", queue);

	// start worker threads
	ThreadPool::defaultPool().start(worker1);
	ThreadPool::defaultPool().start(worker2);
	ThreadPool::defaultPool().start(worker3);
	ThreadPool::defaultPool().start(worker4);

	// distribute some work
	for (int i = 0; i < 50; ++i)
	{
		queue.enqueueNotification(new WorkNotification(i));
		Thread::sleep(300);
	}

	// wait until queue is empty and all threads are
	// waiting for new work.
	while (!queue.empty()) Thread::sleep(200);
	Thread::sleep(500);

	// stop all worker threads
	queue.wakeUpAll();
	ThreadPool::defaultPool().joinAll();

	return 0;
}


