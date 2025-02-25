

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

/// @file         examples/linux/test_NotificationCenter.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "Poco/NotificationCenter.h"
#include "Poco/Notification.h"
#include "Poco/Observer.h"
#include "Poco/NObserver.h"
#include "Poco/AutoPtr.h"
#include <pthread.h>

#include <iostream>
using Poco::NotificationCenter;
using Poco::Notification;
using Poco::Observer;
using Poco::NObserver;
using Poco::AutoPtr;
class BaseNotification: public Notification
{

public:
	BaseNotification()
	{
		std::cout << "BaseNotification: " << this <<std::endl;
	}
	~BaseNotification() override
	{
		std::cout << "~BaseNotification: " << this <<std::endl;
	}
};

class SubNotification: public BaseNotification
{
public:
	SubNotification()
	{
		std::cout << "SubNotification: " << this << std::endl;
	}

	~SubNotification() override
	{
		std::cout << "~SubNotification: " << this << std::endl;
	}
};

// 处理函数
class Target
{
public:
	// Observer 用于处理普通指针
	void handleBase(BaseNotification *pNf)
	{
		std::cout << "handleBase: " << pNf->name() << " pid="<< pthread_self() << std::endl;
		pNf->release(); // 需要自己释放
	}

	// NObserver 用于处理智能指针
	void handleSub(const AutoPtr<SubNotification> &pNf)
	{
		std::cout << "handleSub: " << pNf->name() << " pid="<< pthread_self() << std::endl;
	}
};

int main(int argc, char **argv)
{
	NotificationCenter nc;
	Target target;
	std::cout << " pid="<<pthread_self()<< std::endl;

	nc.addObserver(
		// 传递普通指针，需要自己释放
		Observer<Target, BaseNotification>(target, &Target::handleBase)
	);
	nc.addObserver(
		// 传递智能指针，自动释放
		NObserver<Target, SubNotification>(target, &Target::handleSub)
	);
	BaseNotification *b = new BaseNotification;
	SubNotification *s = new SubNotification;

	std::cout << "new "<< b << std::endl;
	std::cout << "new "<< s << std::endl;
	// 同步调用
	nc.postNotification(b);
	nc.postNotification(s);

	nc.removeObserver(
		Observer<Target, BaseNotification>(target, &Target::handleBase)
	);
	nc.removeObserver(
		NObserver<Target, SubNotification>(target, &Target::handleSub)
	);
	return 0;
}