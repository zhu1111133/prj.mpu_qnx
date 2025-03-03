//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Test_Config.hpp
/// @brief     Declaration/Definition of Test_Config
/// @author    baetz
//====================================================================================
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
} // namespace exm

extern exm::testing::Config MfeConfig;

#endif // _TEST_CONFIG_HPP_
