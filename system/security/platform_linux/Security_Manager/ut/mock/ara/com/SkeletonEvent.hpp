//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      SkeletonEvent.hpp
/// @brief     Front end class for skeleton events
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_SKELETON_EVENT_HPP
#define ARA_COM_SKELETON_EVENT_HPP

#include "ara/com/ISkeletonEvent.hpp"

// namespace com
// {
// namespace service_deployment
// {
// /** \brief Forward declaration of the SkeletonFactory class. */
// template<ara::com::NetworkBindingEnum NetworkBinding>
// class SkeletonFactory;

// /** \brief Forward declaration of the Skeleton class. */
// class Skeleton;

// } // namespace service_deployment
// } // namespace com

namespace ara
{
namespace com
{
/**
 * \brief Front end class for \see ISkeletonEvent.
 *
 * The bridge pattern is used to enable access to event methods without a pointer
 * derefence, as required per AR API specification.
 *
 */
template<typename SampleType_T>
class SkeletonEvent
{
    // Make the Skeleton Factory & Skeleton a friend class
    // template<ara::com::NetworkBindingEnum NetworkBinding>
    // friend class ::com::service_deployment::SkeletonFactory;
    // friend class ::com::service_deployment::Skeleton;

public:
    using SampleType          = SampleType_T;
    using ParentTypeUniquePtr = std::unique_ptr<ISkeletonEvent<SampleType>>;

    /** \brief Default constructor */
    SkeletonEvent() = default;

    /** \brief Constructor for taking over concrete implementation of ISkeletonEvent */
    // SkeletonEvent(ParentTypeUniquePtr&& f_pImpl) : pImpl(std::move(f_pImpl))
    // {
    // }

    /** \brief Redirection to the event implementation's \see Send() method */
    ara::core::Result<void> Send(const SampleType& data)
    {
        return ara::core::Result<void>();
    }

    /** \brief Redirection to the event implementation's \see Send() method */
    ara::core::Result<void> Send(ara::com::SampleAllocateePtr<SampleType> data)
    {
        // return pImpl->Send(std::move(data));
        return ara::core::Result<void>();
    }

    /** \brief Redirection to the event implementation's \see Allocate() method */
    ara::core::Result<ara::com::SampleAllocateePtr<SampleType>> Allocate()
    {
        auto t = ara::com::SampleAllocateePtr<SampleType>(new SampleType());
        return ara::core::Result<ara::com::SampleAllocateePtr<SampleType>>(std::move(t));
    }

protected:
    ParentTypeUniquePtr pImpl;
};

} // namespace com
} // namespace ara

#endif // ARA_COM_SKELETON_EVENT_HPP
