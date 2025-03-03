//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PROTOCOL_MESSAGE_HPP
#define PIPC_PROTOCOL_MESSAGE_HPP

#include "pipc/utils/Placeholder.hpp"
#include "pipc/utils/Variadic.hpp"

// #include <iostream>
#include <limits>

namespace pipc
{
namespace protocol
{
/** @brief Empty placeholder. */
using Placeholder = utils::Placeholder;

namespace internal
{
/** @brief Forward declarations for all MsgAlign helplets. */
template<typename T>
constexpr void MsgAlign_(size_t& align);
template<typename TPayload, size_t ILayer, size_t NLayers, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer <= NLayers), void>::type MsgAlign_(size_t& align);
template<typename TPayload, size_t ILayer, size_t NLayers, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayers + 1UL), void>::type MsgAlign_(size_t align);

/**
 * @brief Return the alignment of the message.
 */
template<typename TPayload, size_t NLayer, typename... TLayers>
constexpr size_t MsgAlign()
{
    // HINT: Minimum alignment is 8 due to the PIMP queue's E2E protection
    size_t align = 8UL;
    MsgAlign_<TPayload, 0, NLayer, TLayers...>(align);
    return align;
}
/** @brief Unrolling of the parameter pack. */
template<typename TPayload, size_t ILayer, size_t NLayers, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer <= NLayers), void>::type MsgAlign_(size_t& align)
{
    MsgAlign_<typename TLayer::Header>(align);
    MsgAlign_<TPayload, ILayer + 1UL, NLayers, TLayers...>(align);
}
/** @brief Unrolling of the parameter. */
template<typename TPayload, size_t ILayer, size_t NLayers, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayers + 1UL), void>::type MsgAlign_(size_t align)
{
    MsgAlign_<TPayload>(align);
}
/**
 * @brief Take T and compare its alignment requirements.
 *
 * @remark
 * Empty structs are considered as placeholders and not considered.
 */
template<typename T>
constexpr void MsgAlign_(size_t& align)
{
    align = (align <= alignof(T)) ? alignof(T) : align;
}

/** @brief Forward declarations for all MsgSize helplets. */
template<typename T>
constexpr void MsgSize_(size_t& size);
template<typename TPayload, size_t ILayer, size_t NLayers, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer <= NLayers), void>::type MsgSize_(size_t& size);
template<typename TPayload, size_t ILayer, size_t NLayers, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayers + 1UL), void>::type MsgSize_(size_t& size);

/**
 * @brief Return the size of the message.
 */
template<typename TPayload, size_t NLayer, typename... TLayers>
constexpr size_t MsgSize()
{
    size_t size = 0UL;
    MsgSize_<TPayload, 0, NLayer, TLayers...>(size);
    // Check the total size against the required alignment
    size_t maxAlign = MsgAlign<TPayload, NLayer, TLayers...>();
    size_t padding  = 0UL;
    size_t offset   = (size % maxAlign);
    size_t max{std::numeric_limits<size_t>::max()};
    if (offset != 0UL)
    {
        padding = maxAlign - offset;
    }
    if ((max - padding) >= size)
    {
        return size + padding;
    }
    else
    {
        return max;
    }
}
/** @brief Unrolling of the parameter pack as if adding struct members. */
template<typename TPayload, size_t ILayer, size_t NLayers, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer <= NLayers), void>::type MsgSize_(size_t& size)
{
    MsgSize_<typename TLayer::Header>(size);
    MsgSize_<TPayload, ILayer + 1UL, NLayers, TLayers...>(size);
}
/** @brief Unrolling of the parameter pack as if adding struct members. */
template<typename TPayload, size_t ILayer, size_t NLayers, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayers + 1UL), void>::type MsgSize_(size_t& size)
{
    MsgSize_<TPayload>(size);
}
/**
 * @brief Take T and add it to size as if it were the next struct member.
 *
 * @remark
 * Empty structs are considered as placeholders and not added.
 */
template<typename T>
constexpr void MsgSize_(size_t& size)
{
    if (!std::is_empty<T>::value)
    {
        // We might need to add padding bytes, depending on the previous type
        size_t padding = 0UL;
        size_t offset  = (size % alignof(T));
        if (offset != 0U)
        {
            // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
            // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
            padding = alignof(T) - offset;
        }
        size_t max{std::numeric_limits<size_t>::max()};
        if ((max - sizeof(T) - padding) >= size)
        {
            size += sizeof(T) + padding;
        }
        else
        {
            size = max;
        }
    }
}

/** @brief Forward declarations for all LayerOffset helplets. */
template<typename TPayload, size_t ILayer, size_t NLayer, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer < NLayer), void>::type LayerOffset_(size_t& offset);
template<typename TPayload, size_t ILayer, size_t NLayer, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayer) && (alignof(typename TLayer::Header) != 1U), void>::type
    LayerOffset_(size_t& offset);
template<typename TPayload, size_t ILayer, size_t NLayer, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayer) && (alignof(typename TLayer::Header) == 1U), void>::type
    LayerOffset_(size_t& offset);

/**
 * @brief Return the offset of the N-th layer of the message (N+1 being the
 * payload). */
template<typename TPayload, size_t NLayer, typename... TLayers>
constexpr size_t LayerOffset()
{
    size_t offset = 0UL;
    LayerOffset_<TPayload, 0, NLayer, TLayers...>(offset);
    return offset;
}
/** @brief Unrolling of the layers' headers. */
template<typename TPayload, size_t ILayer, size_t NLayer, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer < NLayer), void>::type LayerOffset_(size_t& offset)
{
    MsgSize_<typename TLayer::Header>(offset);
    LayerOffset_<TPayload, ILayer + 1UL, NLayer, TLayers...>(offset);
}

/** @brief Specialization for the end of parameter pack unrolling when there is padding. */
template<typename TPayload, size_t ILayer, size_t NLayer, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayer) && (alignof(typename TLayer::Header) != 1U), void>::type
    LayerOffset_(size_t& offset)
{
    // Check if we need some final padding
    size_t tmp = offset % alignof(typename TLayer::Header);
    if (tmp != 0UL)
    {
        size_t max{std::numeric_limits<size_t>::max()};
        if ((max - alignof(typename TLayer::Header) - tmp) >= offset)
        {
            // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
            // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
            offset += (alignof(typename TLayer::Header) - tmp);
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
            // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
            offset = max;
        }
    }
}

/** @brief Specialization for the end of parameter pack unrolling when there is no padding. */
template<typename TPayload, size_t ILayer, size_t NLayer, typename TLayer, typename... TLayers>
constexpr typename std::enable_if<(ILayer == NLayer) && (alignof(typename TLayer::Header) == 1U), void>::type
    LayerOffset_(size_t&)
{
}

} // namespace internal

/**
 * @brief A Message with multiple protocol stack headers.
 *
 * The headers are layed out left to right as if they were members of
 * a struct. Empty structs are considered as placeholders and not taken into
 * account.
 * While all layers are mentioned in the message, only their headers up
 * to NLayer are considered for space allocation.
 *
 * @param TPayload   The type of the payload.
 * @param NLayer     Defines the active layer of the message.
 * @param TLayers... A list of all layers.
 *
 */
template<typename TPayload, size_t NLayer, typename... TLayers>
class Message
{
    static_assert(NLayer < sizeof...(TLayers), "NLayer must be within range of the no. of layers.");
    // TODO: static_assert(all types must be trivial)
public:
    /** @brief The type of the N-th header. */
    template<size_t N>
    using Header = typename utils::Variadic::Type<N, TLayers...>::type::Header;

    /** @brief Get a reference to the layer's header. */
    /* RULECHECKER_comment(1, 1, check_member_function_missing_static, "function cannot be static.", false); */
    constexpr Header<NLayer>& header() const
    {
        return getHeader<NLayer>();
    }

    /** @brief Get a reference to the layer's payload when there is padding. */
    template<typename T = TPayload>
    constexpr typename std::enable_if<(alignof(TPayload) != 1U), T>::type& payload() const
    {
        // size_t addr = reinterpret_cast<size_t>(&storage_) +
        //               internal::LayerOffset<TPayload, NLayer + 1, TLayers...>();
        size_t offset = internal::LayerOffset<TPayload, NLayer, TLayers...>();
        // Add the size of the last header and check for final padding
        internal::MsgSize_<typename utils::Variadic::Type<NLayer, TLayers...>::type::Header>(offset);
        size_t tmp = offset % alignof(TPayload);
        if (tmp != 0UL)
        {
            size_t max{std::numeric_limits<size_t>::max()};
            if ((max - (alignof(TPayload) - tmp)) >= offset)
            {
                // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
                // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
                offset += (alignof(TPayload) - tmp);
            }
            else
            {
                // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
                // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
                offset = max;
            }
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The 'storage_' member variable with the type 'std::aligned_storage_t<Size(), internal::MsgAlign< TPayload,
        NLayer, TLayers... >()>' is created with the correct size and the correct memory alignment. The method 'Size()'
        calculates the correct size and the method 'MsgAlign(...)' calculates the correct alignment in the memory. The
        local 'offset' variable contains the size of the header and the corresponding padding for correct alignment of
        the type 'TPayload' in memory. Therefore, the following reinterpret-casts are well defined.
        */
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast_extended below:
         - Required to store the address value of “storage_” in an integer type variable.
         - 'storage_' is created with the correct size and correct memory placement.
        */
        // clang-format off
        /* RULECHECKER_comment(4, 1, check_reinterpret_cast_extended, "Set the address to storage_ in a calculable. See rationale.", true) */
        /* RULECHECKER_comment(3, 1, check_reinterpret_cast, "Access to TPayload is possible here. See rationale.", true) */
        // clang-format on
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] This reinterpret_cast should not cause any problems.
        return *reinterpret_cast<TPayload*>(reinterpret_cast<size_t>(&storage_) + offset);
    }

    /** @brief Get a reference to the layer's payload when there is no padding. */
    template<typename T = TPayload>
    constexpr typename std::enable_if<(alignof(TPayload) == 1U), T>::type& payload() const
    {
        size_t offset = internal::LayerOffset<TPayload, NLayer, TLayers...>();
        // Add the size of the last header and check for final padding
        internal::MsgSize_<typename utils::Variadic::Type<NLayer, TLayers...>::type::Header>(offset);
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The 'storage_' member variable with the type 'std::aligned_storage_t<Size(), internal::MsgAlign< TPayload,
        NLayer, TLayers... >()>' is created with the correct size and the correct memory alignment. The method 'Size()'
        calculates the correct size and the method 'MsgAlign(...)' calculates the correct alignment in the memory. The
        local 'offset' variable contains the size of the header and the corresponding padding for correct alignment of
        the type 'TPayload' in memory. Therefore, the following reinterpret-casts are well defined.
        */
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast_extended below:
         - Required to store the address value of “storage_” in an integer type variable.
         - 'storage_' is created with the correct size and correct memory placement.
        */
        // clang-format off
        /* RULECHECKER_comment(4, 1, check_reinterpret_cast_extended, "Set the address to storage_ in a calculable. See rationale.", true) */
        /* RULECHECKER_comment(3, 1, check_reinterpret_cast, "Access to TPayload is possible here. See rationale.", true) */
        // clang-format on
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] This reinterpret_cast should not cause any problems.
        return *reinterpret_cast<TPayload*>(reinterpret_cast<size_t>(&storage_) + offset);
    }

    /** @brief Equal operator (used mainly for testing). */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline bool operator==(const Message<TPayload, NLayer, TLayers...>& other) const
    {
        // Getting tired of parameter pack unrolling...
        static_assert(NLayer < 4UL, "Extend this function to support more layers.");
        bool same = true;
        same &= checkHeader<0>(other);
        // PIPC_LOG_DEBUG() << "Same 0 : " << same ;
        same &= checkHeader<1>(other);
        // PIPC_LOG_DEBUG() << "Same 1: " << same ;
        same &= checkHeader<2>(other);
        // PIPC_LOG_DEBUG() << "Same 2: " << same ;
        same &= checkHeader<3>(other);
        // PIPC_LOG_DEBUG() << "Same 3: " << same ;
        same &= payload() == other.payload();
        // PIPC_LOG_DEBUG() << "Same payload: " << same ;
        return same;
    }

    /** @brief explicit conversion to a different message. */
    template<typename TOtherPayload, size_t NOtherLayer>
    explicit constexpr operator Message<TOtherPayload, NOtherLayer, TLayers...>&()
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The 'static_assert(NLayer <sizeof...(TLayers),...' ensures that the NOtherLayer does not exceed the number of
        TLayers. This makes a reinterpret_cast possible and does not pose a problem.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "An existing message is converted into a message of a different type. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<Message<TOtherPayload, NOtherLayer, TLayers...>*>(this);
    }

    /** @brief explicit conversion to a different message. */
    template<typename TOtherPayload, size_t NOtherLayer>
    explicit constexpr operator const Message<TOtherPayload, NOtherLayer, TLayers...>&() const
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The 'static_assert(NLayer <sizeof...(TLayers),...' ensures that the NOtherLayer does not exceed the number of
        TLayers. This makes a reinterpret_cast possible and does not pose a problem.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "An existing message is converted into a message of a different type. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<const Message<TOtherPayload, NOtherLayer, TLayers...>*>(this);
    }

    // template<size_t N>
    // friend constexpr Header<N>& Get(Message<TPayload, NLayer, TLayers...>& msg);

    /**
     * @brief Return a reference to the header of the N-th layer.
     */
    template<size_t N>
    constexpr Header<N>& getHeader() const
    {
        static_assert(N < sizeof...(TLayers), "The layer index must exist in the existing layers.");
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast and check_reinterpret_cast_extendedbelow:
        The static_assert prevents that a non-existent layer is selected. The member variable 'storage_' contains
        an aligned storage with the size of the return value of the method Size(). The method Size() returns the
        appropriate size for the type 'MsgSize<TPayload, NLayer, TLayers...>' (all sizes of the layers are also added
        together). In addition, the method 'MsgAlign<TPayload, NLayer, TLayers...>' is used to calculate the correct
        alignment. The first reinterpret_cast is only there to bring the address to storage into a calculable form. The
        appropriate address, including the correct layerOffset for the header<N> is then calculated in addr. The second
        reinterpret_cast should not cause any problems.
        */
        // clang-format off
        /* RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "Set the address to storage_ in a calculable form. See rationale.", true) */
        /* RULECHECKER_comment(2, 3, check_reinterpret_cast, "Interpret the memory at the calculated address addr as header<N>. See rationale.", true) */
        // clang-format on
        size_t addr = reinterpret_cast<size_t>(&storage_) + internal::LayerOffset<TPayload, N, TLayers...>();
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] This reinterpret_cast should not cause any problems.
        return *reinterpret_cast<Header<N>*>(addr);
    }

private:
    /** @brief Check the N-th header for operator==. */
    // clang-format off
    /* RULECHECKER_comment(3, 2, check_member_function_missing_static, "function cannot be static", false); */
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<size_t N>
    inline typename std::enable_if<N <= NLayer, bool>::type checkHeader(const Message& other) const
    {
        return (getHeader<N>() == other.getHeader<N>());
    }

    // clang-format off
    /* RULECHECKER_comment(3, 2, check_member_function_missing_static, "function cannot be static", false); */
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<size_t N>
    inline typename std::enable_if<(N > NLayer), bool>::type checkHeader(const Message&) const
    {
        return true;
    }

    /** @brief To adhere to ISO C++, we use a storage size of 1 if the MsgSize is 0. */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
    static constexpr size_t Size()
    {
        size_t size = internal::MsgSize<TPayload, NLayer, TLayers...>();
        // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable by the value of the template.
        // coverity[autosar_cpp14_m0_1_9_violation] The code is reachable by the value of the template.
        return size ? size : 1U;
    }

    /** @brief The storage for the message. */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    // clang-format on
    std::aligned_storage_t<Size(), internal::MsgAlign<TPayload, NLayer, TLayers...>()> storage_{};
};

/**
 * @brief Getter function for message layers.
 */
// template<size_t N, typename TPayload, size_t NLayer, typename... TLayers>
// constexpr typename Message<TPayload, NLayer, TLayers...>::template Header<N>& Get(
//     Message<TPayload, NLayer, TLayers...>& msg)
// {
//     return msg.template getHeader<N>();
// }

} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_MESSAGE_HPP
