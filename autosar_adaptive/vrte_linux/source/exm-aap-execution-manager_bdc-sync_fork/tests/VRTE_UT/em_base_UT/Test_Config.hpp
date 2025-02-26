//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Test_Config.hpp
/// @brief     Declaration/Definition of Test_Config
/// @author    baetz
//=============================================================================
#ifndef _TEST_CONFIG_HPP_
#define _TEST_CONFIG_HPP_


namespace exm
{
namespace testing
{

enum class Config
{
    StartReturnsOK = 0,
    StartReturnsError,
};


}
} /* all namespaces */

extern exm::testing::Config MfeConfig;

#endif // _TEST_CONFIG_HPP_
