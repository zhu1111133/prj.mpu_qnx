//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Mock_AppContainerElement.hpp
 *  \brief     Mock for AppContainerElement
 *  \copyright Robert Bosch GmbH  2019
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef MOCK_MOCK_APPCONTAINERELEMENT_HPP_INCLUDED
#define MOCK_MOCK_APPCONTAINERELEMENT_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppContainer.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_AppContainerElement
 *  \brief    Mock for AppContainerElement
 */
class Mock_AppContainerElement : public utils::AppContainerElement
{
public:
    /// @brief Is this object corresponding to an application ID
    /// @param[in] app_id_ Application Id to match with.
    /// @return  bool
    ///      TRUE :if app_id_ matches to this object
    ///      FALSE :if app_id_ not match
    MOCK_METHOD1(isMatching, bool(const AppInstId app_id_));

    /// @brief Sets this object to an application ID
    /// @param[in] app_id_ Application Id to set.
    MOCK_METHOD1(setAppId, void(const AppInstId app_id_));
};

}
}

#endif
