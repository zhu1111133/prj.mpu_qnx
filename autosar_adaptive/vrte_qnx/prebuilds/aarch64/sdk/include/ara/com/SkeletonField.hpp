//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_COM_SKELETON_FIELD_HPP
#define ARA_COM_SKELETON_FIELD_HPP

#include "ara/com/ISkeletonField.hpp"

namespace com
{
namespace service_deployment
{
/** \brief Forward declaration of the SkeletonFactory class */
template<ara::com::NetworkBindingEnum NetworkBinding>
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
 * \brief Main class as a 'frontend' for \see ISkeletonField.
 *
 * The bridge pattern is used to enable access to field methods without a pointer
 * derefence, as required per AR API specification. The class template can be instantiated
 * with Boolean selectors (e.g. HasGetter) to configure which public methods are available.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00115]}
 * @ID{[SWS_CM_EXT_00117]}
 */
template<typename FieldType_T, bool HasGetter = true, bool HasSetter = true, bool HasNotifier = true>
class SkeletonField
{
    // Make the Skeleton Factory & Skeleton a friend class
    
    // clang-format off
    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - skeleton factory implements the factory pattern which allows the creation of multiple skeletons (of their
    //   different types), and the current class is a specialization of the general Skeleton concept, thus it
    //   needs to be able to create different Skeleton instances of different types to work with.
    // - skeleton, as an object's type, is used as different instances in the skeleton factory class, and in order
    //   for the current class to properly operate with the skeletons, also the protected methods of the skeleton
    //   need to be available in this case.
    // clang-format on

    template<ara::com::NetworkBindingEnum NetworkBinding>
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of SkeletonFactory.", true)
    // clang-format on
    friend class ::com::service_deployment::SkeletonFactory;
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Skeleton.", true)
    // clang-format on
    friend class ::com::service_deployment::Skeleton;

private:
    /**
     * \brief Definitions of conditional enablers for the specific method availabilities
     *
     * These helper functions provide a private API to define and check which subfunctions
     * are available under which conditions.
     *
     * \remark These functions need to come first in the class definition, because they need to be available
     * as default template arguments.
     */
    static inline constexpr bool HasAllocate()
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasRegisterGetHandler()
    // clang-format on
    {
        return HasGetter;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasRegisterSetHandler()
    // clang-format on
    {
        return HasSetter;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasUpdate()
    // clang-format on
    {
        return (HasNotifier || HasGetter);
    }

public:
    using FieldType               = FieldType_T;
    using SampleType              = FieldType;
    using ISkeletonFieldUniquePtr = UniquePtr<ISkeletonField<FieldType>>;

    /** \brief Default constructor */
    SkeletonField() = default;

    /** \brief Constructor for taking over concrete implementation of ISkeletonField */
    SkeletonField(ISkeletonFieldUniquePtr&& f_pImpl) : pImpl(std::move(f_pImpl))
    {
    }

    /**
     * \brief Redirection to the field implementation's \see RegisterGetHandler() method
     *
     * \remark This method only exists, if the field is configured with a getter.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasRegisterGetHandler(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> RegisterGetHandler(std::function<ara::core::Future<FieldType>()> getHandler)
    {
        return pImpl->RegisterGetHandler(getHandler);
    }

    /**
     * \brief Redirection to the field implementation's \see RegisterSetHandler() method
     *
     * \remark This method only exists, if the field is configured with a setter.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasRegisterSetHandler(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> RegisterSetHandler(
        std::function<ara::core::Future<FieldType>(const FieldType& value)> setHandler)
    {
        return pImpl->RegisterSetHandler(setHandler);
    }

    /**
     * \brief Redirection to the field implementation's \see Update() method
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasUpdate(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> Update(const FieldType& value)
    {
        return pImpl->Update(value);
    }

protected:
    ISkeletonFieldUniquePtr pImpl{};
};

} // namespace com
} // namespace ara

#endif // ARA_COM_SKELETON_FIELD_HPP
