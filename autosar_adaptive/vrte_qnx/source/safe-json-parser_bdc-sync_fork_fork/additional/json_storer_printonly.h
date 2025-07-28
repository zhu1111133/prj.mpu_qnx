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

#ifndef JSON_STORER_PRINTONLY_H_23849784978432
#define JSON_STORER_PRINTONLY_H_23849784978432

#include "json_storer_interface.h"
#include <stdio.h>

namespace bosch {
namespace vrte {
namespace json {

class JsonStorerPrintOnly :  public JsonStorerInterface {
public:
    bool CreateAndEnterSubnodeArrayToObject(const char *name) noexcept override
    {
        printf("create and enter array added to object wit name \"%s\"\n", name);
        return true;
    }
    bool CreateAndEnterSubnodeArrayToArray() noexcept override
    {
        printf("create and enter array added to array\n");
        return true;
    }
    bool CreateAndEnterSubnodeObjectToObject(const char *name) noexcept override
    {
        printf("create and enter object added to object with name \"%s\"\n", name);
        return true;
    }
    bool CreateAndEnterSubnodeObjectToArray() noexcept override
    {
        printf("create and enter object added to array\n");
        return true;
    }
    virtual bool AddStringToArray(const char *value) noexcept override {
        printf("add array string item : \"%s\"\n", value);
        return true;
    }
    virtual bool AddBoolToArray(const bool value) noexcept override {
        printf("add array bool item : \"%s\"\n", value  ? "true" : "false");
        return true;
    }
    virtual bool AddDoubleToArray(const double value) noexcept override {
        printf("add array double item : %lf\n", value );
        return true;
    }
    virtual bool AddInt32ToArray(const int32_t value) noexcept override {
        printf("add array int item : %d\n", value );
        return true;
    }
    virtual bool AddNullToArray() noexcept override {
         printf("add array null item\n");
         return true;
    }
    virtual bool AddStringToObject(const char *name, const char *value) noexcept override {
        printf("add object string item : \"%s\" = \"%s\"\n", name, value);
        return true;
    }
    virtual bool AddBoolToObject(const char *name, const bool value) noexcept {
        printf("add object bool item : \"%s\" = \"%s\"\n", name, value  ? "true" : "false");
        return true;
    }
    virtual bool AddDoubleToObject(const char *name, const double value) noexcept override {
        printf("add object double item : \"%s\" = %lf\n", name, value);
        return true;
    }
    virtual bool AddInt32ToObject(const char *name, const int32_t value) noexcept override {
        printf("add object int item : \"%s\" = %d\n", name, value);
        return true;
    }
    virtual bool AddNullToObject(const char *name) noexcept override {
        printf("add object null item : \"%s\"\n", name);
        return true;
    }
    bool CloseArrayAndLeaveSubnode() noexcept override
    {
        printf("leave array\n");
        return true;
    }
    bool CloseObjectAndLeaveSubnode() noexcept override
    {
        printf("leave object\n");
        return true;
    }
};

}
}
}


#endif
