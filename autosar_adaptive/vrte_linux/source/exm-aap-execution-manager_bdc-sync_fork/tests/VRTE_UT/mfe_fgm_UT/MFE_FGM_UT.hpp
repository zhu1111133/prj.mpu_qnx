//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        T_MFE.hpp
//!  \brief       test for ManifestFrontEnd class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author      Arnaud Riess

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
} /* all namespaces */

extern exm::testing::Config MfeConfig;

#endif
