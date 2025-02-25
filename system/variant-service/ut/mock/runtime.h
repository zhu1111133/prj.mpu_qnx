//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/runtime.h
/// @brief     Stub implementation of Runtime class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=======================================================================================================================================================

#ifndef ARA_RUNTIME_H_INCLUDED
#define ARA_RUNTIME_H_INCLUDED

#include <string>

namespace ara
{

class Runtime
{
public:
    virtual ~Runtime(){};
    static Runtime& GetInstance(const std::string& f_name = "dummy", const std::string& f_manifestFile = "")
    {
        (void)f_name;
        (void)f_manifestFile;

        getInstance();

        return *mpInstance;
    }

    static Runtime* getInstance()
    {
        if (mpInstance == nullptr)
        {
            mpInstance = new Runtime();
        }

        return mpInstance;
    }

    static void deleteInstance()
    {
        if (mpInstance != nullptr)
        {
            delete mpInstance;
            mpInstance = nullptr;
        }
    }

    static Runtime* mpInstance;
};

}  // namespace ara

#endif
