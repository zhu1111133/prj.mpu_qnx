//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      
/// @brief     
/// @author    
//=============================================================================
 
#include "ucm/ucm-ipc/exm/ucm/ipc/exm_client.h"
#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"
#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"

using namespace bosch::vrte::exm::ucm::ipc;

void exm_client()
{
    EXM_Client client(42);

    std::string swc = "ucm-swc";
    EXM_Message::Result res = EXM_Message::Result::kFailure;
    EXM_Message::Action act = EXM_Message::Action::kInstall;
    std::cout << "Request swc[" << swc << "], act["
            << EXM_Message::action_cstr(act) << "]" << std::endl;
    
    client.request(act, swc);

    swc.clear();
    act = EXM_Message::Action::kFailure;
    client.response(act, res, swc);
    std::cout << "Response swc[" << swc << "], act["
            << EXM_Message::action_cstr(act) << "], res["
            << EXM_Message::result_cstr(res) << "]" << std::endl;
            
}
