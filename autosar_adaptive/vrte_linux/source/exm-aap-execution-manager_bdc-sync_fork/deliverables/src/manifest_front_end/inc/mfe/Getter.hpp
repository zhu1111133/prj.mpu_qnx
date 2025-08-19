//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Getter.hpp
/// @brief     Header file for getting the exe and  instance related information form Getter.h file
/// @copyright Robert Bosch GmbH  2017
/// @author

#ifndef _GETTER_HPP_INCLUDED
#define _GETTER_HPP_INCLUDED

#include "ldr/Defs.hpp"
#include "InstancePriv.hpp"

namespace exm
{
namespace mfe
{
/// @class    InstanceGetter
/// @brief    todo
    class InstanceGetter
    {
        public:
            ///< @brief Default constructor
            /// @param[in] table Table that holds all the instances and its attributes in the system and state information
            InstanceGetter(InstancePriv table[]) : inst_table(exm::utils::PtrToArrayRef(table)) {};
            ~InstanceGetter() {};                                           ///< @brief Default Destructor

            /// @brief prevent copy construction
            InstanceGetter(const InstanceGetter &other) = delete;

            /// @brief prevent copy assignment
            InstanceGetter& operator=(const InstanceGetter& other) = delete;

            // rule of five
            InstanceGetter(InstanceGetter&& other) = delete;
            InstanceGetter& operator=(InstanceGetter&& other) = delete;

            /// @    Return the instance id in the Database searched through name
            /// @param  name = Name of an Instance used as key to search instance id.
            /// @return id = Returns valid instance id in success scenarios <BR>
            ///            INVALID_ID = in case of an error
            ldr::id_t id_by_name(const char *name)
            {
                for(ldr::id_t id=0; id< static_cast<int32_t>(MAX_INSTANCES); id++)
                {
                    if(inst_table[id].is_name_matching(name))
                    {
                        return id;
                    }
                }
                return ldr::INVALID_ID ;
            }

            /// @brief  Return Instance object for the specified instance id
            /// @param  iid = Instance id used as key to search instance object
            /// @return InstancePriv* = Returns Instance object in success scenarios <BR>
            ///            nullptr = in case of an error

            InstancePriv* obj_by_id(ldr::id_t iid)
            {
                if( (iid >= 0) && (iid < static_cast<int32_t>(MAX_INSTANCES)) )
                {
                    return &inst_table[iid];
                }
                else
                {
                    return nullptr;
                }
            }

        private:
            InstancePriv (&inst_table)[];                                        ///< @brief Todo
    };
} /* namespace mfe */
} /* namespace exm */
#endif
