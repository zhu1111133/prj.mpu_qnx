/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file     typed_interface_serializer_util.h
 *
 * \\authors  This file was generated with VRTE typed interface API Generator.
 *
 * \\brief    Header file for typed interface serializer.
 *
 */

#ifndef TYPED_INTERFACE_SERIALIZER_UTIL_H
#define TYPED_INTERFACE_SERIALIZER_UTIL_H

#include <ara/core/array.h>
#include <ara/core/vector.h>
#include <ara/core/span.h>
#include <cstdint>
#include <cstring>

namespace ara {
namespace diag {
namespace internal {
namespace typed_interface {

class SerializerUtil {
public:
    // T: type to serialize
    template<typename T>
    static bool deserialize(ara::core::Span<const std::uint8_t> receivebuffer, T* objectp, size_t* readbytes) {
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "analyzed with PWI #39534", true);
        uint8_t* ptr = reinterpret_cast<uint8_t*>(objectp);
        if (receivebuffer.size() < sizeof(T)) {
            return false;
        }
        // network byte order / big endian
        if (isLittle()) {
            for (std::size_t i = 0U; i < sizeof(T); ++i) {
                ptr[i] = receivebuffer[(sizeof(T) - i - 1U)];
            }
        } else {
            static_cast<void>(memcpy(objectp, receivebuffer.data(), sizeof(T)));
        }
        *readbytes = sizeof(T);
        return true;
    }

    template<typename T, std::size_t N>
    static bool deserialize(ara::core::Span<const std::uint8_t> receivebuffer, ara::core::Array<T, N>* objectp, size_t* readbytes) {
        std::size_t offset = 0U;
        T dummy;
        if (receivebuffer.size() < computeSerializedSize(&dummy) * N) {
            return false;
        }
        for (auto && value : *objectp) {
            if (!deserialize(receivebuffer.subspan(offset), &value, readbytes)) {
                return false;
            }
            offset += computeSerializedSize(&dummy);
        }
        *readbytes = computeSerializedSize(&dummy) * N;
        return true;
    }

    template<typename T>
    static bool deserialize(ara::core::Span<const std::uint8_t> receivebuffer, ara::core::Vector<T>* objectp, size_t* readbytes) {
        std::size_t offset = 0U;
        T dummy;
        if ((receivebuffer.size()%computeSerializedSize(&dummy)) != 0U) {
            return false;
        }
        objectp->resize(receivebuffer.size()/computeSerializedSize(&dummy));
        for (auto && value : *objectp) {
            if (!deserialize(receivebuffer.subspan(offset), &value, readbytes)) {
                return false;
            }
            offset += computeSerializedSize(&dummy);
        }
        *readbytes = computeSerializedSize(&dummy) * (objectp->size());
        return true;
    }

    template<typename T>
    static size_t computeSerializedSize(const T*) {
        return sizeof(T);
    }

    template<typename T, std::size_t N>
    static size_t computeSerializedSize(const ara::core::Array<T, N>*) {
        static_assert((std::is_integral<T>::value == true) || (std::is_floating_point<T>::value == true), "T is integral or floating point");
        return sizeof(T) * N;
    }

    template<typename T>
    static size_t computeSerializedSize(const ara::core::Vector<T>* vector_p) {
        static_assert((std::is_integral<T>::value == true) || (std::is_floating_point<T>::value == true), "T is integral or floating point");
        return sizeof(T) * (vector_p->size());
    }

    template<typename T>
    static bool serialize(uint8_t* targetbuffer, size_t maxsize, const T* objectp) {
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "analyzed with PWI #39534", true);
        const uint8_t* ptr = reinterpret_cast<const uint8_t*>(objectp);
        if (sizeof(T) > maxsize) {
            return false;
        }
        // network byte order / big endian
        if (isLittle()) {
            for (std::size_t i = 0U; i < sizeof(T); ++i) {
                targetbuffer[i] = ptr[(sizeof(T) - i - 1U)];
            }
        } else {
            static_cast<void>(memcpy(targetbuffer, objectp, sizeof(T)));
        }
        return true;
    }

    template<typename T, std::size_t N>
    static bool serialize(uint8_t* targetbuffer, size_t maxsize, const ara::core::Array<T, N>* objectp) {
        uint8_t* targetbuffer_end = targetbuffer + maxsize;
        T dummy;
        if (computeSerializedSize(&dummy) * N > maxsize) {
            return false;
        }
        for (auto && value : *objectp) {
            if (!serialize(targetbuffer, static_cast<std::size_t>(targetbuffer_end - targetbuffer), &value)) {
                return false;
            }
            targetbuffer += computeSerializedSize(&dummy);
        }
        return true;
    }

    template<typename T>
    static bool serialize(uint8_t* targetbuffer, size_t maxsize, const ara::core::Vector<T>* objectp) {
        uint8_t* targetbuffer_end = targetbuffer + maxsize;
        T dummy;
        if (computeSerializedSize(&dummy) * (objectp->size()) > maxsize) {
            return false;
        }
        for (auto && value : *objectp) {
            if (!serialize(targetbuffer, static_cast<std::size_t>(targetbuffer_end - targetbuffer), &value)) {
                return false;
            }
            targetbuffer += computeSerializedSize(&dummy);
        }
        return true;
    }

    // for bool - deserialized from an uint8_t
    static inline bool deserialize(ara::core::Span<const std::uint8_t> receivebuffer, bool* objectp, size_t* readbytes) {
        if (receivebuffer.size() < 1U) {
            return false;
        }
        if (receivebuffer[0U] == 0U) {
            *objectp = false;
        } else {
            *objectp = true;
        }
        *readbytes = 1U;
        return true;
    }

    // for bool - serialized to an uint8_t
    static inline size_t computeSerializedSize(const bool*) {
        return 1U;
    }

    // for bool - serialized to an uint8_t
    static inline bool serialize(uint8_t* targetbuffer, size_t maxsize, const bool* objectp) {
        if (1U > maxsize) {
            return false;
        }
        if (*objectp) {
            targetbuffer[0] = 1U;
        } else {
            targetbuffer[0] = 0U;
        }
        return true;
    }

    // for bool - serialized to an uint8_t
    static inline bool deserialize(ara::core::Span<const std::uint8_t> receivebuffer, ara::core::Vector<bool>* objectp, size_t* readbytes) {
        bool tmp_value;
        std::size_t offset = 0U;
        // No length check for bool and vector needed.
        // A bool is serialized as one byte and thus length bools are deserialized.
        objectp->resize(receivebuffer.size()/computeSerializedSize(&tmp_value));
        for (auto && value : *objectp) {
            if (!deserialize(receivebuffer.subspan(offset), &tmp_value, readbytes)) {
                return false;
            }
            value = tmp_value;
            offset += computeSerializedSize(&tmp_value);
        }
        *readbytes = computeSerializedSize(&tmp_value) * (objectp->size());
        return true;
    }

    // for bool - serialized to an uint8_t
    static inline bool serialize(uint8_t* targetbuffer, size_t maxsize, const ara::core::Vector<bool>* objectp) {
        uint8_t* targetbuffer_end = targetbuffer + maxsize;
        bool dummy;
        if (computeSerializedSize(&dummy) * (objectp->size()) > maxsize) {
            return false;
        }
        for (auto && value : *objectp) {
            dummy = value;
            if (!serialize(targetbuffer, static_cast<std::size_t>(targetbuffer_end - targetbuffer), &dummy)) {
                return false;
            }
            targetbuffer += computeSerializedSize(&dummy);
        }
        return true;
    }

    static inline bool isLittle() {
        const int val { 0x01 };
        const void* valp = static_cast<const void*>(&val);
        // RULECHECKER_comment(1, 1, check_cast_pointer_void, "analyzed with PWI #39486", true);
        const uint8_t* ptr = static_cast<const uint8_t*>(valp);
        return (*ptr == 0x01U);
    }
};

} // namespace typed_interface_SD
} // namespace internal
} // namespace diag
} // namespace ara

#endif
