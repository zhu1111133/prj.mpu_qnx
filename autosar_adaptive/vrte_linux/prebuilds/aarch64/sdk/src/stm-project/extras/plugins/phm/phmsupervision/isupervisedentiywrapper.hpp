//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/phm/phmsupervision/isupervisedentiywrapper.hpp
/// @brief     Header of CISupervisedEntityWrapper interface
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef ISUPERVISEDENTIYWRAPPER_HPP_INCLUDED
#define ISUPERVISEDENTIYWRAPPER_HPP_INCLUDED

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
/// @brief: This interface is used to wrap the ara::phm::SupervisedEntity class. We want to map events to instances of
/// SupervisedEntity class. Since the class is a template class templated on Checkpoint enums defined by a
/// SupervisedEntity, its instances cannot be stored in a container. This interface is used instead to manage the
/// instantiation and invoking methods of ara::phm::SupervisedEntity class
class CISupervisedEntityWrapper
{
public:
    /// @brief: This method shall be implemented by the derived class. This method shall invoke ReportCheckpoint(EnumT
    /// checkpoint) method on ara::phm::SupervisedEntity<EnumT> instance
    /// @param[in] f_event: internal event on which checkpoint should be reported
    virtual void reportCheckpoint(uint64_t f_event) = 0;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // ISUPERVISEDENTIYWRAPPER_HPP_INCLUDED
