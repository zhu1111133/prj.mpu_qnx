/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_Json.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include <Poco/JSON/JSON.h>
#include <Poco/JSON/Array.h>
#include <Poco/JSON/Parser.h>
#include <Poco/JSON/ParseHandler.h>
#include <Poco/Dynamic/Var.h>
#include <Poco/DynamicStruct.h>
#include <Poco/StreamCopier.h>
#include <iostream>
#include "jsonHelper.hpp"

using namespace bosch::bsw::swupdate::util;

int main(int argc, char* argv[])
{
    {
        std::string jsonStr{R"({"cmd": "notify_enterbootloader","value": "111"})"};
        Poco::JSON::Parser jsonParser;
        Poco::JSON::Object::Ptr objectPtr = jsonParser.parse(jsonStr).extract<Poco::JSON::Object::Ptr>();
        if (objectPtr) {
            std::string cmdname = objectPtr->get("cmd").toString();
            std::cout << "cmd: " << cmdname << std::endl;
            // test wrong key
            try {
                std::string value = objectPtr->get("vaule").toString();
                std::cout << "value: " << value << std::endl;
            }
            catch (const std::exception& ex) {
                std::cout << "exception: " << ex.what() << std::endl;
            }
            if (!objectPtr->has("vaule")) {
                std::cout << "no vaule key" << std::endl;
            }
            Poco::Dynamic::Var var = objectPtr->get("vaule");
            if (var.isEmpty()) {
                std::cout << "no vaule key too" << std::endl;
            }

            std::string ss = json::get(objectPtr, "vaule");
            if (ss.empty()) {
                std::cout << "get vaule key empty" << std::endl;
            }
        }
    }

    // invalid json
    {
        try {
            std::string jsonStr{R"({"cmd": "notify_enterbootloader","value": "111")"};
            Poco::JSON::Parser jsonParser;
            Poco::JSON::Object::Ptr objectPtr = jsonParser.parse(jsonStr).extract<Poco::JSON::Object::Ptr>();
            if (objectPtr) {
                std::cout << "objectPtr1 not null" << std::endl;
                std::string cmdname = objectPtr->get("cmd").toString();
                std::cout << "cmd: " << cmdname << std::endl;
            }
            else {
                std::cout << "objectPtr1 null" << std::endl;
            }
        }
        catch (const std::exception& ex) {
            std::cout << "ex: " << ex.what() << std::endl;
        }
    }

    // invalid json
    {
        std::string jsonStr{R"({"cmd": "notify_enterbootloader","value": "111")"};
        Poco::Dynamic::Var var = json::parse(jsonStr);
        if (var.isEmpty()) {
            std::cout << "can not pass json" << std::endl;
        }
        Poco::JSON::Object::Ptr objectPtr = json::extract(var);
        if (!objectPtr) {
            std::cout << "objectPtr1 is null" << std::endl;
        }
        std::string s = json::toString(var);
        if (s.empty()) {
            std::cout << "s is empty" << std::endl;
        }
    }

    // Array
    {
        std::string jsonStr{R"({"cmd": "notify_enterbootloader", "num": 1000, "value": ["a", "b", "c"]})"};
        Poco::JSON::Object::Ptr objectPtr = json::extract(json::parse(jsonStr));
        // int
        uint64_t num = json::getUInt64(objectPtr, "num");
        std::cout << "num " << num << std::endl;
        Poco::JSON::Array::Ptr arrayPtr = json::getArray(objectPtr, "value");
        for (unsigned int i = 0; i < arrayPtr->size(); i++) {
            std::string item = json::toString(arrayPtr->get(i));
            std::cout << "item " << i << ": " << item << std::endl;
            std::cout << "heh: " << i << ": " << arrayPtr->get(i).toString() << std::endl;
        }
    }

    // Array
    {
        std::string jsonStr{R"({"cdts": [{"key": "key1", "value": "3", "operator": "<"}, {"key": "key2", "value": "4", "operator": "="}],"config": "/cache/update"})"};
        Poco::JSON::Object::Ptr objectPtr = json::extract(json::parse(jsonStr.c_str()));
        std::string packagePath = json::get(objectPtr, "config");
        std::cout << "config: " << packagePath << std::endl;
        Poco::JSON::Array::Ptr cdts = json::getArray(objectPtr, "cdts");
        if (cdts) {
            // iterate array to set the conditions
            for (unsigned int i = 0; i < cdts->size(); i++) {
                Poco::JSON::Object::Ptr elePtr = json::extract(cdts->get(i));
                std::string key = json::get(elePtr, "key");
                std::string value = json::get(elePtr, "value");
                std::string oper = json::get(elePtr, "operator");
                std::cout << "element " << i << ":" << key << " " << oper << " " << value << std::endl;
                ;
            }
        }
        Poco::JSON::Array::Ptr ssArray = json::getArray(objectPtr, "ssss");
        if (!ssArray) {
            std::cout << "ssArray null" << std::endl;
        }
    }

    // nesting object
    {
        std::string jsonStr{R"({"update_manifest": {"action": "install","artifact_number": 1,"artifacts": [{"artifact_package_size": 0, "artifact_security": {}, "artifact_address": "artefact_0", "artifact_type": "MasterSoc"}], "totalsize": 9235548360 }})"};
        Poco::JSON::Object::Ptr objectPtr = json::extract(json::parse(jsonStr.c_str()));
        Poco::JSON::Object::Ptr updateManifestPtr = json::getObject(objectPtr, "update_manifest");
        if (updateManifestPtr) {
            uint64_t size = json::getUInt64(updateManifestPtr, "totalsize");
            std::cout << "size: " << size << std::endl;
        }
        else {
            std::cout << "updateManifestPtr null" << std::endl;
        }
    }
}