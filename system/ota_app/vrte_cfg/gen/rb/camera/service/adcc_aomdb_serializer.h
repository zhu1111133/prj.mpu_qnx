

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/ 
/**
 * \\file  adcc_aomdb_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef RB_CAMERA_SERVICE_ADCC_AOMDB_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_AOMDB_SERIALIZER_HPP_INCLUDED

#include "rb/camera/service/adcc_aomdb_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

namespace rb {
namespace camera {
namespace service {
namespace adcc_aomdb_SD {




// It is not specified in SWS_CM what is the default value. It is assumed to be 4.
// Also, it is not specified what to do if the sizeOfUnionLengthField is 0

// In the SWS_CM it is mentioned that this value can be 0, 1, 2 or 4, but it is not 
// mentioned based on what transformation props setting
// There is also a desyncronization between SWS_CM and SOMEIP protocol. In the SOMEIP 
// protocol the type selector field can have the values 1, 2 or 4.
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This variable is required when using a parameter of type Variant.", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
static constexpr uint8_t sizeUnionTypeField{1U};
static constexpr ::com::serializer::SerializerSettings someipSettings {
    ::com::serializer::ByteOrder::kBigEndian,
    4U,
    4U,
    4U,
    4U,
    0U,
    4U,
    false};

static constexpr ::com::serializer::SerializerSettings ipcSettings {
    ::com::serializer::ByteOrder::kOpaque,
    4U,
    0U,
    4U,
    4U,
    0U,
    4U,
    false};



class Serializer_GetPackageData_param : public ::com::serializer::ISerializer<Array_DataType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetPackageData_param(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<Array_DataType>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetPackageData_param : public ::com::serializer::IDeserializer<Array_DataType>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetPackageData_param(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<Array_DataType>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_GetPackageData_ret : public ::com::serializer::ISerializer<Array_Data>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_GetPackageData_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<Array_Data>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        return ::com::serializer::computeSerializedSize(*objectp, settings_, lengthFieldSize, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp) override
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<uint8_t>* objectp, uint8_t& lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        return ::com::serializer::serialize(*objectp, targetbuffer, maxsize, settings_, hasTlvTag);
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_GetPackageData_ret : public ::com::serializer::IDeserializer<Array_Data>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_GetPackageData_ret(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<Array_Data>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        return ::com::serializer::deserialize(*objectp, receivebuffer, length, settings_, readbytes);
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes) override
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_GetPackageData : public ::com::serializer::ISerializer<OutputGetPackageData> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_GetPackageData_ret arg0s;

public:
    Serializer_Output_GetPackageData(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputGetPackageData>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputGetPackageData* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->ret));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetPackageData* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->ret));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->ret)))
        {
            return false;
        }
        // Rationale for the Coverity comment below (cpp14_m5_0_15_violation):
        // A potential fix for the pointer arithmetic issue could involve using STL arrays 
        // or vectors alongside their iterator methods. However, since these are not currently 
        // utilized in the code, there are no suitable workarounds for the existing C-style arrays.
        
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
        targetbuffer += length;

        return true;
    }
};

class Deserializer_Output_GetPackageData : public ::com::serializer::IDeserializer<OutputGetPackageData>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_GetPackageData_ret arg0d;

public:
    Deserializer_Output_GetPackageData(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputGetPackageData>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetPackageData* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->ret), subReadBytes))
        {
            return false;
        }
        readLength += subReadBytes;
        // coverity[autosar_cpp14_m0_1_9_violation] If deserialization happens successfully, this code block will be reached.
        // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
        readbytes = readLength;
        return true;
    }
};


} // namespace adcc_aomdb_SD
} // namespace service
} // namespace camera
} // namespace rb

#endif // RB_CAMERA_SERVICE_ADCC_AOMDB_SERIALIZER_HPP_INCLUDED

