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
 *  \brief     main test support
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Anjana Devi Narayanan
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */
#include "test_support.hpp"
#include "FileSync.hpp"

class TestReporter
{
    public:
        TestReporter()
        {
            TEST_START("exm_main");
        }
        
        ~TestReporter()
        {
            if(FileSync::LockIfPossible("pass_lock"))
            {
                TEST_PASSED();
            }
        }
};

TestReporter global_reporter;
