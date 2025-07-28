//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ServiceClasses_CT.hpp
/// @brief     Helper template functionality
/// @copyright Robert Bosch GmbH 2022
/// @author    bae1yok2
//=============================================================================
#ifndef IT_SERVICE_CLASSES_CT_H_INCLUDED
#define IT_SERVICE_CLASSES_CT_H_INCLUDED

#include <type_traits>
#include <utility>

/** @brief Contains helper methods for Service Class checks. */
namespace service_classes_helper
{
/** @brief Check the given type exists (case formatted is effectively
           (implicitly) checked also. */
template<class T>
struct Void
{
    typedef void type;
};

template<typename T, typename U = void>
struct TypeExists
{
    enum
    {
        value = 0
    };
};

template<typename T>
struct TypeExists<T, typename Void<T>::type>
{
    enum
    {
        value = 1
    };
};

/** @brief Check the given class has a UpperCamelCaseMethod.
            Return 1 if method is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHasUpperCamelCaseMethod
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::UpperCamelCaseMethod));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has a lowerCamelCaseMethod method.
            Return 1 if method is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHaslowerCamelCaseMethod
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::lowerCamelCaseMethod));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has a UpperCamelCaseMethod2 method.
            Return 1 if method is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHasUpperCamelCaseMethod2
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::UpperCamelCaseMethod2));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has a lowerCamelCaseMethod2 method.
            Return 1 if method is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHaslowerCamelCaseMethod2
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::lowerCamelCaseMethod2));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has an UpperCamelCaseEvent event.
            Return 1 if event is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHasUpperCamelCaseEvent
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::UpperCamelCaseEvent));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has an lowerCamelCaseEvent event.
            Return 1 if event is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHaslowerCamelCaseEvent
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::lowerCamelCaseEvent));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has an UpperCamelCaseField field.
            Return 1 if field is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHasUpperCamelCaseField
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::UpperCamelCaseField));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};

/** @brief Check the given class has an lowerCamelCaseField field.
            Return 1 if field is found within the class,
            otherwise return 0. */
template<typename T>
class ClassHaslowerCamelCaseField
{
    typedef char skel;
    class Two
    {
        char x[2];
    };

    template<typename C>
    static skel test(decltype(&C::lowerCamelCaseField));
    template<typename C>
    static Two test(...);

public:
    enum
    {
        value = sizeof(test<T>(0)) == sizeof(char)
    };
};
} // namespace service_classes_helper

#endif // IT_SERVICE_CLASSES_CT_H_INCLUDED
