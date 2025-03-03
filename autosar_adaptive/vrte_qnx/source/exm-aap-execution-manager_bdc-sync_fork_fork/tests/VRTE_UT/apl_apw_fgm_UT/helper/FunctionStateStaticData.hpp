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
/// @file      FunctionStateStaticData.hpp
/// @brief     MFE Helper Class for testing purposes (FunctionState)
/// @author    Christopher Schwager
//====================================================================================

#ifndef _FUNCTIONSTATESTATICDATA_HPP_INCLUDED
#define _FUNCTIONSTATESTATICDATA_HPP_INCLUDED

#include <stdint.h>
#include "utils/FuncGroupStateId.hpp"
#include "utils/AppInstId.hpp"
#include <vector>

namespace exm
{
namespace testing
{

/*! \class    FunctionStateStaticData
 *  \brief    Helper class to hold static data related to a function group state
 */
class FunctionStateStaticData
{
public:
    /*! Constructor
     *
     * \param[in]   id          FuncGroupStateId
     * \param[in]   appInstIds  List of AppInstIds
     *
     */
    FunctionStateStaticData(FuncGroupStateId id, std::vector<AppInstId> appInstIds) : _id(id), _appInstIds(appInstIds)
    {
        // intentionally left blank
    }

    /*! Get the FuncGroupStateId associated with this static data instance
     *
     * \return  FuncGroupStateId
     */
    FuncGroupStateId GetFuncGroupStateId() const
    {
        return _id;
    }

    /*! Get the pointer to an array of AppInstIds associated with this static data instance
     *
     * \return  AppInstId*
     */
    const AppInstId* GetAppInstIds() const
    {
        return &_appInstIds[0];
    }

    /*! Get the number of AppInstIds
     *
     * \return  uint32_t
     */
    uint32_t GetNumberOfAppInstIds() const
    {
        return _appInstIds.size();
    }

private:
    /*! \brief FuncGroupStateId associated with this static data instance */
    FuncGroupStateId _id;
    /*! \brief List of AppInstIds*/
    std::vector<AppInstId> _appInstIds;
};

} // namespace testing
} // namespace exm

#endif
