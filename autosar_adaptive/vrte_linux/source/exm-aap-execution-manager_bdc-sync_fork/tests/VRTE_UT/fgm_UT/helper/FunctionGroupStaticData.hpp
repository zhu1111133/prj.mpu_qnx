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
 *  \brief     MFE Helper Class for testing purposes (FunctionGroup)
 *  \copyright Robert Bosch GmbH  2017
 *  \author    Christopher Schwager
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _FUNCTIONGROUPSTATICDATA_HPP_INCLUDED
#define _FUNCTIONGROUPSTATICDATA_HPP_INCLUDED

#include <stdint.h>
#include "FunctionStateStaticData.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include <vector>

namespace exm
{
namespace testing
{

/*! \class    FunctionGroupStaticData
 *  \brief    Helper class to hold static data related to a function group
 */
class FunctionGroupStaticData
 {
 public:
    /*! Constructor
     *
     * \param[in]   id              FuncGroupId
     * \param[in]   stateConfig     List of static configs of function group states
     *
     */
     FunctionGroupStaticData(FuncGroupId id, std::vector<FunctionStateStaticData> stateConfig) :
         _id(id), _stateConfig(stateConfig)
     {
         // intentionally left blank
     }

     /*! Get the FuncGroupId associated with this static data instance
      *
      * \return  FuncGroupId
      */
     FuncGroupId GetFuncGroupId() const
     {
         return _id;
     }

     /*! Get the number of configured function group states
      *
      * \return  uint32_t
      */
     uint32_t GetNumberOfStates() const
     {
         return _stateConfig.size();
     }

     /*! Get the FuncGroupStateId of a specific function group state config
      *
      * \return  FuncGroupStateId
      */
     FuncGroupStateId GetStateIdByIndex(uint32_t index) const
     {
         return _stateConfig.at(index).GetFuncGroupStateId();
     }

     /*! Get the pointer to an array of AppInstIds of a specific function group state config
      *
      * \return  FuncGroupId
      */
     const AppInstId * GetAppInstIdsByIndex(uint32_t index) const
     {
         return _stateConfig.at(index).GetAppInstIds();
     }

     /*! Get the number of AppInstIds of a specific function group state config
      *
      * \return  FuncGroupId
      */
     uint32_t GetNumberOfAppInstIdsByIndex(uint32_t index) const
     {
         return _stateConfig.at(index).GetNumberOfAppInstIds();
     }

     /*! Fills up the list with AppInstIds and FuncGroupIds
       *
       * \param[inout]  list
       *
       * \return  void
       */
     void FillupAppToGroupList(std::vector<std::pair<AppInstId, std::vector<FuncGroupId>>> & list) const
     {
         uint32_t i;

         for (const FunctionStateStaticData &element : _stateConfig)
         {
             for (i = 0u; i < element.GetNumberOfAppInstIds(); i++)
             {
                 bool foundApp = false;
                 for (auto& groupListElement : list)
                 {
                     if (groupListElement.first == element.GetAppInstIds()[i])
                     {
                         foundApp = true;
                         bool groupAlreadyReferred = false;
                         for (auto& group : groupListElement.second)
                         {
                             if (group == _id)
                             {
                                 groupAlreadyReferred = true;
                             }
                         }
                         if (false == groupAlreadyReferred)
                         {
                             groupListElement.second.push_back(_id);
                         }
                     }
                 }

                 if (!foundApp)
                 {
                     // a new entry is necessary
                     std::vector<FuncGroupId> groupIds;
                     groupIds.push_back(_id);
                     std::pair<AppInstId, std::vector<FuncGroupId>> newElement (
                             element.GetAppInstIds()[i],
                             groupIds);
                     list.push_back(newElement);
                 }
             }
         }
     }

 private:
     /*! \brief FuncGroupId associated with this static data instance */
     FuncGroupId _id;
     /*! \brief List of FunctionStateStaticData configs */
     std::vector<FunctionStateStaticData> _stateConfig;
 };

}
}

#endif
