//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   test_helper.hpp
/// @brief  Definition of class test_helper
//=============================================================================

//Testing includes
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "FileSync.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>


bool CreateFile(const char* const filename)
{
    std::ofstream file(filename);
    return(FileSync::Exists(filename)?true:false);
}

bool RemoveFile(const char* const filename)
{
    if(FileSync::Exists(filename))
    {
      remove(filename);
      return(FileSync::Exists(filename)? false:true);
    }
    else 
    {
        return true;
    }
    
}