/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#include <assert.h>
#include <gtest/gtest.h>
#include <iostream>
#include <string>

/**
 * @brief Some basic tests to check for correct functionality of a
 * custom pattern for template interfaces.
 *
 * Since PIPC is performance-critical, we don't want to introduce virtual
 * classes only to define interfaces or for mock injection during testing.
 * However, we still want interfaces and mock injection.
 * Mock injection is possible with class templates, but we don't have interfaces
 * this way. This makes the code hard to understand and develop, since we loose
 * code completion within the IDEs and the interface is nowhere specified in the
 * code.
 *
 * The following pattern helps us to define an
 * interface without having to create abstract classes for it. This test
 * contains an example pattern and some tests to verify its correct
 * functionality.
 */

/**
 * @brief Replacement for std::void_t, only available in C++17
 */
namespace utils
{
template<class...>
using void_t = void;
}

/**
 * @brief Template pattern to test for a method's existence.
 *
 * In this case we check for the function 'void whatAmI()'.
 *
 * @remark
 * Used in this test to get some default behavior out of a method if the
 * class doesn't provide it by itself. Not very useful in general,
 * because the default is available only through the interface
 * and not in the class itself, due to missing inheritance.
 */
template<typename, typename = void>
struct has_whatAmI : std::false_type
{
};
template<typename T>
struct has_whatAmI<T, utils::void_t<decltype(&T::whatAmI)>> : std::is_same<void, decltype(std::declval<T>().whatAmI())>
{
};

/** @brief The Template Interface. */
template<typename TImpl>
class TIAnimal
{
public:
    /** @brief This is an interface, an object by itself must never exist. */
    TIAnimal()                       = delete;
    TIAnimal(const TIAnimal<TImpl>&) = delete;
    TIAnimal(TIAnimal<TImpl>&&)      = delete;

    /**
     * @brief Interface method.
     *
     * This method must always be overridden by interface providers.
     */
    constexpr void saySomething()
    {
        reinterpret_cast<TImpl*>(this)->saySomething();
    }

    /** @brief Another interface method.
     *
     * Here we leave out the implementation, shall lead to a compiler error.
     */
    constexpr void saySomethingElse()
    {
        reinterpret_cast<TImpl*>(this)->saySomethingElse();
    }

    /**
     * @brief Overridable base method.
     *
     * This method provides a default implementation, if the class doesn't
     * provide anything on its own.
     */
    template<typename P = TImpl, typename std::enable_if<!has_whatAmI<P>::value, P>::type* = nullptr>
    constexpr void whatAmI()
    {
        std::cout << "TIAnimal: I am an animal" << std::endl;
    }
    template<typename P = TImpl, typename std::enable_if<has_whatAmI<P>::value, P>::type* = nullptr>
    constexpr void whatAmI()
    {
        reinterpret_cast<TImpl*>(this)->whatAmI();
    }
};

/** @brief An animal implementation for a lion. */
class Lion
{
public:
    /** @brief We adhere to the TIAnimal interface. */
    inline operator TIAnimal<Lion>&()
    {
        return *reinterpret_cast<TIAnimal<Lion>*>(this);
    }

    /** @brief Custom constructor, nothing special. */
    Lion(const std::string& name) : name_(name)
    {
    }

    /** @brief Interface implementation. */
    void saySomething()
    {
        std::cout << "Lion: My name is : " << name_ << std::endl;
    }

    /** @brief Overridden base method. */
    void whatAmI()
    {
        std::cout << "Lion: I am a cat!" << std::endl;
    }

private:
    /** @brief Lion-specific method, not part of the interface. */
    void onlyLionsCanDoThis()
    {
        std::cout << "Lion: ROAARRRRR" << std::endl;
    }

    std::string name_;
};

/** @brief A name, but no unknown animal type. */
class UnknownAnimal
{
public:
    /** @brief We adhere to the TIAnimal interface. */
    inline operator TIAnimal<UnknownAnimal>&()
    {
        return *reinterpret_cast<TIAnimal<UnknownAnimal>*>(this);
    }

    /** @brief Custom constructor, nothing special. */
    UnknownAnimal(const std::string& name) : name_(name)
    {
    }

    /** @brief Interface implementation. */
    void saySomething()
    {
        std::cout << "UnknownAnimal: My name is : " << name_ << std::endl;
    }

private:
    std::string name_;
};

class T_TemplateInterface_UT : public testing::Test
{
public:
    T_TemplateInterface_UT()
    {
    }
};

TEST_F(T_TemplateInterface_UT, UnknownAnimal)
{
    // The original variable and a reference via template interface
    UnknownAnimal animal{"Sid"};
    TIAnimal<UnknownAnimal>& animalRef = animal;

    std::cout << std::endl << "Test interface method:" << std::endl;
    animal.saySomething();
    animalRef.saySomething();

    // Missing implementation leads to compiler error as planned
    // std::cout << std::endl << "Test missing interface method:" << std::endl;
    // animal.saySomethingElse();
    // animalRef.saySomethingElse();

    std::cout << std::endl << "Test default implementation:" << std::endl;
    // Not available in the original class
    // animal.whatAmI();
    animalRef.whatAmI();
}

TEST_F(T_TemplateInterface_UT, Lion)
{
    // The original variable and a reference via template interface
    Lion lion{"Simba"};
    TIAnimal<Lion>& lionRef = lion;

    std::cout << std::endl << "Test interface method:" << std::endl;
    lion.saySomething();
    lionRef.saySomething();

    // Missing implementation leads to compiler error as planned
    // std::cout << std::endl << "Test missing interface method:" << std::endl;
    // lion.saySomethingElse();
    // lionRef.saySomethingElse();

    std::cout << std::endl << "Test override of default implementation:" << std::endl;
    // This is a TODO for now and could be done
    lion.whatAmI();
    lionRef.whatAmI();
}
