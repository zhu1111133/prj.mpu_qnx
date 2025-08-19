//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// NOTE: Rename file to for e.g. MockSomeClass.hpp!

#ifndef _MOCK_TEMPLATE_HPP_INCLUDED
#define _MOCK_TEMPLATE_HPP_INCLUDED

#include "gmock/gmock.h"

// #include "SomeClass.h"
// Header content of some class we want to mock

namespace bosch
{
namespace vrte
{

class SomeClass
{
public:
    // This constructor has no definition, therefore we have to give a dummy later
    SomeClass();

    // This destructor has no definition, therefore we have to give a dummy later
    virtual ~SomeClass();

    // Example for void method
    // virtual is important if you want to use the clean simple method for mocking
    // if it is not virtual you require the redirection implementation which will
    // be explained later
    virtual void someVoidMethod();

    // Example for method with return an argument
    virtual uint16_t someReturnMethod(const char* f_someParameter);
};

}  // namespace vrte
}  // namespace bosch
// End of header content

// This is where the actual mock header content starts
// First we have to create a derived mock class
namespace bosch
{
namespace vrte
{

class MockSomeClass : public SomeClass
{
public:
    // MOCK_METHOD<number of arguments>(<method name>, <return type>(<argument-1>, <argument-n>));
    MOCK_METHOD0(someVoidMethod, void());
    MOCK_METHOD1(someReturnMethod, uint16_t(const char* f_someParameter));
};

// Since the original header had no default content for the constructor or destructor,
// we have to define the default implementation.
SomeClass::SomeClass()
{
}

SomeClass::~SomeClass()
{
}

// If you can pass the derived MockSomeClass to your unit under test you are already done
// Often we just use the SomeClass in our unit under test in this case we need
// a redirection from SomeClass to the mock

// Global mock class pointer we require this for the redirection
// We will delete this in the destructor of the GoogleTest Fixture
MockSomeClass* s_mockSomeClass_p = new MockSomeClass();

// Here we do the redirection
void SomeClass::someVoidMethod()
{
    s_mockSomeClass_p->someVoidMethod();
}

uint16_t SomeClass::someReturnMethod(const char* f_someParameter)
{
    return s_mockSomeClass_p->someReturnMethod(f_someParameter);
}

}  // namespace vrte
}  // namespace bosch

// Done now we have a complete Mock, please make sure to mock every available
// public method of the class you want to mock.
#endif  // _MOCK_TEMPLATE_HPP_INCLUDED
