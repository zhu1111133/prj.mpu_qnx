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
 * \\file  triggerin_custom_reset_request_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef ARA_SM_TRIGGERIN_CUSTOM_RESET_REQUEST_SERIALIZER_HPP_INCLUDED
#define ARA_SM_TRIGGERIN_CUSTOM_RESET_REQUEST_SERIALIZER_HPP_INCLUDED

#include "ara/sm/triggerin_custom_reset_request_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>


#define LENGTH_FIELD_SIZE 4

namespace ara {
namespace sm {
namespace triggerin_custom_reset_request_SD {


#ifndef UNIT_TESTING
static constexpr const uint32_t sizeStringLengthField = 4;
static constexpr const uint32_t sizeArrayLengthField = 4;
static constexpr const uint32_t sizeMapLengthField = 4;
static constexpr const uint32_t sizeVectorLengthField = 4;
static constexpr const uint32_t sizeStructLengthField = 0;

// It is not specified in SWS_CM what is the default value. It is assumed to be 4.
// Also, it is not specified what to do if the sizeOfUnionLengthField is 0
static constexpr const uint32_t sizeUnionLengthField = 4;

// In the SWS_CM it is mentioned that this value can be 0, 1, 2 or 4, but it is not 
// mentioned based on what transformation props setting
// There is also a desyncronization between SWS_CM and SOMEIP protocol. In the SOMEIP 
// protocol the type selector field can have the values 1, 2 or 4.
static constexpr const uint32_t sizeUnionTypeField = 1;
#else
static uint32_t sizeStringLengthField = 4;
static uint32_t sizeArrayLengthField = 4;
static uint32_t sizeVectorLengthField = 4;
static uint32_t sizeMapLengthField = 4;
static uint32_t sizeStructLengthField = 0;
static uint32_t sizeUnionLengthField = 4;
static uint32_t sizeUnionTypeField = 1;
#endif


//Write the length to the length field
inline void writeLengthField(uint32_t sizeLengthField, uint32_t length, uint8_t* targetbuffer)
{
    if(sizeLengthField == 1U)
    {
        static_cast<void>(memcpy(targetbuffer, &length, sizeLengthField));
    }
    else if(sizeLengthField == 2U)
    {
        if(::com::serializer::judgeByteOrder(::com::serializer::bigEndianConfig))
        {
            uint16_t data = ::com::serializer::swap16(static_cast<uint16_t>(length));
            static_cast<void>(memcpy(targetbuffer, &data, sizeLengthField));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, &length, sizeLengthField));
        }
    }
    else
    {
        if(::com::serializer::judgeByteOrder(::com::serializer::bigEndianConfig))
        {
            uint32_t data = ::com::serializer::swap32(length);
            static_cast<void>(memcpy(targetbuffer, &data, sizeLengthField));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, &length, sizeLengthField));
        }
    }
}

//Read the length from the length field
inline void readLengthField(uint32_t sizeLengthField, uint32_t& length, const uint8_t* receivebuffer)
{
    if(sizeLengthField == 1U)
    {
        length = *receivebuffer;
    }
    else if(sizeLengthField == 2U)
    {
        if(::com::serializer::judgeByteOrder(::com::serializer::bigEndianConfig))
        {
            uint16_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, sizeLengthField));
            length = ::com::serializer::swap16(data);
        }
        else
        {
            static_cast<void>(memcpy(&length, receivebuffer, sizeLengthField));
        }
    }
    else
    {
        if(::com::serializer::judgeByteOrder(::com::serializer::bigEndianConfig))
        {
            uint32_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, sizeLengthField));
            length = ::com::serializer::swap32(data);
        }
        else
        {
            static_cast<void>(memcpy(&length, receivebuffer, sizeLengthField));
        }
    }
}

//_____________________________________________________________________________________________________________________
// EVENTS
//
//_____________________________________________________________________________________________________________________
// METHODS
//
//_____________________________________________________________________________________________________________________
// METHODS Output-structures serializer/deserializer
//
//_____________________________________________________________________________
// Fields
//
//_____________________________________
// Serializer for CustomResetRequest

class Serializer_CustomResetRequest : public ::com::serializer::ISerializer<ara::sm::CustomResetRequestDataType>
{
public:
         




//VALUE of type CustomResetRequestType with value type CustomResetRequestType  
    
    uint32_t computeSerializedSize(const CustomResetRequestType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CustomResetRequestType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CustomResetRequestType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CustomResetRequestType));

        if((typeSize + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"CustomResetRequestType"<< std::endl;
        return good;
    }





//VALUE of type uint32_t with value type uint32_t  
    
    uint32_t computeSerializedSize(const uint32_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint32_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint32_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint32_t));

        if((typeSize + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if(::com::serializer::judgeByteOrder(::com::serializer::bigEndianConfig))
        {
            uint32_t convert_object = ::com::serializer::swap32(*(reinterpret_cast<const uint32_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint32_t"<< std::endl;
        return good;
    }

    //STRUCTURE of type ara::sm::CustomResetRequestDataType
    uint32_t computeSerializedSize(const ara::sm::CustomResetRequestDataType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->reset_type));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->reset_deley_time));  //VALUE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::sm::CustomResetRequestDataType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type CustomResetRequestType
        length = computeSerializedSize(&(objectp->reset_type));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"reset_type"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->reset_type))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"reset_type"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->reset_deley_time));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"reset_deley_time"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->reset_deley_time))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"reset_deley_time"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        
        if(sizeStructLengthField > 0U)
        {
            if (total_written > (0xFFFFFFFFUL >> (32U - (sizeStructLengthField * 8U))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed - struct length does not fit in length field"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
			writeLengthField(sizeStructLengthField, total_written, lengthfield);
        }

        return good;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for CustomResetRequest

class Deserializer_CustomResetRequest : public ::com::serializer::IDeserializer<ara::sm::CustomResetRequestDataType>
{
public:
         




//VALUE of type CustomResetRequestType with value type CustomResetRequestType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CustomResetRequestType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CustomResetRequestType));
        
        if(length < typeSize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        //only for debugging std::cout << "DESERIALIZE " << "CustomResetRequestType" << std::endl;
        *readbytes = typeSize;
        return true;
    }




//VALUE of type uint32_t with value type uint32_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint32_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint32_t));
        
        if(length < typeSize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if(::com::serializer::judgeByteOrder(::com::serializer::bigEndianConfig))
        {
            uint32_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap32(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint32_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type ara::sm::CustomResetRequestDataType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::sm::CustomResetRequestDataType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->reset_type), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->reset_deley_time), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "ara::sm::CustomResetRequestDataType" << std::endl;

        if(sizeStructLengthField != 0U)
        {
            // If there is the data that receiver do not know at the end of the struct,
            // the data is discarded and deserialize returns true (SWS_CM_10219).
            // If insufficient data, deserialize returns false.
            if((readlength - sizeStructLengthField) > structLength)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed - received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            *readbytes = sizeStructLengthField + structLength;
        }
        else
        {
            *readbytes = readlength;
        }
        return true;
    }
 
};
//_____________________________________
} // namespace triggerin_custom_reset_request
} // namespace sm
} // namespace ara


#endif //SERVICE_TRIGGERIN_CUSTOM_RESET_REQUEST_SERIALIZER_HPP_INCLUDED
