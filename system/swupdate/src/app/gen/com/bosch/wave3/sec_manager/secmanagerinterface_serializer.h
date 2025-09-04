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
 * \\file  secmanagerinterface_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_SERIALIZER_HPP_INCLUDED

#include "com/bosch/wave3/sec_manager/secmanagerinterface_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>


#define LENGTH_FIELD_SIZE 4

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {
namespace secmanagerinterface_SD {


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
//_____________________________________
// Serializer for key_id

class Serializer_InjectKey_key_id : public ::com::serializer::ISerializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for key_id

class Deserializer_InjectKey_key_id : public ::com::serializer::IDeserializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for key_payload

class Serializer_InjectKey_key_payload : public ::com::serializer::ISerializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for key_payload

class Deserializer_InjectKey_key_payload : public ::com::serializer::IDeserializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for inject_result

class Serializer_InjectKey_inject_result : public ::com::serializer::ISerializer<KeyInjectionResult>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }




//VALUE of type KeyInjectionReturnCode with value type KeyInjectionReturnCode  
    
    uint32_t computeSerializedSize(const KeyInjectionReturnCode* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionReturnCode* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));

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

        //only for debugging std::cout<< "SERIALIZE"<<"KeyInjectionReturnCode"<< std::endl;
        return good;
    }

    //STRUCTURE of type KeyInjectionResult
    uint32_t computeSerializedSize(const KeyInjectionResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->key_id));  //VALUE
        length = length + computeSerializedSize(&(objectp->inject_status));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VALUE of type uint8_t
        length = computeSerializedSize(&(objectp->key_id));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"key_id"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->key_id))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"key_id"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type KeyInjectionReturnCode
        length = computeSerializedSize(&(objectp->inject_status));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"inject_status"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->inject_status))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"inject_status"<<good<<std::endl;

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
// Deserializer for inject_result

class Deserializer_InjectKey_inject_result : public ::com::serializer::IDeserializer<KeyInjectionResult>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }



//VALUE of type KeyInjectionReturnCode with value type KeyInjectionReturnCode  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionReturnCode* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "KeyInjectionReturnCode" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type KeyInjectionResult
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->key_id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->inject_status), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "KeyInjectionResult" << std::endl;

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
//_____________________________________
// Serializer for key_id

class Serializer_GetKeyInjectResult_key_id : public ::com::serializer::ISerializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for key_id

class Deserializer_GetKeyInjectResult_key_id : public ::com::serializer::IDeserializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for storage_location

class Serializer_GetKeyInjectResult_storage_location : public ::com::serializer::ISerializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for storage_location

class Deserializer_GetKeyInjectResult_storage_location : public ::com::serializer::IDeserializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for inject_result

class Serializer_GetKeyInjectResult_inject_result : public ::com::serializer::ISerializer<KeyInjectionResult>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }




//VALUE of type KeyInjectionReturnCode with value type KeyInjectionReturnCode  
    
    uint32_t computeSerializedSize(const KeyInjectionReturnCode* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionReturnCode* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));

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

        //only for debugging std::cout<< "SERIALIZE"<<"KeyInjectionReturnCode"<< std::endl;
        return good;
    }

    //STRUCTURE of type KeyInjectionResult
    uint32_t computeSerializedSize(const KeyInjectionResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->key_id));  //VALUE
        length = length + computeSerializedSize(&(objectp->inject_status));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionResult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VALUE of type uint8_t
        length = computeSerializedSize(&(objectp->key_id));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"key_id"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->key_id))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"key_id"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type KeyInjectionReturnCode
        length = computeSerializedSize(&(objectp->inject_status));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"inject_status"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->inject_status))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"inject_status"<<good<<std::endl;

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
// Deserializer for inject_result

class Deserializer_GetKeyInjectResult_inject_result : public ::com::serializer::IDeserializer<KeyInjectionResult>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }



//VALUE of type KeyInjectionReturnCode with value type KeyInjectionReturnCode  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionReturnCode* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "KeyInjectionReturnCode" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type KeyInjectionResult
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->key_id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->inject_status), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "KeyInjectionResult" << std::endl;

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
//_____________________________________
// Serializer for keylist

class Serializer_GetALLKeyInjectResult_keylist : public ::com::serializer::ISerializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for keylist

class Deserializer_GetALLKeyInjectResult_keylist : public ::com::serializer::IDeserializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for keystatus

class Serializer_GetALLKeyInjectResult_keystatus : public ::com::serializer::ISerializer<vector_KeyInjectionReturnCode_t>
{
public:
         




//VALUE of type KeyInjectionReturnCode with value type KeyInjectionReturnCode  
    
    uint32_t computeSerializedSize(const KeyInjectionReturnCode* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const KeyInjectionReturnCode* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));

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

        //only for debugging std::cout<< "SERIALIZE"<<"KeyInjectionReturnCode"<< std::endl;
        return good;
    }

    //VECTOR with template type KeyInjectionReturnCode of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<KeyInjectionReturnCode>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size 
        length += sizeVectorLengthField;

		for(uint32_t i=0U; i<(objectp->size()); i++){
				length += computeSerializedSize(&((objectp->data())[i]));
		}
        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<KeyInjectionReturnCode>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        //TODO: Warning the following line only works for (little endian or 4 byte values) and (the endianess of the machine has to match the one on the network)

        total_written += sizeVectorLengthField;

        for(uint32_t i=0U; i<(objectp->size()); i++){
            length = computeSerializedSize(&((objectp->data())[i]));
			if((total_written + length) > maxsize)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"vector_KeyInjectionReturnCode_t"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"vector_KeyInjectionReturnCode_t"<<good<<std::endl;
            total_written += length;
        }
        
        // substract length field's size from length
        total_written -= sizeVectorLengthField;


        if (total_written > (0xFFFFFFFFUL >> (32U - (sizeVectorLengthField * 8U))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Length field size too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        else
        {
            writeLengthField(sizeVectorLengthField, total_written, targetbuffer);
        }
       
        
        return good;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for keystatus

class Deserializer_GetALLKeyInjectResult_keystatus : public ::com::serializer::IDeserializer<vector_KeyInjectionReturnCode_t>
{
public:
         




//VALUE of type KeyInjectionReturnCode with value type KeyInjectionReturnCode  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, KeyInjectionReturnCode* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(KeyInjectionReturnCode));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "KeyInjectionReturnCode" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type KeyInjectionReturnCode of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<KeyInjectionReturnCode>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        if(length < vectorlength + sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Vector size expected is larger than buffer length"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        uint32_t totalReadFromVector = 0U;
        objectp->clear();
        
        while(totalReadFromVector < vectorlength)
        {
            KeyInjectionReturnCode tempObj;
            if(!deserialize(&receivebuffer[readlength], length - readlength, &tempObj, &subreadbytes))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            objectp->push_back(std::move(tempObj));
            readlength += subreadbytes;
            totalReadFromVector += subreadbytes;
        }
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "KeyInjectionReturnCode" << std::endl;
        
        if(vectorlength != totalReadFromVector)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Number bytes read from buffer differs from vector length"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        *readbytes = readlength;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for seed_len

class Serializer_GetSeed_seed_len : public ::com::serializer::ISerializer<uint32_t>
{
public:
         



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

 
};
//_____________________________________
//_____________________________________
// Deserializer for seed_len

class Deserializer_GetSeed_seed_len : public ::com::serializer::IDeserializer<uint32_t>
{
public:
         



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
 
};
//_____________________________________
//_____________________________________
// Serializer for seed_result

class Serializer_GetSeed_seed_result : public ::com::serializer::ISerializer<getseedresult>
{
public:
         







//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }



//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

    //STRUCTURE of type getseedresult
    uint32_t computeSerializedSize(const getseedresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->seed_str));  //VECTOR
        length = length + computeSerializedSize(&(objectp->result));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VECTOR of type getseedresult_seed_str_vector
        length = computeSerializedSize(&(objectp->seed_str));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"seed_str"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->seed_str))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"seed_str"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type crypresult
        length = computeSerializedSize(&(objectp->result));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<good<<std::endl;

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
// Deserializer for seed_result

class Deserializer_GetSeed_seed_result : public ::com::serializer::IDeserializer<getseedresult>
{
public:
         







//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }



//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type getseedresult
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->seed_str), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "getseedresult" << std::endl;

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
//_____________________________________
// Serializer for sec_acc_req

class Serializer_SecAccVerify_sec_acc_req : public ::com::serializer::ISerializer<secaccverifyrequest>
{
public:
         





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







//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }
    //STRUCTURE of type secaccverifyrequest
    uint32_t computeSerializedSize(const secaccverifyrequest* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->sec_level));  //VALUE
        length = length + computeSerializedSize(&(objectp->cmac_str));  //VECTOR
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const secaccverifyrequest* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->sec_level));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"sec_level"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->sec_level))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"sec_level"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VECTOR of type secaccverifyrequest_cmac_str_vector
        length = computeSerializedSize(&(objectp->cmac_str));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"cmac_str"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->cmac_str))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"cmac_str"<<good<<std::endl;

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
// Deserializer for sec_acc_req

class Deserializer_SecAccVerify_sec_acc_req : public ::com::serializer::IDeserializer<secaccverifyrequest>
{
public:
         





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






//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }
    //STRUCTURE of type secaccverifyrequest
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, secaccverifyrequest* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->sec_level), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->cmac_str), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "secaccverifyrequest" << std::endl;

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
//_____________________________________
// Serializer for sec_acc_ver_result

class Serializer_SecAccVerify_sec_acc_ver_result : public ::com::serializer::ISerializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for sec_acc_ver_result

class Deserializer_SecAccVerify_sec_acc_ver_result : public ::com::serializer::IDeserializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for hash_req

class Serializer_GetHash_hash_req : public ::com::serializer::ISerializer<gethashrequest>
{
public:
         




//VALUE of type hashalgorithm with value type hashalgorithm  
    
    uint32_t computeSerializedSize(const hashalgorithm* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(hashalgorithm));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const hashalgorithm* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(hashalgorithm));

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

        //only for debugging std::cout<< "SERIALIZE"<<"hashalgorithm"<< std::endl;
        return good;
    }





//STRING of type string  
    
    uint32_t computeSerializedSize(const string* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //string length field size 
        length += sizeStringLengthField;
        
        length += 3U; //utf-8 BOM (2/4 for other coding types)        
        //data length
        length = length + static_cast<uint32_t>(objectp->size()) + 1U; //terminating 0-byte added (check for other coding types)

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const string* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;

        length = static_cast<uint32_t>(objectp->size()) + 1U; //this length will later be used, thus compare it with the available buffer-size, terminating 0-byte added
        //utf-8:
        uint32_t bomsize = 3U;        
        length += bomsize; //bomsize is included in the length
        if((length + sizeStringLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed - targetbuffer is not large enough"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (length > (0xFFFFFFFFUL >> (32U - (sizeStringLengthField * 8U))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed - size of string does not fit in lengthField"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        writeLengthField(sizeStringLengthField, length, targetbuffer);
        targetbuffer += sizeStringLengthField;
        total_written += sizeStringLengthField;
        
        //utf-8 BOM
        *targetbuffer = 239U;
        targetbuffer = &targetbuffer[1];
        total_written++;
        *targetbuffer = 187U;
        targetbuffer = &targetbuffer[1];
        total_written++;
        *targetbuffer = 191U;
        targetbuffer = &targetbuffer[1];
        total_written++;
        
        static_cast<void>(memcpy(targetbuffer, objectp->data(), (length - bomsize)));
        targetbuffer += (length - bomsize);
        total_written += (length - bomsize);

        //only for debugging std::cout<< "SERIALIZE "<<"string"<< std::endl;
        return good;
    }

    //STRUCTURE of type gethashrequest
    uint32_t computeSerializedSize(const gethashrequest* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->hash_alg));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->file_path));  //STRING
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashrequest* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type hashalgorithm
        length = computeSerializedSize(&(objectp->hash_alg));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hash_alg"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->hash_alg))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hash_alg"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->file_path));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"file_path"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->file_path))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"file_path"<<good<<std::endl;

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
// Deserializer for hash_req

class Deserializer_GetHash_hash_req : public ::com::serializer::IDeserializer<gethashrequest>
{
public:
         




//VALUE of type hashalgorithm with value type hashalgorithm  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, hashalgorithm* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(hashalgorithm));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "hashalgorithm" << std::endl;
        *readbytes = typeSize;
        return true;
    }




//STRING of type string  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, string* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        //utf-8:
        uint32_t bomsize = 3U;        
        if(length < (sizeStringLengthField + bomsize + 1U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t stringlength = 0U;
        readLengthField(sizeStringLengthField, stringlength, receivebuffer);
        readlength += sizeStringLengthField;
        
        //check utf-8 BOM:
        if((receivebuffer[readlength] != 239U)||(receivebuffer[readlength + 1U] != 187U)||(receivebuffer[readlength + 2U] != 191U))
        {
            std::cout << "utf-8 BOM wrong.\n";
            return false;
        }
        
        readlength += bomsize;
        stringlength -= bomsize; //bomsize is included in the length
        
        //Check if string-length fits into buffer:
        if(length < (readlength + stringlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        //check null-termination utf-8 (encoding-specific, one or two null-characters needed)
        if((receivebuffer[stringlength + readlength - 1U]) != 0U)
        {
            std::cout << "Received string not properly terminated.\n";
            return false;
        }
        
        //We already know that there is a null-termination within buffer size string might be shorter if there is an earlier \0
        static_cast<void>(objectp->assign(static_cast<const char*>(static_cast<const void*>(&receivebuffer[readlength]))));
        readlength += stringlength;
        
        //only for debugging std::cout << "DESERIALIZE " << "string" << std::endl;
        *readbytes = readlength;
        return true;
    }
    //STRUCTURE of type gethashrequest
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashrequest* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->hash_alg), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->file_path), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "gethashrequest" << std::endl;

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
//_____________________________________
// Serializer for hash_result

class Serializer_GetHash_hash_result : public ::com::serializer::ISerializer<gethashresult>
{
public:
         







//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }



//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

    //STRUCTURE of type gethashresult
    uint32_t computeSerializedSize(const gethashresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->hash_str));  //VECTOR
        length = length + computeSerializedSize(&(objectp->result));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const gethashresult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VECTOR of type gethashresult_hash_str_vector
        length = computeSerializedSize(&(objectp->hash_str));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hash_str"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->hash_str))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hash_str"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type crypresult
        length = computeSerializedSize(&(objectp->result));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<good<<std::endl;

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
// Deserializer for hash_result

class Deserializer_GetHash_hash_result : public ::com::serializer::IDeserializer<gethashresult>
{
public:
         







//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }



//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type gethashresult
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, gethashresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->hash_str), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "gethashresult" << std::endl;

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
//_____________________________________
// Serializer for rsa_ver_req

class Serializer_RsaVerify_rsa_ver_req : public ::com::serializer::ISerializer<rsaverifyrequest>
{
public:
         




//VALUE of type rsa_public_key_list with value type rsa_public_key_list  
    
    uint32_t computeSerializedSize(const rsa_public_key_list* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(rsa_public_key_list));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsa_public_key_list* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(rsa_public_key_list));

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

        //only for debugging std::cout<< "SERIALIZE"<<"rsa_public_key_list"<< std::endl;
        return good;
    }




//VALUE of type rsaalrorithm with value type rsaalrorithm  
    
    uint32_t computeSerializedSize(const rsaalrorithm* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(rsaalrorithm));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsaalrorithm* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(rsaalrorithm));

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

        //only for debugging std::cout<< "SERIALIZE"<<"rsaalrorithm"<< std::endl;
        return good;
    }







//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }






//VALUE of type uint8_t with value type uint8_t  

    //VECTOR with template type uint8_t of category VALUE
    //STRUCTURE of type rsaverifyrequest
    uint32_t computeSerializedSize(const rsaverifyrequest* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->key_id));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->sig_alg));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->hash_str));  //VECTOR
        length = length + computeSerializedSize(&(objectp->sig_str));  //VECTOR
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const rsaverifyrequest* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type rsa_public_key_list
        length = computeSerializedSize(&(objectp->key_id));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"key_id"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->key_id))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"key_id"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type rsaalrorithm
        length = computeSerializedSize(&(objectp->sig_alg));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"sig_alg"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->sig_alg))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"sig_alg"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VECTOR of type rsaverifyrequest_hash_str_vector
        length = computeSerializedSize(&(objectp->hash_str));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hash_str"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->hash_str))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hash_str"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VECTOR of type rsaverifyrequest_sig_str_vector
        length = computeSerializedSize(&(objectp->sig_str));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"sig_str"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->sig_str))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"sig_str"<<good<<std::endl;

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
// Deserializer for rsa_ver_req

class Deserializer_RsaVerify_rsa_ver_req : public ::com::serializer::IDeserializer<rsaverifyrequest>
{
public:
         




//VALUE of type rsa_public_key_list with value type rsa_public_key_list  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, rsa_public_key_list* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(rsa_public_key_list));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "rsa_public_key_list" << std::endl;
        *readbytes = typeSize;
        return true;
    }



//VALUE of type rsaalrorithm with value type rsaalrorithm  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, rsaalrorithm* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(rsaalrorithm));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "rsaalrorithm" << std::endl;
        *readbytes = typeSize;
        return true;
    }






//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }






//VALUE of type uint8_t with value type uint8_t  
    //VECTOR with template type uint8_t of category VALUE
    //STRUCTURE of type rsaverifyrequest
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, rsaverifyrequest* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->key_id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->sig_alg), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->hash_str), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->sig_str), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "rsaverifyrequest" << std::endl;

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
//_____________________________________
// Serializer for rsa_ver_result

class Serializer_RsaVerify_rsa_ver_result : public ::com::serializer::ISerializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for rsa_ver_result

class Deserializer_RsaVerify_rsa_ver_result : public ::com::serializer::IDeserializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for current_lifecycle_state

class Serializer_GetLifecycle_current_lifecycle_state : public ::com::serializer::ISerializer<LifecycleState>
{
public:
         


//VALUE of type LifecycleState with value type LifecycleState  
    
    uint32_t computeSerializedSize(const LifecycleState* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(LifecycleState));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const LifecycleState* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(LifecycleState));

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

        //only for debugging std::cout<< "SERIALIZE"<<"LifecycleState"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for current_lifecycle_state

class Deserializer_GetLifecycle_current_lifecycle_state : public ::com::serializer::IDeserializer<LifecycleState>
{
public:
         


//VALUE of type LifecycleState with value type LifecycleState  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, LifecycleState* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(LifecycleState));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "LifecycleState" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for current_signature_key_type

class Serializer_GetSignatureKeyType_current_signature_key_type : public ::com::serializer::ISerializer<SignatureKeyType>
{
public:
         


//VALUE of type SignatureKeyType with value type SignatureKeyType  
    
    uint32_t computeSerializedSize(const SignatureKeyType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SignatureKeyType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SignatureKeyType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SignatureKeyType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SignatureKeyType"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for current_signature_key_type

class Deserializer_GetSignatureKeyType_current_signature_key_type : public ::com::serializer::IDeserializer<SignatureKeyType>
{
public:
         


//VALUE of type SignatureKeyType with value type SignatureKeyType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SignatureKeyType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SignatureKeyType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SignatureKeyType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for set_lifecycle_req

class Serializer_SetLifecycle_set_lifecycle_req : public ::com::serializer::ISerializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for set_lifecycle_req

class Deserializer_SetLifecycle_set_lifecycle_req : public ::com::serializer::IDeserializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for set_lifecycle_result

class Serializer_SetLifecycle_set_lifecycle_result : public ::com::serializer::ISerializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for set_lifecycle_result

class Deserializer_SetLifecycle_set_lifecycle_result : public ::com::serializer::IDeserializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for challenge_result

class Serializer_GetRBChallenge_challenge_result : public ::com::serializer::ISerializer<getseedresult>
{
public:
         







//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }



//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

    //STRUCTURE of type getseedresult
    uint32_t computeSerializedSize(const getseedresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->seed_str));  //VECTOR
        length = length + computeSerializedSize(&(objectp->result));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const getseedresult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VECTOR of type getseedresult_seed_str_vector
        length = computeSerializedSize(&(objectp->seed_str));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"seed_str"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->seed_str))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"seed_str"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type crypresult
        length = computeSerializedSize(&(objectp->result));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<good<<std::endl;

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
// Deserializer for challenge_result

class Deserializer_GetRBChallenge_challenge_result : public ::com::serializer::IDeserializer<getseedresult>
{
public:
         







//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }



//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type getseedresult
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, getseedresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->seed_str), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "getseedresult" << std::endl;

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
//_____________________________________
// Serializer for rb_response

class Serializer_VerifyRBResponse_rb_response : public ::com::serializer::ISerializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //vector length field size
        length += sizeVectorLengthField;
        
        //data size is number of elements of the vector (uint8_t has a size of 1)
        length += static_cast<uint32_t>(objectp->size());

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<uint8_t>* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        if(sizeVectorLengthField > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
		
        length = static_cast<uint32_t>(objectp->size());
        writeLengthField(sizeVectorLengthField, length, targetbuffer);
        targetbuffer += sizeVectorLengthField; 
        total_written += sizeVectorLengthField;
        
        if((total_written + objectp->size()) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(targetbuffer, objectp->data(), objectp->size()));
        
        return good;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for rb_response

class Deserializer_VerifyRBResponse_rb_response : public ::com::serializer::IDeserializer<vector_uint8_t>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type uint8_t of category VALUE
    //Serializer fast path in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<uint8_t>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        
        if(length < sizeVectorLengthField)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        uint32_t vectorlength = 0U;
        readLengthField(sizeVectorLengthField, vectorlength, receivebuffer);
        readlength += sizeVectorLengthField;
        
        objectp->resize(vectorlength);
        if(length < (readlength + vectorlength))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        static_cast<void>(memcpy(objectp->data(), &receivebuffer[readlength], vectorlength));
        readlength += vectorlength;
        
        *readbytes = readlength;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for result

class Serializer_VerifyRBResponse_result : public ::com::serializer::ISerializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_VerifyRBResponse_result : public ::com::serializer::IDeserializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for flag

class Serializer_SetSecureFlag_flag : public ::com::serializer::ISerializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for flag

class Deserializer_SetSecureFlag_flag : public ::com::serializer::IDeserializer<uint8_t>
{
public:
         



//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for result

class Serializer_SetSecureFlag_result : public ::com::serializer::ISerializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetSecureFlag_result : public ::com::serializer::IDeserializer<crypresult>
{
public:
         


//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for result

class Serializer_GetSecureFlag_result : public ::com::serializer::ISerializer<SecureFlagResult>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  
    
    uint32_t computeSerializedSize(const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint8_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint8_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint8_t"<< std::endl;
        return good;
    }




//VALUE of type crypresult with value type crypresult  
    
    uint32_t computeSerializedSize(const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(crypresult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const crypresult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"crypresult"<< std::endl;
        return good;
    }

    //STRUCTURE of type SecureFlagResult
    uint32_t computeSerializedSize(const SecureFlagResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->flag));  //VALUE
        length = length + computeSerializedSize(&(objectp->result));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SecureFlagResult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VALUE of type uint8_t
        length = computeSerializedSize(&(objectp->flag));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"flag"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->flag))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"flag"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type crypresult
        length = computeSerializedSize(&(objectp->result));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"result"<<good<<std::endl;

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
// Deserializer for result

class Deserializer_GetSecureFlag_result : public ::com::serializer::IDeserializer<SecureFlagResult>
{
public:
         





//VALUE of type uint8_t with value type uint8_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint8_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint8_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint8_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }



//VALUE of type crypresult with value type crypresult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, crypresult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(crypresult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "crypresult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type SecureFlagResult
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SecureFlagResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->flag), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SecureFlagResult" << std::endl;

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
//_____________________________________________________________________________________________________________________
// METHODS Output-structures serializer/deserializer
//
/** Output structure Serializer/Deserializer for InjectKey (structure called OutputInjectKey) **/
class Serializer_Output_InjectKey : public ::com::serializer::ISerializer<OutputInjectKey>{
//Argument-Serializer classes as member-variables:
    Serializer_InjectKey_inject_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputInjectKey* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->inject_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputInjectKey* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->inject_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->inject_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputInjectKey" << std::endl;

        return true;
    }
};

class Deserializer_Output_InjectKey : public ::com::serializer::IDeserializer<OutputInjectKey>{
//Argument-Deserializer classes as member-variables:
    Deserializer_InjectKey_inject_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputInjectKey* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->inject_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputInjectKey" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetKeyInjectResult (structure called OutputGetKeyInjectResult) **/
class Serializer_Output_GetKeyInjectResult : public ::com::serializer::ISerializer<OutputGetKeyInjectResult>{
//Argument-Serializer classes as member-variables:
    Serializer_GetKeyInjectResult_inject_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetKeyInjectResult* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->inject_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetKeyInjectResult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->inject_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->inject_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetKeyInjectResult" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetKeyInjectResult : public ::com::serializer::IDeserializer<OutputGetKeyInjectResult>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetKeyInjectResult_inject_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetKeyInjectResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->inject_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetKeyInjectResult" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetALLKeyInjectResult (structure called OutputGetALLKeyInjectResult) **/
class Serializer_Output_GetALLKeyInjectResult : public ::com::serializer::ISerializer<OutputGetALLKeyInjectResult>{
//Argument-Serializer classes as member-variables:
    Serializer_GetALLKeyInjectResult_keystatus arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetALLKeyInjectResult* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->keystatus));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetALLKeyInjectResult* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->keystatus));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->keystatus))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetALLKeyInjectResult" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetALLKeyInjectResult : public ::com::serializer::IDeserializer<OutputGetALLKeyInjectResult>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetALLKeyInjectResult_keystatus arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetALLKeyInjectResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->keystatus), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetALLKeyInjectResult" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSeed (structure called OutputGetSeed) **/
class Serializer_Output_GetSeed : public ::com::serializer::ISerializer<OutputGetSeed>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSeed_seed_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSeed* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->seed_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSeed* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->seed_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->seed_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSeed" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSeed : public ::com::serializer::IDeserializer<OutputGetSeed>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSeed_seed_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSeed* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->seed_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSeed" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SecAccVerify (structure called OutputSecAccVerify) **/
class Serializer_Output_SecAccVerify : public ::com::serializer::ISerializer<OutputSecAccVerify>{
//Argument-Serializer classes as member-variables:
    Serializer_SecAccVerify_sec_acc_ver_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSecAccVerify* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->sec_acc_ver_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSecAccVerify* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->sec_acc_ver_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->sec_acc_ver_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputSecAccVerify" << std::endl;

        return true;
    }
};

class Deserializer_Output_SecAccVerify : public ::com::serializer::IDeserializer<OutputSecAccVerify>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SecAccVerify_sec_acc_ver_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSecAccVerify* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->sec_acc_ver_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputSecAccVerify" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetHash (structure called OutputGetHash) **/
class Serializer_Output_GetHash : public ::com::serializer::ISerializer<OutputGetHash>{
//Argument-Serializer classes as member-variables:
    Serializer_GetHash_hash_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetHash* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->hash_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetHash* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->hash_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->hash_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetHash" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetHash : public ::com::serializer::IDeserializer<OutputGetHash>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetHash_hash_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetHash* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->hash_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetHash" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for RsaVerify (structure called OutputRsaVerify) **/
class Serializer_Output_RsaVerify : public ::com::serializer::ISerializer<OutputRsaVerify>{
//Argument-Serializer classes as member-variables:
    Serializer_RsaVerify_rsa_ver_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputRsaVerify* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->rsa_ver_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputRsaVerify* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->rsa_ver_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->rsa_ver_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputRsaVerify" << std::endl;

        return true;
    }
};

class Deserializer_Output_RsaVerify : public ::com::serializer::IDeserializer<OutputRsaVerify>{
//Argument-Deserializer classes as member-variables:
    Deserializer_RsaVerify_rsa_ver_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputRsaVerify* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->rsa_ver_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputRsaVerify" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetLifecycle (structure called OutputGetLifecycle) **/
class Serializer_Output_GetLifecycle : public ::com::serializer::ISerializer<OutputGetLifecycle>{
//Argument-Serializer classes as member-variables:
    Serializer_GetLifecycle_current_lifecycle_state arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetLifecycle* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->current_lifecycle_state));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetLifecycle* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->current_lifecycle_state));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->current_lifecycle_state))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetLifecycle" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetLifecycle : public ::com::serializer::IDeserializer<OutputGetLifecycle>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetLifecycle_current_lifecycle_state arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetLifecycle* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->current_lifecycle_state), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetLifecycle" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSignatureKeyType (structure called OutputGetSignatureKeyType) **/
class Serializer_Output_GetSignatureKeyType : public ::com::serializer::ISerializer<OutputGetSignatureKeyType>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSignatureKeyType_current_signature_key_type arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSignatureKeyType* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->current_signature_key_type));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSignatureKeyType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->current_signature_key_type));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->current_signature_key_type))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSignatureKeyType" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSignatureKeyType : public ::com::serializer::IDeserializer<OutputGetSignatureKeyType>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSignatureKeyType_current_signature_key_type arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSignatureKeyType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->current_signature_key_type), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSignatureKeyType" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetLifecycle (structure called OutputSetLifecycle) **/
class Serializer_Output_SetLifecycle : public ::com::serializer::ISerializer<OutputSetLifecycle>{
//Argument-Serializer classes as member-variables:
    Serializer_SetLifecycle_set_lifecycle_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetLifecycle* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->set_lifecycle_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetLifecycle* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->set_lifecycle_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->set_lifecycle_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputSetLifecycle" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetLifecycle : public ::com::serializer::IDeserializer<OutputSetLifecycle>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetLifecycle_set_lifecycle_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetLifecycle* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->set_lifecycle_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetLifecycle" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetRBChallenge (structure called OutputGetRBChallenge) **/
class Serializer_Output_GetRBChallenge : public ::com::serializer::ISerializer<OutputGetRBChallenge>{
//Argument-Serializer classes as member-variables:
    Serializer_GetRBChallenge_challenge_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetRBChallenge* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->challenge_result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetRBChallenge* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->challenge_result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->challenge_result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetRBChallenge" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetRBChallenge : public ::com::serializer::IDeserializer<OutputGetRBChallenge>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetRBChallenge_challenge_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetRBChallenge* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->challenge_result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetRBChallenge" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for VerifyRBResponse (structure called OutputVerifyRBResponse) **/
class Serializer_Output_VerifyRBResponse : public ::com::serializer::ISerializer<OutputVerifyRBResponse>{
//Argument-Serializer classes as member-variables:
    Serializer_VerifyRBResponse_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputVerifyRBResponse* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputVerifyRBResponse* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputVerifyRBResponse" << std::endl;

        return true;
    }
};

class Deserializer_Output_VerifyRBResponse : public ::com::serializer::IDeserializer<OutputVerifyRBResponse>{
//Argument-Deserializer classes as member-variables:
    Deserializer_VerifyRBResponse_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputVerifyRBResponse* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputVerifyRBResponse" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetSecureFlag (structure called OutputSetSecureFlag) **/
class Serializer_Output_SetSecureFlag : public ::com::serializer::ISerializer<OutputSetSecureFlag>{
//Argument-Serializer classes as member-variables:
    Serializer_SetSecureFlag_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetSecureFlag* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetSecureFlag* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputSetSecureFlag" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetSecureFlag : public ::com::serializer::IDeserializer<OutputSetSecureFlag>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetSecureFlag_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetSecureFlag* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetSecureFlag" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSecureFlag (structure called OutputGetSecureFlag) **/
class Serializer_Output_GetSecureFlag : public ::com::serializer::ISerializer<OutputGetSecureFlag>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSecureFlag_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSecureFlag* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSecureFlag* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->result));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->result))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        total_written += length;
        targetbuffer += length;
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSecureFlag" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSecureFlag : public ::com::serializer::IDeserializer<OutputGetSecureFlag>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSecureFlag_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSecureFlag* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->result), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSecureFlag" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

//_____________________________________________________________________________
// Fields
//
} // namespace secmanagerinterface
} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com


#endif //SERVICE_SECMANAGERINTERFACE_SERIALIZER_HPP_INCLUDED
