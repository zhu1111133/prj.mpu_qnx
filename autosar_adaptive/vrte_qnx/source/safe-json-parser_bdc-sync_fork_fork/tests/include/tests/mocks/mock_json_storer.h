//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//******************************************************************************
//* @brief       json storer mock
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef MOCK_JSON_STORER_H_23849784978432
#define MOCK_JSON_STORER_H_23849784978432

#include <cstdint>
#include <json/json_storer_interface.h>

namespace bosch {
namespace vrte {
namespace json {

class MockJsonStorer : public JsonStorerInterface {
public:
    MOCK_METHOD1(CreateAndEnterSubnodeArrayToObjectImpl, bool(const char *));
    virtual bool CreateAndEnterSubnodeArrayToObject(const char *name) noexcept override
    {
        return CreateAndEnterSubnodeArrayToObjectImpl(name);
    }
    MOCK_METHOD0(CreateAndEnterSubnodeArrayToArrayImpl, bool());
    virtual bool CreateAndEnterSubnodeArrayToArray() noexcept override
    {
        return CreateAndEnterSubnodeArrayToArrayImpl();
    }
    MOCK_METHOD1(CreateAndEnterSubnodeObjectToObjectImpl, bool(const char *));
    virtual bool CreateAndEnterSubnodeObjectToObject(const char *name) noexcept override
    {
        return CreateAndEnterSubnodeObjectToObjectImpl(name);
    }
    MOCK_METHOD0(CreateAndEnterSubnodeObjectToArrayImpl, bool());
    virtual bool CreateAndEnterSubnodeObjectToArray() noexcept override
    {
        return CreateAndEnterSubnodeObjectToArrayImpl();
    }
    MOCK_METHOD1(AddStringToArrayImpl, bool(const char *));
    virtual bool AddStringToArray(const char *value) noexcept override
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
    MOCK_METHOD2(AddStringToObjectImpl, bool(const char *name, const char *value));
    virtual bool AddStringToObject(const char *name, const char *value) noexcept override
    {
        return AddStringToObjectImpl(name, value);
    }
    MOCK_METHOD2(AddBoolToObjectImpl, bool(const char *name, const bool value));
    virtual bool AddBoolToObject(const char *name, const bool value) noexcept override
    {
        return AddBoolToObjectImpl(name, value);
    }
    MOCK_METHOD2(AddDoubleToObjectImpl, bool(const char *name, const double value));
    virtual bool AddDoubleToObject(const char *name, const double value) noexcept override
    {
        return AddDoubleToObjectImpl(name, value);
    }
    MOCK_METHOD2(AddInt32ToObjectImpl, bool(const char *name, const int32_t value));
    virtual bool AddInt32ToObject(const char *name, const int32_t value) noexcept override
    {
        return AddInt32ToObjectImpl(name, value);
    }
    MOCK_METHOD1(AddNullToObjectImpl, bool(const char *name));
    virtual bool AddNullToObject(const char *name) noexcept override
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
};

}
}
}


#endif
