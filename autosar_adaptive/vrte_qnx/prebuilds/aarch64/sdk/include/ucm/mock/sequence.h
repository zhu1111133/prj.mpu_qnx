//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file         src/ucm/mock/mock_sequence.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_BUILD_UCM_MOCK_SEQUENCE_H_
#define UCM_AAP_BUILD_UCM_MOCK_SEQUENCE_H_

#include "ucm/mock/any.h"

#ifdef __linux__
#include <unistd.h>
#include <execinfo.h>
#endif

#include <cxxabi.h>

#include <deque>
#include <memory>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace bosch    {
namespace vrte     {
namespace ucm      {
namespace mock     {

template <typename T>
inline std::string type_name()
{
    int status;
    std::string retval;
    const std::type_info& ti = typeid(T);
    char* realname = abi::__cxa_demangle(ti.name(), NULL, NULL, &status);
    if (status == 0) {
        retval = realname;
    }
    std::free(realname);
    return retval;
}

template <>
inline std::string type_name<void>() { return "void"; }

struct Sequence
{
protected:
    Sequence() = default;
    ~Sequence() = default;

private:
    struct Fifo final
        : protected std::deque<Any>
    {
        ~Fifo()
        {
            if (not empty())
                std::cout << "Warning: mock sequence not "
                             "empty on destruction\n";
        }
        std::deque<Any>& deque() {return *this;}
    };

public:
    struct Debug final
    {
        explicit Debug(bool flag) noexcept
        {
            oldval() = Sequence::debug_flag();
            Sequence::debug_flag() = flag;
        }

        ~Debug()
        {
            Sequence::debug_flag() = oldval();
        }

        static bool& oldval() noexcept
        {
            thread_local static bool oldval{false};
            return oldval;
        }
    };

    static bool& debug_flag() noexcept
    {
        thread_local static bool flag_{false};
        return flag_;
    }

    static void debug(bool value) noexcept
    {
        debug_flag() = value;
    }

    template<typename T>
    static void debug_push() noexcept
    {
        counter_on_push();
        if (debug_flag()) {
            std::cout << "[" << std::setw(4) << "PUSH" << "]: "
                      << "[" << std::setw(3) << counter_pp() << "] "
                      << "[" << type_name<T>() << "]" << std::endl;
        }
    }

    template<typename T>
    static void debug_pop() noexcept
    {
        counter_on_pop();
        if (debug_flag()) {
            std::cout << "[" << std::setw(4) << "POP" << "]: "
                      << "[" << std::setw(3) << counter_mm() << "] "
                      << "[" << type_name<T>() << "]" << std::endl;
        }
        counter_reset();
    }

    static size_t& counter_pp() noexcept
    {
        static size_t variable{0};
        return variable;
    }

    static size_t& counter_mm() noexcept
    {
        static size_t variable{0};
        return variable;
    }

    static void counter_on_push() noexcept
    {
        ++counter_pp();
    }

    static void counter_on_pop() noexcept
    {
        ++counter_mm();
    }

    static void counter_reset() noexcept
    {
        if (counter_mm() == counter_pp()) {
            counter_mm() = 0;
            counter_pp() = 0;
        }
    }

    #ifdef __linux__
    static void print_backtrace()
    {
        constexpr static size_t buff_size = 100;
        void *buffer[buff_size];
        int nptrs = backtrace(buffer, buff_size);
        printf("backtrace() returned %d addresses\n", nptrs);
        backtrace_symbols_fd(buffer, nptrs, STDOUT_FILENO);
    }
    #else
    static void print_backtrace()
    {
    }
    #endif

    static std::deque<Any>& fifo()
    {
        static Fifo value;
        return value.deque();
    }

    static void clear()
    {
        fifo().clear();
        counter_mm() = 0;
        counter_pp() = 0;
    }

    template<typename T>
    static void push()
    {
        fifo().push_back(Any::make<T>());
        debug_push<T>();
    }

    template<typename T>
    static void push(T&& t)
    {
        fifo().push_back(Any::make<T>(static_cast<T&&>(t)));
        debug_push<T>();
    }

    template<typename T, typename... U>
    static void emplace(U&&... u)
    {
        fifo().push_back(Any::make<T>(static_cast<U&&>(u)...));
        debug_push<T>();
    }

    template<typename T, typename... U>
    static void unique(U&&... u)
    {
        fifo().push_back(Any::make<std::unique_ptr<T>>(
                    std::make_unique<T>(static_cast<U&&>(u)...)));
        debug_push<T>();
    }

    template<typename T, typename... U>
    static void shared(U&&... u)
    {
        fifo().push_back(Any::make<std::shared_ptr<T>>(
                    std::make_shared<T>(static_cast<U&&>(u)...)));
        debug_push<T>();
    }

    template<typename T>
    static void push_exception(T&& t)
    {
        fifo().push_back(Any::make_exception<T>(static_cast<T&&>(t)));
        debug_push<T>();
    }

    template<typename T, typename... U>
    static void emplace_exception(U&&... u)
    {
        fifo().push_back(Any::make_exception<T>(static_cast<U&&>(u)...));
        debug_push<T>();
    }

    template<typename T>
    static T pop()
    {
        debug_pop<T>();

        if (fifo().empty()) {
            std::cout << std::string(__PRETTY_FUNCTION__) 
                      << " empty fifo" << std::endl;
            print_backtrace();
            std::exit(1);
        }

        try {
            Any tmp = static_cast<Any&&>(fifo().front());
            fifo().pop_front();
            return tmp.get<T>();
        }
        catch (const ValueError& e) {
            std::cout << "POP Exception: " << e.what() << std::endl;
            print_backtrace();
            std::exit(1);
        }
    }
};

} // namespace mock
} // namespace ucm
} // namespace vrte
} // namespace bosch

#endif // UCM_AAP_BUILD_UCM_MOCK_SEQUENCE_H_
