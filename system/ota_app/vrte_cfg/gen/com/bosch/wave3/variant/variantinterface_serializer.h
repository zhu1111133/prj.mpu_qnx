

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
 * \\file  variantinterface_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef COM_BOSCH_WAVE3_VARIANT_VARIANTINTERFACE_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_VARIANT_VARIANTINTERFACE_SERIALIZER_HPP_INCLUDED

#include "com/bosch/wave3/variant/variantinterface_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/SerializeBasicTypes.hpp"
#include "serializer/DeserializeBasicTypes.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>

namespace com {
namespace bosch {
namespace wave3 {
namespace variant {
namespace variantinterface_SD {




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


class Serializer_KeyUpdateEvent : public ::com::serializer::ISerializer<CalibrationUpdate>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_KeyUpdateEvent(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<CalibrationUpdate>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationData* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->module_name, settings_); // STRING
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_name, settings_); // STRING
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_type, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint8, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int8, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint16, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int16, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint32, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int32, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint64, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int64, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_float, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_double, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_string, settings_); // STRING
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationData* objectp)
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const CalibrationData* objectp, uint8_t &lengthFieldSizeOut)
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationData* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->module_name, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->module_name, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->key_name, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_name, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type PsisKeyType
        length = ::com::serializer::computeSerializedSize(objectp->key_type, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_type, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint8_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint8, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint8, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int8_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int8, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int8, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint16_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint16, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint16, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int16_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int16, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int16, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint32_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint32, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint32, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int32_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int32, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int32, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint64_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint64, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint64, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int64_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int64, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int64, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_float_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_float, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_float, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_double_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_double, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_double, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->key_value_string, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_string, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationData* objectp)
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationData* objectp)
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const ara::core::Vector<CalibrationData>* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            /* RULECHECKER_comment(3, 1, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true); */
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length += computeSerializedSize(&((objectp->data())[i]), lengthFieldSize, hasTlvTag);
        }

        return length;
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSize(const ara::core::Vector<CalibrationData>* objectp)
    {
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by computeSerializedSize function of public.
    uint32_t computeSerializedSizeTlv(const ara::core::Vector<CalibrationData>* objectp, uint8_t& lengthFieldSizeOut)
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<CalibrationData>* objectp, const bool hasTlvTag)
    {
        uint32_t total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeVectorLengthField;
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint8_t lengthFieldSize{0U};

        for (uint32_t i = 0U; i < objectp->size(); i++)
        {
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            length = computeSerializedSize(&((objectp->data())[i]), lengthFieldSize, hasTlvTag);
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (total_written + length > maxsize)
            {
                return false;
            }
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!serialize(&targetbuffer[total_written], length, &((objectp->data())[i]), hasTlvTag))
            {
                return false;
            }
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
            total_written += length;
        }

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeVectorLengthField)
        {
            lengthFieldSize = settings_.sizeVectorLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<CalibrationData>* objectp)
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<CalibrationData>* objectp)
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationUpdate* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        length += computeSerializedSize(&(objectp->module)); // VECTOR
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationUpdate* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const CalibrationUpdate* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationUpdate* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        // serialize VECTOR of type CalibrationUpdate_module_vector
        length = computeSerializedSize(&(objectp->module));
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!serialize(&targetbuffer[total_written], length, &(objectp->module)))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationUpdate* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationUpdate* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_KeyUpdateEvent : public ::com::serializer::IDeserializer<CalibrationUpdate>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_KeyUpdateEvent(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<CalibrationUpdate>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationData* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->module_name, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_name, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_type, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint8, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int8, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint16, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int16, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint32, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int32, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint64, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int64, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_float, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_double, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_string, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

private:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationData* objectp, uint32_t& readbytes)
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, CalibrationData* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<CalibrationData>* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        static_cast<void>(lengthFieldSize);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t vectorlength{0U};

        if (settings_.sizeVectorLengthField > length)
        {
            return false;
        }

        ::com::serializer::readLengthField(settings_.sizeVectorLengthField, vectorlength, &receivebuffer, settings_.byteOrder);
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        length -= settings_.sizeVectorLengthField;

        if (vectorlength > length)
        {
            return false;
        }

        uint32_t totalReadFromVector{0U};
        objectp->clear();

        while (totalReadFromVector < vectorlength)
        {
            CalibrationData tempObj;
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
            if (!deserialize(&receivebuffer[totalReadFromVector], vectorlength - totalReadFromVector, &tempObj, subreadbytes))
            {
                return false;
            }
            objectp->push_back(std::move(tempObj));
            totalReadFromVector += subreadbytes;
        }
        readbytes = vectorlength + settings_.sizeVectorLengthField;
        return true;
    }

private:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<CalibrationData>* objectp, uint32_t& readbytes)
    {
        uint8_t lengthFieldSize{0U};
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<CalibrationData>* objectp, uint32_t& readbytes,  uint8_t lengthFieldSize)
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationUpdate* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!deserialize(&receivebuffer[readLength], length - readLength, &(objectp->module), subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationUpdate* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, CalibrationUpdate* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};


class Serializer_PsisProgKey_key_prog_req : public ::com::serializer::ISerializer<CalibrationWriteReq>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_PsisProgKey_key_prog_req(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<CalibrationWriteReq>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationData* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->module_name, settings_); // STRING
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_name, settings_); // STRING
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_type, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint8, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int8, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint16, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int16, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint32, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int32, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_uint64, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_int64, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_float, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_double, settings_); // VECTOR
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_value_string, settings_); // STRING
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationData* objectp)
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const CalibrationData* objectp, uint8_t &lengthFieldSizeOut)
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationData* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->module_name, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->module_name, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->key_name, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_name, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type PsisKeyType
        length = ::com::serializer::computeSerializedSize(objectp->key_type, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_type, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint8_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint8, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint8, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int8_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int8, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int8, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint16_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint16, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint16, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int16_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int16, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int16, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint32_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint32, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint32, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int32_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int32, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int32, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_uint64_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_uint64, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_uint64, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_int64_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_int64, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_int64, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_float_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_float, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_float, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize VECTOR of type CalibrationData_key_value_double_vector
        length = ::com::serializer::computeSerializedSize(objectp->key_value_double, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_double, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->key_value_string, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_value_string, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationData* objectp)
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationData* objectp)
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationWriteReq* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        length += computeSerializedSize(&(objectp->key)); // STRUCTURE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationWriteReq* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const CalibrationWriteReq* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationWriteReq* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        // serialize STRUCTURE of type CalibrationData
        length = computeSerializedSize(&(objectp->key));
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!serialize(&targetbuffer[total_written], length, &(objectp->key)))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationWriteReq* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationWriteReq* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_PsisProgKey_key_prog_req : public ::com::serializer::IDeserializer<CalibrationWriteReq>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_PsisProgKey_key_prog_req(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<CalibrationWriteReq>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationData* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->module_name, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_name, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_type, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint8, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int8, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint16, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int16, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint32, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int32, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_uint64, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_int64, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_float, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_double, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_value_string, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

private:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationData* objectp, uint32_t& readbytes)
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, CalibrationData* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationWriteReq* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!deserialize(&receivebuffer[readLength], length - readLength, &(objectp->key), subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationWriteReq* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, CalibrationWriteReq* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_PsisProgKey_result : public ::com::serializer::ISerializer<CalibrationWriteRes>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Serializer_PsisProgKey_result(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<CalibrationWriteRes>(), settings_(settings)
    {
    }

private:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationWriteRes* objectp, uint8_t& lengthFieldSize, const bool hasTlvTag)
    {
        uint32_t length{0U};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->module_name, settings_); // STRING
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->key_name, settings_); // STRING
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += ::com::serializer::computeSerializedSize(objectp->result, settings_); // TYPE_REFERENCE
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
        lengthFieldSize = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? ::com::serializer::computeSizeOfLengthField(length) : settings_.sizeStructLengthField;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        length += lengthFieldSize;

        return length;
    }

public:
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSize(const CalibrationWriteRes* objectp) override
    {
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};
        return computeSerializedSize(objectp, lengthFieldSize, false);
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] The method is used.
    uint32_t computeSerializedSizeTlv(const CalibrationWriteRes* objectp, uint8_t &lengthFieldSizeOut) override
    {
        return computeSerializedSize(objectp, lengthFieldSizeOut, true);
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationWriteRes* objectp, const bool hasTlvTag)
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length{0U};
        uint32_t total_written{0U};
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        uint8_t lengthFieldSize{0U};

        // Ensure that the buffer has enough space for the struct size that we want to prepend at the end
        // coverity[autosar_cpp14_m3_4_1_violation] The declaration is preferred here for better readability and maintainance.
        // coverity[autosar_cpp14_a0_1_1_violation] The variable is used.
        total_written = (settings_.isDynamicLengthFieldSize && hasTlvTag) ? 0U : settings_.sizeStructLengthField;

        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->module_name, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->module_name, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize STRING of type string
        length = ::com::serializer::computeSerializedSize(objectp->key_name, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->key_name, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;
        // serialize TYPE_REFERENCE of type CalibrationResult
        length = ::com::serializer::computeSerializedSize(objectp->result, settings_);
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + total_written) > maxsize)
        {
            return false;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::serialize(objectp->result, &targetbuffer[total_written], length, settings_))
        {
            return false;
        }
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        total_written += length;

        if (settings_.isDynamicLengthFieldSize && hasTlvTag)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = ::com::serializer::computeSizeOfLengthField(total_written);
            // Check if there is enough space to prepend the length field
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            if (lengthFieldSize + total_written > maxsize)
            {
                return false;
            }

            // Shift the serialized data to make space for the length field
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is managed by std::memmove in this case. No workaround when using C-style pointers.
            std::memmove(targetbuffer + lengthFieldSize, targetbuffer, total_written);
            if(!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }
        else if (0U != settings_.sizeStructLengthField)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
            // Subtract the length field size from total_written before writing
            // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
            total_written -= lengthFieldSize;
            if (!::com::serializer::writeLengthField(lengthFieldSize, total_written, &targetbuffer, settings_.byteOrder))
            {
                return false;
            }
        }

        return true;
    }

public:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationWriteRes* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, false);
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by serialize function of public.
    bool serializeTlv(uint8_t* targetbuffer, uint32_t maxsize, const CalibrationWriteRes* objectp) override
    {
        return serialize(targetbuffer, maxsize, objectp, true);
    }
};

class Deserializer_PsisProgKey_result : public ::com::serializer::IDeserializer<CalibrationWriteRes>
{
private:
    ::com::serializer::SerializerSettings settings_;

public:
    Deserializer_PsisProgKey_result(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<CalibrationWriteRes>(), settings_(settings)
    {
    }

private:
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationWriteRes* objectp, uint32_t& readbytes, uint8_t lengthFieldSize)
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subreadbytes{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t structLength{0U};

        if (0U == lengthFieldSize)
        {
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            lengthFieldSize = settings_.sizeStructLengthField;
        }

        if (lengthFieldSize > length)
        {
            return false;
        }
        // coverity[autosar_cpp14_m0_1_9_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        // coverity[autosar_cpp14_m0_1_2_violation] The else case for no length field not needed: The static length field size must be non-zero for TLV during configuration.
        if (0U != lengthFieldSize)
        {
            ::com::serializer::readLengthField(lengthFieldSize, structLength, &receivebuffer, settings_.byteOrder);
            // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The variable is used.
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] The variable is used.
            length -= lengthFieldSize;
        }
        
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->module_name, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->key_name, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::deserialize(objectp->result, &receivebuffer[readLength], length - readLength, settings_, subreadbytes))
        {
            return false;
        }
        readLength += subreadbytes;
        if (0U != lengthFieldSize)
        {
            /* If there is any additional data at the end of the struct that the receiver does not recognize,
             * the data will be discarded and the deserialize function will return true (SWS_CM_10219).
             * If there is not enough data to deserialize, the deserialize function will return false. */
            if (readLength > structLength)
            {
                return false;
            }
            readbytes = structLength + lengthFieldSize;
        }
        else
        {
            // coverity[autosar_cpp14_m0_1_9_violation] If the length of the field or struct field is 0, this code block will be reached.
            // coverity[autosar_cpp14_m0_1_2_violation] If deserialization happens successfully, this code block will be reached.
            readbytes = readLength;
        }

        return true;
    }

public:
    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CalibrationWriteRes* objectp, uint32_t& readbytes) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, 0U);
    }

    /* RULECHECKER_comment(3, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, we use a serializer with a void sampleType. Refactor in #72627.
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is called by deserialize function of public.
    bool deserializeTlv(const uint8_t* receivebuffer, uint32_t length, CalibrationWriteRes* objectp, uint32_t& readbytes, uint8_t lengthFieldSize) override
    {
        return deserialize(receivebuffer, length, objectp, readbytes, lengthFieldSize);
    }
};

class Serializer_Output_PsisProgKey : public ::com::serializer::ISerializer<OutputPsisProgKey> 
{
private:
    ::com::serializer::SerializerSettings settings_;
    Serializer_PsisProgKey_result arg0s;

public:
    Serializer_Output_PsisProgKey(::com::serializer::SerializerSettings settings) : ::com::serializer::ISerializer<OutputPsisProgKey>(), settings_(settings), arg0s(settings)
    {
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    uint32_t computeSerializedSize(const OutputPsisProgKey* objectp) override
    {
        uint32_t size{0U};
        size += arg0s.computeSerializedSize(&(objectp->result));

        return size;
    }

    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputPsisProgKey* objectp) override
    {
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t length;
        uint32_t total_written{0U};
        length = arg0s.computeSerializedSize(&(objectp->result));
        total_written += length;
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if (total_written > maxsize)
        {
            return false;
        }
        if (!arg0s.serialize(targetbuffer, length, &(objectp->result)))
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

class Deserializer_Output_PsisProgKey : public ::com::serializer::IDeserializer<OutputPsisProgKey>
{
private:
    ::com::serializer::SerializerSettings settings_;
    Deserializer_PsisProgKey_result arg0d;

public:
    Deserializer_Output_PsisProgKey(::com::serializer::SerializerSettings settings) : ::com::serializer::IDeserializer<OutputPsisProgKey>(), settings_(settings), arg0d(settings)
    {
    }

    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to a reference causes a compiler error: "Forming reference to void." This is because for methods that have no return type, a serializer with a void sampleType is used. Refactor in #72627.
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputPsisProgKey* objectp, uint32_t& readbytes) override
    {
        uint32_t readLength{0U};
        // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
        uint32_t subReadBytes{0U};
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!arg0d.deserialize(receivebuffer + readLength, length - readLength, &(objectp->result), subReadBytes))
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


} // namespace variantinterface_SD
} // namespace variant
} // namespace wave3
} // namespace bosch
} // namespace com

#endif // COM_BOSCH_WAVE3_VARIANT_VARIANTINTERFACE_SERIALIZER_HPP_INCLUDED

