//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_IThreadAttrParserUtility.hpp
/// @brief     Mock for the IThreadAttrParserUtility class
/// @author    Yohan Pistor
//====================================================================================

#ifndef _MOCK_ITHREADATTRPARSERUTILITY_HPP_INCLUDED
#define _MOCK_ITHREADATTRPARSERUTILITY_HPP_INCLUDED

#include "bosch/vrte/exm/IThreadAttrParserUtility.hpp"
#include "gmock/gmock.h"
namespace exm
{

namespace testing
{

class Mock_IThreadAttrParserUtility : public ::bosch::vrte::exm::IThreadAttrParserUtility
{
public:
    /* Mocks for JsonStorerInterface*/
    MOCK_METHOD1(CreateAndEnterSubnodeArrayToObjectImpl, bool(const char*));
    virtual bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override
    {
        return CreateAndEnterSubnodeArrayToObjectImpl(name);
    }
    MOCK_METHOD0(CreateAndEnterSubnodeArrayToArrayImpl, bool());
    virtual bool CreateAndEnterSubnodeArrayToArray() noexcept override
    {
        return CreateAndEnterSubnodeArrayToArrayImpl();
    }
    MOCK_METHOD1(CreateAndEnterSubnodeObjectToObjectImpl, bool(const char*));
    virtual bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override
    {
        return CreateAndEnterSubnodeObjectToObjectImpl(name);
    }
    MOCK_METHOD0(CreateAndEnterSubnodeObjectToArrayImpl, bool());
    virtual bool CreateAndEnterSubnodeObjectToArray() noexcept override
    {
        return CreateAndEnterSubnodeObjectToArrayImpl();
    }
    MOCK_METHOD1(AddStringToArrayImpl, bool(const char*));
    virtual bool AddStringToArray(const char* value) noexcept override
    {
        return AddStringToArrayImpl(value);
    }
    MOCK_METHOD1(AddBoolToArrayImpl, bool(const bool value));
    virtual bool AddBoolToArray(const bool value) noexcept override
    {
        return AddBoolToArrayImpl(value);
    }
    MOCK_METHOD1(AddDoubleToArrayImpl, bool(const double value));
    virtual bool AddDoubleToArray(const double value) noexcept override
    {
        return AddDoubleToArrayImpl(value);
    }
    MOCK_METHOD1(AddInt32ToArrayImpl, bool(const int32_t value));
    virtual bool AddInt32ToArray(const int32_t value) noexcept override
    {
        return AddInt32ToArrayImpl(value);
    }
    MOCK_METHOD0(AddNullToArrayImpl, bool());
    virtual bool AddNullToArray() noexcept override
    {
        return AddNullToArrayImpl();
    }
    MOCK_METHOD2(AddStringToObjectImpl, bool(const char* name, const char* value));
    virtual bool AddStringToObject(const char* name, const char* value) noexcept override
    {
        return AddStringToObjectImpl(name, value);
    }
    MOCK_METHOD2(AddBoolToObjectImpl, bool(const char* name, const bool value));
    virtual bool AddBoolToObject(const char* name, const bool value) noexcept override
    {
        return AddBoolToObjectImpl(name, value);
    }
    MOCK_METHOD2(AddDoubleToObjectImpl, bool(const char* name, const double value));
    virtual bool AddDoubleToObject(const char* name, const double value) noexcept override
    {
        return AddDoubleToObjectImpl(name, value);
    }
    MOCK_METHOD2(AddInt32ToObjectImpl, bool(const char* name, const int32_t value));
    virtual bool AddInt32ToObject(const char* name, const int32_t value) noexcept override
    {
        return AddInt32ToObjectImpl(name, value);
    }
    MOCK_METHOD1(AddNullToObjectImpl, bool(const char* name));
    virtual bool AddNullToObject(const char* name) noexcept override
    {
        return AddNullToObjectImpl(name);
    }
    MOCK_METHOD0(CloseArrayAndLeaveSubnodeImpl, bool());
    virtual bool CloseArrayAndLeaveSubnode() noexcept override
    {
        return CloseArrayAndLeaveSubnodeImpl();
    }
    MOCK_METHOD0(CloseObjectAndLeaveSubnodeImpl, bool());
    virtual bool CloseObjectAndLeaveSubnode() noexcept override
    {
        return CloseObjectAndLeaveSubnodeImpl();
    }

    /* Mocks for JsonInputInterface*/
    static constexpr const char GETC_FAILED = 1;
    MOCK_METHOD0(GetcImplementation, char());
    virtual bool getc_implementation(char& c) noexcept override
    {
        c = GetcImplementation();
        return c != GETC_FAILED;
    }

    /* Mocks for IThreadAttrParserUtility*/
    MOCK_METHOD1(setInputString, ::exm::StdReturnType(const char* string));
};

} // namespace testing

} // namespace exm

#endif // _MOCK_ISTATECLIENTNOTIFICATOR_HPP_INCLUDED
