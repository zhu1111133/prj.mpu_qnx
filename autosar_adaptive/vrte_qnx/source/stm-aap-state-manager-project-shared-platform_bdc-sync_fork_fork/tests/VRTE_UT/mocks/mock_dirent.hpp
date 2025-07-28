//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/mock_dirent.hpp
/// @brief     Mock of dirent.h
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_DIRENT_HPP_INCLUDED
#define MOCK_DIRENT_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include <cstring>
#include <dirent.h>

/// @brief Helper class allowing us to create 'dirent' objects although
///        the actual size of these structs is hidden (this the charBuffer at the end).
struct Mock_direntStruct
{
    Mock_direntStruct(const char* f_filename)
    {
        std::memset(&dirent, 0, sizeof(dirent));
        std::memset(charBuffer, 0, sizeof(charBuffer));
        std::strncpy(static_cast<char*>(&(dirent.d_name[0])), f_filename, sizeof(charBuffer));
        charBuffer[sizeof(charBuffer) - 1] = '\0';
    }

    struct dirent dirent;
    char          charBuffer[256];  // char buffer in order to extend the size of dirent.d_name
};

class Mock_dirent
{
public:
    MOCK_METHOD1(opendir, DIR*(const char* name));
    MOCK_METHOD1(readdir, struct dirent*(DIR* dirp));
    MOCK_METHOD1(closedir, int(DIR* dirp));
};

Mock_dirent* g_mockdirent = nullptr;
CREATE_MOCK_INSTANCE(Mock_dirent, g_mockdirent);

DIR* Mock_opendir(const char* name)
{
    return g_mockdirent->opendir(name);
}

struct dirent* Mock_readdir(DIR* dir)
{
    return g_mockdirent->readdir(dir);
}

int Mock_closedir(DIR* dir)
{
    return g_mockdirent->closedir(dir);
}

#endif  // MOCK_DIRENT_HPP_INCLUDED
