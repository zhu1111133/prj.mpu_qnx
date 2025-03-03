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
 *  \brief     MFE Helper Class for testing purposes (FunctionState)
 *  \copyright Robert Bosch GmbH  2017
 *  \author    Christopher Schwager
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
        FunctionStateStaticData(std::vector<AppInstId> appInstIds) :
            _appInstIds(appInstIds)
        {
            // intentionally left blank
        }

        /*! Get the pointer to an array of AppInstIds associated with this static data instance
         *
         * \return  AppInstId*
         */
        const AppInstId * GetAppInstIds() const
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
        /*! \brief List of AppInstIds*/
        std::vector<AppInstId> _appInstIds;
    };

}
}

#endif
