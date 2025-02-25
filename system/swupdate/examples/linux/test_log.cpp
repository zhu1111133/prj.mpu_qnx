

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

/// @file         tests/test_hello.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

class TestLog
{
public:
    template <typename T>
    TestLog(const T& t)
    {
        _ss << t;
    };
    ~TestLog(){};

    //通过此友元方法，可以打印自定义数据类型
    friend ostream& operator<<(ostream& out, const TestLog& obj)
    {
        return out << "TestLog:" << obj._ss.str();
    }

private:
    stringstream _ss;
};

int main()
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannel::Ptr filechannel = make_shared<FileChannel>("filechannel", "./test.log", LogLevel::LTrace);

    Logger::get()->add(logChannel);
    Logger::get()->add(filechannel);
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    ThreadHelper::setThreadName("test_log");
    InfoL << "测试std::cout风格打印：";
     //ostream支持的数据类型都支持,可以通过友元的方式打印自定义类型数据
     TraceL << "object int"<< TestLog((int)1)  << endl;
     DebugL << "object short:"<<TestLog((short)2)  << endl;
     InfoL << "object float:" << TestLog((float)3.12345678)  << endl;
     WarnL << "object double:" << TestLog((double)4.12345678901234567)  << endl;
     ErrorL << "object void *:" << TestLog((void *)0x12345678) << endl;
     ErrorL << "object string:" << TestLog("test string") << endl;
     usleep(1000*100);

    // //这是ostream原生支持的数据类型
     TraceL << "int"<< (int)1  << endl;
     DebugL << "short:"<< (short)2  << endl;
     InfoL << "float:" << (float)3.12345678  << endl;
     WarnL << "double:" << (double)4.12345678901234567  << endl;
     ErrorL << "void *:" << (void *)0x12345678 << endl;
    // //根据RAII的原理，此处不需要输入 endl，也会在被函数栈pop时打印log
     ErrorL << "without endl!";

     static OnceToken s{[](){
     	ErrorL << "AAAAAAA";
     },[](){
     	ErrorL << "BBBB";
     }};

     PrintI("测试printf风格打印：");
     PrintT("this is a %s test: %d", "printf trace", 124);
     PrintD("this is a %s test: %p", "printf debug", (void*)124);
     PrintI("this is a %s test: %c", "printf info", 'a');
     PrintW("this is a %s test: %X", "printf warn", 0x7F);
     PrintE("this is a %s test: %x", "printf err", 0xab);

    return 0;
}
