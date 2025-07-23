//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      LoaderDependency.cpp
/// @brief     Dependency class Implementation
/// @author

#include "ldr/LoaderDependency.hpp"

#include "utils/c/string.hpp"      //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace ldr
{    
    Dependency::Dependency():
        id(INVALID_ID),
        type(Type::RUNNING)
    {
    }
    
    Dependency::~Dependency()
    {
        // left empty
    }
    
    int8_t Dependency::init( const id_t id_, Dependency::Type type_ )
    {
        if(INVALID_ID == id_)
        {
            return -1;
        }

        id = id_;
        
        type = type_;
        
        return 0;
    }

    
}
}
