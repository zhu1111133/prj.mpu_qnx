//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
//
/// @file      SkeletonMethod.hpp
/// @brief     Interface class for skeleton method
/// @copyright Robert Bosch GmbH 2020
/// @author    huy7si
//=============================================================================

#ifndef SKELETON_METHOD_HPP_INCLUDED
#define SKELETON_METHOD_HPP_INCLUDED

#include "ara/com/ISkeletonMethod.hpp"

#include <memory>

namespace com
{
namespace service_deployment
{
/** \brief Forward declaration of the SkeletonFactory class */
template<ara::com::NetworkBindingEnum Binding>
class SkeletonFactory;

/** \brief Forward declaration of the Skeleton class. */
class Skeleton;

} // namespace service_deployment
} // namespace com

namespace ara
{
namespace com
{
/**
 * \brief Class for fireforget method binding on skeleton side, which is also responsible for the lifetime of the
 *underlying objects.
 **/
template<typename... TArgs>
class SkeletonMethodFireForget
{
    // Make the Skeleton Factory & Skeleton a friend class

    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - skeleton factory implements the factory pattern which allows the creation of multiple skeletons (of their
    //   different types), and the current class is a specialization of the general Skeleton concept, thus it
    //   needs to be able to create different Skeleton instances of different types to work with.
    // - skeleton, as an object's type, is used as different instances in the skeleton factory class, and in order
    //   for the current class to properly operate with the skeletons, also the protected methods of the skeleton
    //   need to be available in this case.

    template<NetworkBindingEnum Binding>
    // RULECHECKER_comment(1, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of SkeletonFactory.", true)
    friend class ::com::service_deployment::SkeletonFactory;
    // RULECHECKER_comment(1, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Skeleton.", true)
    friend class ::com::service_deployment::Skeleton;

public:
    /** \brief Default constructor */
    SkeletonMethodFireForget() = default;

    SkeletonMethodFireForget(UniquePtr<ISkeletonMethodFireForget<TArgs...>>&& iPtr) : pImpl(std::move(iPtr))
    {
    }

    /**
     * @brief Redirection to the method implementation's RegisterProcessingFunction() method.
     */
    void RegisterProcessingFunction(std::function<void(const TArgs...)>&& method)
    {
        pImpl->RegisterProcessingFunction(std::move(method));
    }

private:
    UniquePtr<ISkeletonMethodFireForget<TArgs...>> pImpl{};
};

/**
 * \brief Class for method binding on skeleton side, which is also responsible for the lifetime of the underlying objects.
 **/
template<typename MethodOutput_T, typename... TArgs>
class SkeletonMethod
{
    // Make the Skeleton Factory & Skeleton a friend class

    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - skeleton factory implements the factory pattern which allows the creation of multiple skeletons (of their
    //   different types), and the current class is a specialization of the general Skeleton concept, thus it
    //   needs to be able to create different Skeleton instances of different types to work with.
    // - skeleton, as an object's type, is used as different instances in the skeleton factory class, and in order
    //   for the current class to properly operate with the skeletons, also the protected methods of the skeleton
    //   need to be available in this case.

    template<NetworkBindingEnum Binding>
    // RULECHECKER_comment(1, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of SkeletonFactory.", true)
    friend class ::com::service_deployment::SkeletonFactory;
    // RULECHECKER_comment(1, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Skeleton.", true)
    friend class ::com::service_deployment::Skeleton;

public:
    /** \brief Default constructor */
    SkeletonMethod() = default;

    SkeletonMethod(UniquePtr<ISkeletonMethod<MethodOutput_T, TArgs...>>&& iPtr) : pImpl(std::move(iPtr))
    {
    }

    /**
     * @brief   Interface to register a user configured function
     */
    void RegisterProcessingFunction(std::function<ara::core::Future<MethodOutput_T>(const TArgs...)>&& method)
    {
        pImpl->RegisterProcessingFunction(std::move(method));
    }

private:
    UniquePtr<ISkeletonMethod<MethodOutput_T, TArgs...>> pImpl{};
};
} // namespace com
} // namespace ara

#endif // SKELETON_METHOD_HPP_INCLUDED
