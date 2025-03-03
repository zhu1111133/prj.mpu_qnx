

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

/// @file         examples/adapter-autosar/test_com_server.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <iostream>
#include <array>
#include <csignal>
#include <atomic>
#include <thread>
#include "ara/core/initialization.h"
#include "ara/log/logger.h"
#include "ara/exec/execution_client.h"
#include <algorithm>

#include "ara/core/map.h"
#include "ara/core/vector.h"
#include "ara/core/span.h"
#include "ara/core/future.h"
#include "ara/core/promise.h"

#include "ara/core/optional.h"
#include "ara/core/variant.h>"

#include "com/e2e/E2EFactory.hpp"

/*
 * 参照的文档是 AUTOSAR_SWS_AdaptivePlatformCore.pdf
 * ara::com 提供了两个方法:
 * 分别是Initialize 和 Deinitialize,其他的都是基础类型
 * ara::com 提供的类型分为几类:
 * 1. Error Handling
 * 2. Containers
 * 3. Strings
 * 4. Thread Support
 * 5. Utility
 * 6. Helper
 */

void print_array(int* ptr, int size)
{
    for (int i = 0; i < size; i++) {
        std::cout << *(ptr + i) << " ";
    }
}

void print_array(ara::core::Span<int> d)
{
    std::cout << "size:" << d.size() << std::endl;
}

void print_int(ara::core::Future<int>& fut)
{
    int x = fut.get();
    std::cout << "value: " << x << '\n';
}

std::map<int, std::string> gDic{
    {1, "hello"},
    {2, "world"}};
bool SearchName(int key, std::string& result)
{
    if (gDic.find(key) != gDic.end()) {
        result = gDic[key];
        return true;
    }
    return false;
}

ara::core::Optional<std::string> SearchName(int key)
{
    if (gDic.find(key) != gDic.end()) {
        return gDic[key];
    }
    return ara::core::nullopt;
}

bool lt(const ara::core::String& target, const ara::core::String& con)
{
    float targetF = 0;
    float conF = 0;
    try {
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
    }
    catch (const std::exception& ex) {
        std::cout << "lt exception: " << ex.what() << std::endl;
        (void)ex;
        return false;
    }
    return targetF < conF;
}

int main()
{
    com::e2e::ProfileConfig_04 pc;
    com::e2e::getE2EProtector(pc);

    // 在和AP其他组件交互之前，必须初始化 SWS_CORE_10001
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        ara::core::ErrorCode ec{rt.Error()};
        return EXIT_FAILURE;
    }

    /* 类型  Error Handling
	 * 1. Exception
	 * 2. ErrorCode
	 * 3. ErrorDomain
	 * 4. Result
	 * 5. Core Error Domain
	 */

    /*
	 * 类型 Containers
	 * 1. Array
	 * 2. Vector
	 * 3. Map
	 * 4. Span
	 */
    ara::core::Map<std::uint64_t, ara::core::String> dic;
    dic[1] = "hello";
    dic[2] = "world";
    for (auto item : dic) {
        std::cout << "only for test" << item.first << item.second << std::endl;
    }

    ara::core::Vector<ara::core::String> vec;
    vec.push_back(ara::core::String("hello"));
    vec.push_back(ara::core::String("world"));

    std::cout << vec.size() << std::endl;

    int data[3] = {4, 4, 4};

    print_array(data, 3);

    // 将数组隐式转换成span，span，可以获取到长度
    print_array(data);

    /*
	 * 类型 Thread Support
	 * 1. Future
	 * 2. Promise
	 */

    ara::core::Promise<int> prom;  // create promise

    ara::core::Future<int> fut = prom.get_future();  // engagement with future

    std::thread th1(print_int, std::ref(fut));  // send future to new thread
    prom.set_value(10);                         // fulfill promise
    // (synchronizes with getting the future)
    th1.join();

    /*
	 * 类型 Utility
	 * 1. Optional
	 * 2. Variant https://blog.csdn.net/janeqi1987/article/details/100568096
	 */

    // 用和没用Optional的差别
    // 不用Optional
    std::string rt0{};
    if (SearchName(1, rt0)) {
        std::cout << rt0 << std::endl;
    }
    // 使用Optional可以直接判断
    ara::core::Optional<std::string> rt1 = SearchName(2);
    // 可以直接判断变量是否有结果
    if (rt1) {
        // 如果没有值，则显示默认值
        std::cout << rt1->data() << std::endl;
    }

    ara::core::Optional<std::string> rt2 = SearchName(3);
    std::cout << rt2.value_or("default value") << std::endl;

    ara::core::Variant<int, bool, std::string> x, y, z;
    x = 1;
    y = true;
    z = std::string("hellow");

    std::cout << *x.get<int>() << std::endl;

    // 如果没有存值，返回default值
    std::string aaa = "aaaa";
    std::cout << *x.get_if(&aaa) << std::endl;
    std::cout << *z.get<std::string>() << std::endl;

    ara::core::String speed = "0.000000";
    ara::core::String con = "3";
    if (lt(speed, con)) {
        std::cout << "yes" << std::endl;
    }
    else {
        std::cout << "no" << std::endl;
    }

    /* 类型 Helper
	 * 1. InstanceSpecifier
	 * class representing an AUTOSAR Instance Specifier, which is basically an AUTOSAR shortname-path wrapper.
	 */

    //
    ara::core::Result<void> result{ara::core::Deinitialize()};

    return 0;
}
