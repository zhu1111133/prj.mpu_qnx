/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef APEXT_PER_SERDE_H
#define APEXT_PER_SERDE_H

#include "per_error_domain.h"

#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>


namespace apext
{
namespace per
{

namespace _detail
{

template <class T, template <class...> class U>
struct is_instance_of : std::false_type {};

template <template <class...> class U, class... Vs>
struct is_instance_of<U<Vs...>, U> : std::true_type {};

template <typename T>
struct is_ara_core_span_impl : public std::false_type {};

template <typename T, std::size_t Extent>
struct is_ara_core_span_impl<ara::core::Span<T, Extent>> : public std::true_type {};

template <typename T>
struct is_ara_core_span : public is_ara_core_span_impl<T> {};

}  // namespace _detail

/// @brief Helper type that provides both an object, and the number of bytes it
///        took to deserialize the object's value.
template <class T>
class ByteCountAnd
{
public:
    T object {};
    std::size_t byteCount {};
};

/// @brief Class containing serialization/deserialization functions so that
///        we can partially specialize the template.
template <class T, class = void>
class Serde
{
public:
    /// @brief Returns at least the number of bytes which would be needed to hold a
    ///        serialized 'object'.
    /// @warning The return value may be provided as a best effort estimate, but
    ///          MUST NOT be less than the actual number of bytes required.
    static std::size_t
    Size(const T& object) noexcept;

    /// @brief Returns a value which uniquely identifies the given type.
    /// @warning This value MUST be unique across all implementations which access
    ///          the same KeyValue storages, and it MUST NOT change as long as an
    ///          element of that type is contained in a storage which shall still
    ///          be accessed.
    /// @note Specializations of Serde<T> are not required to make Identity
    ///       constexpr, this is simply a suggestion.
    static std::uint64_t
    Identity() noexcept;

    /// @brief Attempt to serialize an object of type 'T' into bytes.
    /// @details The outputBuffer will always be at least as large as
    ///          'Size(inputObject)'.
    /// @return The number of bytes which were actually required to serialize the
    ///         'inputObject' if serialization succeeded, or an error otherwise.
    static ara::core::Result<std::size_t>
    Serialize(const T& inputObject, ara::core::Span<unsigned char> outputBuffer) noexcept;

    /// @brief Attempt to deserialize bytes into a new object of type 'T' which is
    ///        returned directly.
    /// @return The object of type 'T' and the number of bytes "consumed" from
    ///         the 'inputBuffer' to deserialize its value, or an error otherwise.
    static ara::core::Result<ByteCountAnd<T>>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept;

    /// @brief Attempt to deserialize bytes into an existing object of type 'T'
    ///        which is passed in and modified through an out-parameter reference.
    /// @return The number of bytes "consume" from the 'inputBuffer' to deserialize
    ///         the value, or an error otherwise.
    /// @note This is needed for ar-22-11.
    static ara::core::Result<std::size_t>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer, T& outputObject) noexcept;
};

/// @brief Class which can be specialized for types which are views and not
///        deserializable, to prevent containers of these types from implementing
///        Deserialize.
/// @warning Any specialization must be defined BEFORE it is used, and NOT AFTER.
template <class T, class = void>
struct IsView : std::false_type {};

// any const T is a view
template <class T>
struct IsView<T, std::enable_if_t<std::is_const<T>::value>> : std::true_type {};

// StringView is a view
template <>
struct IsView<ara::core::StringView> : std::true_type {};

// Span<T> is a view
template <class T>
struct IsView<T, std::enable_if_t<_detail::is_ara_core_span<T>::value>> : std::true_type {};

// Vector<T> is a view if T is a view
template <class T>
struct IsView<T, std::enable_if_t<_detail::is_instance_of<T, std::vector>::value &&
                                  IsView<typename T::value_type>::value>> : std::true_type {};

namespace _detail
{

template <class T>
class DeletedDeserialize
{
public:
    static ara::core::Result<ByteCountAnd<T>>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept = delete;

    static ara::core::Result<std::size_t>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer, T& outputObject) noexcept = delete;
};

}  // namespace _detail

}  // namespace per
}  // namespace apext


// we cannot include the following specializations in serde.cpp because they
// instantiate Serde<T> with a T that matches the partial specializations we
// create in serde.cpp. this would result in us declaring a specialization
// after instantiating it, which is IFNDR.
#ifndef APEXT_PER_SERDE_CPP_IMPL

// std::is_enum<T> specializations
namespace apext
{
namespace per
{

/// @brief Specialize serde for enum types.
template <class T>
class Serde<T, std::enable_if_t<std::is_enum<T>::value>>
{
private:
    /// @brief Enums will always be serialized as this integer type.
    using IntT = std::uint64_t;

public:
    /// @brief Returns at least the number of bytes which would be needed to
    ///        hold a serialized 'object'.
    static std::size_t
    Size(const T& object) noexcept
    {
        return Serde<IntT>::Size(static_cast<IntT>(object));
    }

    /// @brief All enums are considered to be the same type. This is detailed
    ///        in defect WI #75796 and is a known limitation.
    static std::uint64_t
    Identity() noexcept
    {
        return 0x2000U;
    }

    /// @brief Attempt to serialize an object of enum type 'T' into bytes.
    static ara::core::Result<std::size_t>
    Serialize(const T& inputObject, ara::core::Span<unsigned char> outputBuffer) noexcept
    {
        auto enumInt = static_cast<IntT>(inputObject);
        return Serde<IntT>::Serialize(enumInt, outputBuffer);
    }

    /// @brief Attempt to deserialize bytes into a new object of enum type 'T'
    ///        which is returned directly.
    static ara::core::Result<ByteCountAnd<T>>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept
    {
        // parse value
        auto byteCountAndIntRes = Serde<IntT>::Deserialize(inputBuffer);
        if (!byteCountAndIntRes.HasValue())
        {
            return ara::core::Result<ByteCountAnd<T>>::FromError(byteCountAndIntRes.Error());
        }
        const auto& byteCountAndInt = byteCountAndIntRes.Value();

        // cast to enum type
        ByteCountAnd<T> ret;
        ret.object = static_cast<T>(byteCountAndInt.object);
        ret.byteCount = byteCountAndInt.byteCount;
        return ret;
    }

    /// @brief Attempt to deserialize bytes into an existing object of enum type 'T'
    ///        which is passed in and modified through an out-parameter reference.
    static ara::core::Result<std::size_t>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer, T& outputObject) noexcept
    {
        IntT i;
        auto res = Serde<IntT>::Deserialize(inputBuffer, i);
        if (res.HasValue())
        {
            outputObject = static_cast<T>(i);
        }
        return res;
    }
};

}  // namespace per
}  // namespace apext


// is_instance_of<T, ara::core::BasicString> specializations (any allocator)
namespace apext
{
namespace per
{

// if this fails, then we need to change is_instance_of check
static_assert(std::is_same<ara::core::String, ara::core::internal::basic_string<char>>::value,
              "ara::core::String must be ara::core::internal::basic_string");
static_assert(std::is_same<ara::core::String, ara::core::BasicString<std::allocator<char>>>::value,
              "ara::core::String must be ara::core::BasicString");

/// @brief Specialize serde for String types with value_type char and traits_type std::char_traits<char>.
template <class T>
class Serde<T, std::enable_if_t<_detail::is_instance_of<T, ara::core::internal::basic_string>::value &&
                                std::is_same<typename T::value_type, char>::value &&
                                std::is_same<typename T::traits_type, std::char_traits<char>>::value>>
{
private:
    /// @brief Type used to hold size of string.
    using SizeT = std::uint64_t;

public:
    /// @brief Returns at least the number of bytes which would be needed to
    ///        hold a serialized 'object'.
    static std::size_t
    Size(const T& object) noexcept
    {
        return Serde<SizeT>::Size({}) + object.size();
    }

    /// @brief All strings are considered to be the same type, even if the
    ///        allocator type differs.
    static std::uint64_t
    Identity() noexcept
    {
        return 0x0008U;
    }

    /// @brief Attempt to serialize an object of string type 'T' into bytes.
    static ara::core::Result<std::size_t>
    Serialize(const T& inputObject, ara::core::Span<unsigned char> outputBuffer) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // check buffer size
        if (outputBuffer.size() < Size(inputObject))
        {
            return Result<std::size_t>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // serialize size prefix
        auto sizeRes = Serde<SizeT>::Serialize(inputObject.size(), outputBuffer);
        // the check can only fail in the serialization, but the size of the size prefix is already
	    // taken into account in the size calculation, so the check is commented out
        
        // if (!sizeRes.HasValue())
        // {
        //     return sizeRes;
        // }
        outputBuffer = outputBuffer.subspan(sizeRes.Value());

        // serialize string
        std::memcpy(outputBuffer.data(), inputObject.data(), inputObject.size());
        return sizeRes.Value() + inputObject.size();
    }

    /// @brief Attempt to deserialize bytes into a new object of string type 'T'
    ///        which is returned directly.
    static ara::core::Result<ByteCountAnd<T>>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // keep track of how much of input buffer we used
        ByteCountAnd<T> ret {};

        // parse size
        auto byteCountAndSizeRes = Serde<SizeT>::Deserialize(inputBuffer);
        if (!byteCountAndSizeRes.HasValue())
        {
            return Result<ByteCountAnd<T>>::FromError(byteCountAndSizeRes.Error());
        }
        const auto& byteCountAndSize = byteCountAndSizeRes.Value();
        ret.byteCount += byteCountAndSize.byteCount;
        const auto size = byteCountAndSize.object;
        inputBuffer = inputBuffer.subspan(byteCountAndSize.byteCount);

        // check buffer size
        if (inputBuffer.size() < size)
        {
            return Result<ByteCountAnd<T>>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // deserialize string
        ret.byteCount += size;
        ret.object.resize(size);
        std::memcpy(&ret.object[0], inputBuffer.data(), size);
        return ret;
    }

    /// @brief Attempt to deserialize bytes into an existing object of string type 'T'
    ///        which is passed in and modified through an out-parameter reference.
    /// @note Overwrites existing data from the start of the output string.
    static ara::core::Result<std::size_t>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer, T& outputObject) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // keep track of how much of input buffer we used
        std::size_t byteCount {};

        // parse size
        SizeT size {};
        auto byteCountRes = Serde<SizeT>::Deserialize(inputBuffer, size);
        if (!byteCountRes.HasValue())
        {
            return byteCountRes;
        }
        byteCount += byteCountRes.Value();
        inputBuffer = inputBuffer.subspan(byteCountRes.Value());

        // check buffer size
        if (inputBuffer.size() < size)
        {
            return Result<std::size_t>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // check capacity before reserve because causing a re-allocation means
        // that both the old and new memory region will be allocated at the same
        // time, stressing the allocator and increasing potential allocation
        // failures
        // use reserve before resize to limit the size of the new allocation if
        // reallocation happens
        if (outputObject.capacity() < size)
        {
            outputObject.reserve(size);
        }

        // only resize if it would grow the string, so that we don't chop off
        // existing user data
        if (outputObject.size() < size)
        {
            outputObject.resize(size);
        }

        // deserialize string
        byteCount += size;
        std::memcpy(&outputObject[0], inputBuffer.data(), size);
        return byteCount;
    }
};

}  // namespace per
}  // namespace apext


// is_instance_of<T, ara::core::Span> specializations (any type or extent)
namespace apext
{
namespace per
{

/// @brief Specialization of Serde<T> for Span types.
template <class T>
class Serde<T, std::enable_if_t<_detail::is_ara_core_span<T>::value>>
{
    // we do not support volatile qualified element types
    static_assert(!std::is_volatile<typename T::element_type>::value, "Span<T>::element_type cannot be volatile qualified");

private:
    /// @brief Type used to hold size of span.
    using SizeT = std::uint64_t;

    /// @brief Span's value_type (already has std::remove_cv_t applied).
    using ValueT = typename T::value_type;

    // span cannot contain vector or span
    static_assert(!_detail::is_instance_of<ValueT, std::vector>::value, "Span<T>::value_type cannot be a Vector");
    static_assert(!_detail::is_ara_core_span<ValueT>::value, "Span<T>::value_type cannot be a Span");

public:
    /// @brief Returns at least the number of bytes which would be needed to
    ///        hold a serialized 'object'.
    static std::size_t
    Size(const T& object) noexcept
    {
        std::size_t size = Serde<SizeT>::Size({});
        for (auto&& elem : object)
        {
            size += Serde<ValueT>::Size(elem);
        }
        return size;
    }

    /// @brief Span<T> is considered to be the same type as Vector<T>.
    static std::uint64_t
    Identity() noexcept
    {
        return 0x0020U | Serde<ValueT>::Identity();
    }

    /// @brief Attempt to serialize an object of span type 'T' into bytes.
    static ara::core::Result<std::size_t>
    Serialize(const T& inputObject, ara::core::Span<unsigned char> outputBuffer) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // keep track of how much of output buffer we used
        std::size_t byteCount {};

        // check buffer size
        if (outputBuffer.size() < Size(inputObject))
        {
            return Result<std::size_t>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // serialize size prefix
        auto sizeRes = Serde<SizeT>::Serialize(inputObject.size(), outputBuffer);
        // the check can only fail in the serialization, but the size of the size prefix is already
        // taken into account in the size calculation, so the check is commented out

        // if (!sizeRes.HasValue())
        // {
        //     return sizeRes;
        // }
        outputBuffer = outputBuffer.subspan(sizeRes.Value());
        byteCount += sizeRes.Value();

        // serialize each element in the span
        for (auto&& element : inputObject)
        {
            auto elemRes = Serde<ValueT>::Serialize(element, outputBuffer);
            if (!elemRes)
            {
                return elemRes;
            }
            outputBuffer = outputBuffer.subspan(elemRes.Value());
            byteCount += elemRes.Value();
        }

        // success
        return byteCount;
    }

    /// @brief Deserialization is not supported for spans.
    static ara::core::Result<ByteCountAnd<T>>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept = delete;

    /// @brief Deserialization is not supported for spans.
    static ara::core::Result<std::size_t>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer, T& outputObject) noexcept = delete;
};

}  // namespace per
}  // namespace apext


// is_instance_of<T, ara::core::Vector> specializations (any type or allocator)
namespace apext
{
namespace per
{

// if this fails, then we need to change is_instance_of check
static_assert(std::is_same<ara::core::Vector<int>, std::vector<int>>::value,
              "ara::core::Vector must be std::vector");

namespace _detail
{

template <class T>
class VectorDeserialize
{
private:
    // copied from Vector's specialization for Serde
    using SizeT = std::uint64_t;
    using ValueT = std::remove_const_t<typename T::value_type>;

public:
    /// @brief Attempt to deserialize bytes into a new object of vector type 'T'
    ///        which is returned directly.
    static ara::core::Result<ByteCountAnd<T>>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // keep track of how much of input buffer we used
        ByteCountAnd<T> ret {};

        // parse size
        auto byteCountAndSizeRes = Serde<SizeT>::Deserialize(inputBuffer);
        if (!byteCountAndSizeRes.HasValue())
        {
            return Result<ByteCountAnd<T>>::FromError(byteCountAndSizeRes.Error());
        }
        const auto& byteCountAndSize = byteCountAndSizeRes.Value();
        ret.byteCount += byteCountAndSize.byteCount;
        const auto size = byteCountAndSize.object;
        inputBuffer = inputBuffer.subspan(byteCountAndSize.byteCount);

        // check buffer size
        if (inputBuffer.size() < size)
        {
            return Result<ByteCountAnd<T>>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // deserialize each element
        ret.object.reserve(size);
        for (SizeT i = 0U; i < size; ++i)
        {
            auto byteCountAndElemRes = Serde<ValueT>::Deserialize(inputBuffer);
            if (!byteCountAndElemRes.HasValue())
            {
                return Result<ByteCountAnd<T>>::FromError(byteCountAndElemRes.Error());
            }
            inputBuffer = inputBuffer.subspan(byteCountAndElemRes.Value().byteCount);
            ret.byteCount += byteCountAndElemRes.Value().byteCount;
            ret.object.emplace_back(std::move_if_noexcept(byteCountAndElemRes).Value().object);
        }

        // success
        return ret;
    }

    /// @brief Attempt to deserialize bytes into an existing object of vector type 'T'
    ///        which is passed in and modified through an out-parameter reference.
    /// @note Overwrites existing data from the start of the output vector.
    static ara::core::Result<std::size_t>
    Deserialize(ara::core::Span<const unsigned char> inputBuffer, T& outputObject) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // keep track of how much of input buffer we used
        std::size_t byteCount {};

        // parse size
        SizeT size {};
        auto byteCountRes = Serde<SizeT>::Deserialize(inputBuffer, size);
        if (!byteCountRes.HasValue())
        {
            return byteCountRes;
        }
        byteCount += byteCountRes.Value();
        inputBuffer = inputBuffer.subspan(byteCountRes.Value());

        // check buffer size
        if (inputBuffer.size() < size)
        {
            return Result<std::size_t>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // check capacity before reserve because causing a re-allocation means
        // that both the old and new memory region will be allocated at the same
        // time, stressing the allocator and increasing potential allocation
        // failures
        // use reserve before resize to limit the size of the new allocation if
        // reallocation happens
        if (outputObject.capacity() < size)
        {
            outputObject.reserve(size);
        }

        // only resize if it would grow the string, so that we don't chop off
        // existing user data
        if (outputObject.size() < size)
        {
            outputObject.resize(size);
        }

        // deserialize each element
        for (SizeT i = 0U; i < size; ++i)
        {
            auto byteCountAndElemRes = Serde<ValueT>::Deserialize(inputBuffer);
            if (!byteCountAndElemRes.HasValue())
            {
                return Result<std::size_t>::FromError(byteCountAndElemRes.Error());
            }
            inputBuffer = inputBuffer.subspan(byteCountAndElemRes.Value().byteCount);
            byteCount += byteCountAndElemRes.Value().byteCount;
            outputObject.emplace_back(std::move_if_noexcept(byteCountAndElemRes).Value().object);
        }

        // success
        return byteCount;
    }
};

}  // namespace _detail

/// @brief Specialization of Serde<T> for Vector types.
template <class T>
class Serde<T, std::enable_if_t<_detail::is_instance_of<T, std::vector>::value>>
    : public std::conditional_t<IsView<typename T::value_type>::value, _detail::DeletedDeserialize<T>, _detail::VectorDeserialize<T>>
{
    // we do not support volatile qualified value types
    static_assert(!std::is_volatile<typename T::value_type>::value, "Vector<T>::value_type cannot be volatile qualified");

private:
    /// @brief Type used to hold size of vector.
    using SizeT = std::uint64_t;

    /// @brief Vector's value_type (remove const so that we can do Serde<ValueT>).
    using ValueT = std::remove_const_t<typename T::value_type>;

    // vector cannot contain vector or span
    static_assert(!_detail::is_instance_of<ValueT, std::vector>::value, "Vector<T>::value_type cannot be a Vector");
    static_assert(!_detail::is_ara_core_span<ValueT>::value, "Vector<T>::value_type cannot be a Span");

public:
    /// @brief Returns at least the number of bytes which would be needed to
    ///        hold a serialized 'object'.
    static std::size_t
    Size(const T& object) noexcept
    {
        std::size_t size = Serde<SizeT>::Size({});
        for (auto&& elem : object)
        {
            size += Serde<ValueT>::Size(elem);
        }
        return size;
    }

    /// @brief All vectors with the same value type are considered to be the
    ///        same type, even if the allocator type differs.
    static std::uint64_t
    Identity() noexcept
    {
        return 0x0020U | Serde<ValueT>::Identity();
    }

    /// @brief Attempt to serialize an object of vector type 'T' into bytes.
    static ara::core::Result<std::size_t>
    Serialize(const T& inputObject, ara::core::Span<unsigned char> outputBuffer) noexcept
    {
        // helper usings
        using ara::core::Result;
        using ara::per::PerErrc;

        // keep track of how much of output buffer we used
        std::size_t byteCount {};

        // check buffer size
        if (outputBuffer.size() < Size(inputObject))
        {
            return Result<std::size_t>::FromError(PerErrc::kExtBufferTooSmall);
        }

        // serialize size prefix
        auto sizeRes = Serde<SizeT>::Serialize(inputObject.size(), outputBuffer);
        // the check can only fail in the serialization, but the size of the size prefix is already
	    // taken into account in the size calculation, so the check is commented out

        // if (!sizeRes.HasValue())
        // {
        //     return sizeRes;
        // }
        outputBuffer = outputBuffer.subspan(sizeRes.Value());
        byteCount += sizeRes.Value();

        // serialize each element in the vector
        for (auto&& element : inputObject)
        {
            auto elemRes = Serde<ValueT>::Serialize(element, outputBuffer);
            if (!elemRes)
            {
                return elemRes;
            }
            outputBuffer = outputBuffer.subspan(elemRes.Value());
            byteCount += elemRes.Value();
        }

        // success
        return byteCount;
    }
};

}  // namespace per
}  // namespace apext


#endif  // APEXT_PER_SERDE_CPP_IMPL

#endif  // APEXT_PER_SERDE_H
