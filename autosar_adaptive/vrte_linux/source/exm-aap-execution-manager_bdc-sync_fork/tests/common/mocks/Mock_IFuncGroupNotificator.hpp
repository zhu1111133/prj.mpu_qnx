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
 *  \brief     Interface Mock: FGC <-> FGM FuncGroupNotificator
 *  \copyright Robert Bosch GmbH  2018
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _IMOCKFUNCGROUPNOTIFICATOR_HPP_INCLUDED
#define _IMOCKFUNCGROUPNOTIFICATOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "fgm/IFuncGroupNotificator.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{
namespace testing
{

/*! \class    IFuncGroupNotificator
 *  \brief    Mock class which defines the Interface between the FGC and the FGM
 */
class Mock_IFuncGroupNotificator : public IFuncGroupNotificator
{
public:
    /*! Set the state of a function group mock
     *
     * \param[in]   group       Id of the Function Group
     * \param[in]   state       Id of the new Function Group State
     *
     */
    MOCK_METHOD2(FuncGroupStateChanged, void(
            const FuncGroupId &group,
            const FuncGroupStateId &state));

    /*! Set the state of a function group mock
     *
     * \param[in]   group       Id of the Function Group
     * \param[in]   state       Id of the new Function Group State
     * \param[in]   cause       The cause of failure if any
     *
     */
    MOCK_METHOD3(FuncGroupStateChanged, void(
            const FuncGroupId &group,
            const FuncGroupStateId &state, 
            ::bosch::vrte::exm::StateClientResult& cause));
};
}
}

#endif
