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
/// @file      Mock_IFuncGroupNotificator.hpp
/// @brief     Mock for the Interface: FGC <-> FGM FuncGroupNotificator
/// @author    Denis Gurita
//====================================================================================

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
    MOCK_METHOD2(FuncGroupStateChanged, void(const FuncGroupId group, const FuncGroupStateId state));

    /*! Set the state of a function group mock
     *
     * \param[in]   group       Id of the Function Group
     * \param[in]   state       Id of the new Function Group State
     * \param[in]   cause       The cause of failure if any
     *
     */
    MOCK_METHOD3(
            FuncGroupStateChanged,
            void(const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause));
};
} // namespace testing
} // namespace exm

#endif
