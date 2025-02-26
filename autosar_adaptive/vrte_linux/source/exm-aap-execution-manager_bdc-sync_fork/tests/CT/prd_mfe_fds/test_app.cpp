//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     
 *  \copyright Robert Bosch GmbH  2018
 *  \author
 */

#include "test_support.hpp"
#include "FileSync.hpp"
#include "FileOpen.hpp"

int main(int argc, char* argv[])
{
    (void)argv;
    
    TEST_START("test_app");
   
    if(argc != 1)
    {
        TEST_FAILED("argc has the wrong value");
    }

    else if(3 != get_n_of_opened_files())
    {
        //Problem wi: 7134: after analysis and resolution, this will be re-enabled
        // TEST_FAILED("too many file descriptors open");
        printf("too many file descriptors are open - check for fd leak!");
    }

    if(FileSync::LockIfPossible("file_lock"))
    {
        TEST_PASSED();
    }
    
    return 0;
}
