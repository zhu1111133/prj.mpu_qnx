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
 * \\file  vehiclestatemanager_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_SERIALIZER_HPP_INCLUDED
#define ARA_UCM_PKGMGR_VEHICLESTATEMANAGER_SERIALIZER_HPP_INCLUDED

#include "ara/ucm/pkgmgr/vehiclestatemanager_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>


#define LENGTH_FIELD_SIZE 4

namespace ara {
namespace ucm {
namespace pkgmgr {
namespace vehiclestatemanager_SD {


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
// Serializer for SafetyState

class Serializer_SafetyState_SafetyState : public ::com::serializer::ISerializer<SafetyStatesVectorType>
{
public:
         





//VALUE of type CM_SafetyStatesType with value type CM_SafetyStatesType  
    
    uint32_t computeSerializedSize(const CM_SafetyStatesType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CM_SafetyStatesType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CM_SafetyStatesType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_SafetyStatesType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"CM_SafetyStatesType"<< std::endl;
        return good;
    }

    //VECTOR with template type SafetyStatesType of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<SafetyStatesType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<SafetyStatesType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"SafetyStatesVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"SafetyStatesVectorType"<<good<<std::endl;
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
// Deserializer for SafetyState

class Deserializer_SafetyState_SafetyState : public ::com::serializer::IDeserializer<SafetyStatesVectorType>
{
public:
         





//VALUE of type CM_SafetyStatesType with value type CM_SafetyStatesType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CM_SafetyStatesType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_SafetyStatesType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "CM_SafetyStatesType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type SafetyStatesType of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<SafetyStatesType>* objectp, uint32_t* readbytes){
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
            SafetyStatesType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "SafetyStatesType" << std::endl;
        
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
// Serializer for error_code

class Serializer_SafetyState_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
{
public:
         



//VALUE of type ApplicationErrorType with value type ApplicationErrorType  
    
    uint32_t computeSerializedSize(const ApplicationErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(ApplicationErrorType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ApplicationErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(ApplicationErrorType));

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
            uint16_t convert_object = ::com::serializer::swap16(*(reinterpret_cast<const uint16_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"ApplicationErrorType"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for error_code

class Deserializer_SafetyState_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
{
public:
         



//VALUE of type ApplicationErrorType with value type ApplicationErrorType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ApplicationErrorType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(ApplicationErrorType));
        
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
            uint16_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap16(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "ApplicationErrorType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for VehicleCheckResolution

class Serializer_VehicleCheck_VehicleCheckResolution : public ::com::serializer::ISerializer<bool>
{
public:
         



//VALUE of type bool with value type bool  
    
    uint32_t computeSerializedSize(const bool* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(bool));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const bool* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(bool));

        if((typeSize + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (*objectp){   
            *targetbuffer = 1U;
            targetbuffer++;
        }else{
            *targetbuffer = 0U;
            targetbuffer++;
        }

        //only for debugging std::cout<< "SERIALIZE"<<"bool"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for VehicleCheckResolution

class Deserializer_VehicleCheck_VehicleCheckResolution : public ::com::serializer::IDeserializer<bool>
{
public:
         



//VALUE of type bool with value type bool  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, bool* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(bool));
        
        if(length < typeSize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if(*receivebuffer & static_cast<uint8_t>(1)){
            *objectp = true;
        }else{
            *objectp = false;
        }
        //only for debugging std::cout << "DESERIALIZE " << "bool" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for error_code

class Serializer_VehicleCheck_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
{
public:
         



//VALUE of type ApplicationErrorType with value type ApplicationErrorType  
    
    uint32_t computeSerializedSize(const ApplicationErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(ApplicationErrorType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ApplicationErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(ApplicationErrorType));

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
            uint16_t convert_object = ::com::serializer::swap16(*(reinterpret_cast<const uint16_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"ApplicationErrorType"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for error_code

class Deserializer_VehicleCheck_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
{
public:
         



//VALUE of type ApplicationErrorType with value type ApplicationErrorType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ApplicationErrorType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(ApplicationErrorType));
        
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
            uint16_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap16(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "ApplicationErrorType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________________________________________________________________________________________
// METHODS Output-structures serializer/deserializer
//
/** Output structure Serializer/Deserializer for SafetyState (structure called OutputSafetyState) **/
class Serializer_Output_SafetyState : public ::com::serializer::ISerializer<OutputSafetyState>{
//Argument-Serializer classes as member-variables:
    Serializer_SafetyState_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSafetyState* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSafetyState* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->error_code));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->error_code))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSafetyState" << std::endl;

        return true;
    }
};

class Deserializer_Output_SafetyState : public ::com::serializer::IDeserializer<OutputSafetyState>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SafetyState_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSafetyState* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->error_code), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputSafetyState" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for VehicleCheck (structure called OutputVehicleCheck) **/
class Serializer_Output_VehicleCheck : public ::com::serializer::ISerializer<OutputVehicleCheck>{
//Argument-Serializer classes as member-variables:
    Serializer_VehicleCheck_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputVehicleCheck* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputVehicleCheck* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->error_code));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->error_code))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputVehicleCheck" << std::endl;

        return true;
    }
};

class Deserializer_Output_VehicleCheck : public ::com::serializer::IDeserializer<OutputVehicleCheck>{
//Argument-Deserializer classes as member-variables:
    Deserializer_VehicleCheck_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputVehicleCheck* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->error_code), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputVehicleCheck" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

//_____________________________________________________________________________
// Fields
//
//_____________________________________
// Serializer for SafetyConditions

class Serializer_SafetyConditions : public ::com::serializer::ISerializer<SafetyConditionsVectorType>
{
public:
         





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

    //VECTOR with template type SafetyConditionType of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<SafetyConditionType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<SafetyConditionType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"SafetyConditionsVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"SafetyConditionsVectorType"<<good<<std::endl;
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
// Deserializer for SafetyConditions

class Deserializer_SafetyConditions : public ::com::serializer::IDeserializer<SafetyConditionsVectorType>
{
public:
         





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
    //VECTOR with template type SafetyConditionType of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<SafetyConditionType>* objectp, uint32_t* readbytes){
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
            SafetyConditionType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "SafetyConditionType" << std::endl;
        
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
} // namespace vehiclestatemanager
} // namespace pkgmgr
} // namespace ucm
} // namespace ara


#endif //SERVICE_VEHICLESTATEMANAGER_SERIALIZER_HPP_INCLUDED
