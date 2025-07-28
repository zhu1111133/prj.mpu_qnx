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
//* @brief       json storer header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_STORER_COUNTER_STUB_H_23849784978432
#define JSON_STORER_COUNTER_STUB_H_23849784978432

#include "bosch/vrte/json/json_storer_interface.h"
#include <stdio.h>

namespace bosch {
namespace vrte {
namespace json {

// do not use "print" here, because "printf" may use "malloc" !!!

class JsonStorerCounterStub :  public JsonStorerInterface {
public:
    JsonStorerCounterStub() : JsonStorerInterface() {
        reset_counters();
    } 
    bool CreateAndEnterSubnodeArrayToObject(const char *) noexcept override
    {
        ++CreateAndEnterSubnodeArrayToObjectCallerCounter;
        return true;
    }
    bool CreateAndEnterSubnodeArrayToArray() noexcept override
    {
        ++CreateAndEnterSubnodeArrayToArrayCallerCounter;
        return true;
    }
    bool CreateAndEnterSubnodeObjectToObject(const char *) noexcept override
    {
        ++CreateAndEnterSubnodeObjectToObjectCallerCounter;
        return true;
    }
    bool CreateAndEnterSubnodeObjectToArray() noexcept override
    {
        ++CreateAndEnterSubnodeObjectToArrayCallerCounter;
        return true;
    }
    virtual bool AddStringToArray(const char *) noexcept override {
        ++AddStringToArrayCallerCounter;
        return true;
    }
    virtual bool AddBoolToArray(const bool ) noexcept override {
        ++AddBoolToArrayCallerCounter;
        return true;
    }
    virtual bool AddDoubleToArray(const double ) noexcept override {
        ++AddDoubleToArrayCallerCounter;
        return true;
    }
    virtual bool AddInt32ToArray(const int32_t ) noexcept override {
        ++AddInt32ToArrayCallerCounter;
        return true;
    }
    virtual bool AddNullToArray() noexcept override {
        ++AddNullToArrayCallerCounter;
        return true;
    }
    virtual bool AddStringToObject(const char *, const char *) noexcept override {
        ++AddStringToObjectCallerCounter;
        return true;
    }
    virtual bool AddBoolToObject(const char *, const bool ) noexcept {
        ++AddBoolToObjectCallerCounter;
        return true;
    }
    virtual bool AddDoubleToObject(const char *, const double ) noexcept override {
        ++AddDoubleToObjectCallerCounter;
        return true;
    }
    virtual bool AddInt32ToObject(const char *, const int32_t ) noexcept override {
        ++AddInt32ToObjectCallerCounter;
        return true;
    }
    virtual bool AddNullToObject(const char *) noexcept override {
        ++AddNullToObjectCallerCounter;
        return true;
    }
    bool CloseArrayAndLeaveSubnode() noexcept override
    {
        ++CloseArrayAndLeaveSubnodeCallerCounter;
        return true;
    }
    bool CloseObjectAndLeaveSubnode() noexcept override
    {
        ++CloseObjectAndLeaveSubnodeCallerCounter;
        return true;
    }
    void reset_counters()
    {
        CreateAndEnterSubnodeArrayToObjectCallerCounter = 0;
        CreateAndEnterSubnodeArrayToArrayCallerCounter = 0;
        CreateAndEnterSubnodeObjectToObjectCallerCounter = 0;
        CreateAndEnterSubnodeObjectToArrayCallerCounter = 0;
        AddStringToArrayCallerCounter = 0;
        AddBoolToArrayCallerCounter = 0;
        AddDoubleToArrayCallerCounter = 0;
        AddInt32ToArrayCallerCounter = 0;
        AddNullToArrayCallerCounter = 0;
        AddStringToObjectCallerCounter = 0;
        AddBoolToObjectCallerCounter = 0;
        AddDoubleToObjectCallerCounter = 0;
        AddInt32ToObjectCallerCounter = 0;
        AddNullToObjectCallerCounter = 0;
        CloseArrayAndLeaveSubnodeCallerCounter = 0;
        CloseObjectAndLeaveSubnodeCallerCounter = 0;
    }

    uint32_t CreateAndEnterSubnodeArrayToObjectCallerCounter;
    uint32_t CreateAndEnterSubnodeArrayToArrayCallerCounter;
    uint32_t CreateAndEnterSubnodeObjectToObjectCallerCounter;
    uint32_t CreateAndEnterSubnodeObjectToArrayCallerCounter;
    uint32_t AddStringToArrayCallerCounter;
    uint32_t AddBoolToArrayCallerCounter;
    uint32_t AddDoubleToArrayCallerCounter;
    uint32_t AddInt32ToArrayCallerCounter;
    uint32_t AddNullToArrayCallerCounter;
    uint32_t AddStringToObjectCallerCounter;
    uint32_t AddBoolToObjectCallerCounter;
    uint32_t AddDoubleToObjectCallerCounter;
    uint32_t AddInt32ToObjectCallerCounter;
    uint32_t AddNullToObjectCallerCounter;
    uint32_t CloseArrayAndLeaveSubnodeCallerCounter;
    uint32_t CloseObjectAndLeaveSubnodeCallerCounter;
};

}
}
}


#endif
