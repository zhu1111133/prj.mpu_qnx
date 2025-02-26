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
/// @file      MFE_FGM_UT.hpp
/// @brief     Helper file for ManifestFrontEnd unit testing
/// @author    Arnaud Riess
//====================================================================================

#ifndef T_MFE_FGM_HPP_
#define T_MFE_FGM_HPP_

namespace exm
{
namespace testing
{

enum class Config
{
    DoNothing = 0,
    EmptyInstall,
    BasicInstall,
    MachineFG,
    ExtraFGs,
    ErrorCases
};

}
} // namespace exm

extern exm::testing::Config MfeConfig;

#endif
