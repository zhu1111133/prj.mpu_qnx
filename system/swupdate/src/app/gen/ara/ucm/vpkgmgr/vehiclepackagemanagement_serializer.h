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
 * \\file  vehiclepackagemanagement_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_SERIALIZER_HPP_INCLUDED
#define ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_SERIALIZER_HPP_INCLUDED

#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>


#define LENGTH_FIELD_SIZE 4

namespace ara {
namespace ucm {
namespace vpkgmgr {
namespace vehiclepackagemanagement_SD {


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
// Serializer for AvailableSoftwarePackages

class Serializer_SwPackageInventory_AvailableSoftwarePackages : public ::com::serializer::ISerializer<SwNameVersionVectorType>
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





//STRING of type string  

    //STRUCTURE of type SwNameVersionType
    uint32_t computeSerializedSize(const SwNameVersionType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Name));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Version));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwNameVersionType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type SwNameType
        length = computeSerializedSize(&(objectp->Name));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Name))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type StrongRevisionLabelString
        length = computeSerializedSize(&(objectp->Version));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Version))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<good<<std::endl;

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
    //VECTOR with template type SwNameVersionType of category STRUCTURE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<SwNameVersionType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<SwNameVersionType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"SwNameVersionVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"SwNameVersionVectorType"<<good<<std::endl;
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
// Deserializer for AvailableSoftwarePackages

class Deserializer_SwPackageInventory_AvailableSoftwarePackages : public ::com::serializer::IDeserializer<SwNameVersionVectorType>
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




//STRING of type string  
    //STRUCTURE of type SwNameVersionType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwNameVersionType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Name), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Version), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SwNameVersionType" << std::endl;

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
    //VECTOR with template type SwNameVersionType of category STRUCTURE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<SwNameVersionType>* objectp, uint32_t* readbytes){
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
            SwNameVersionType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "SwNameVersionType" << std::endl;
        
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
// Serializer for RequiredSoftwarePackages

class Serializer_SwPackageInventory_RequiredSoftwarePackages : public ::com::serializer::ISerializer<SwNameVersionVectorType>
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





//STRING of type string  

    //STRUCTURE of type SwNameVersionType
    uint32_t computeSerializedSize(const SwNameVersionType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Name));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Version));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwNameVersionType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type SwNameType
        length = computeSerializedSize(&(objectp->Name));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Name))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type StrongRevisionLabelString
        length = computeSerializedSize(&(objectp->Version));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Version))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<good<<std::endl;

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
    //VECTOR with template type SwNameVersionType of category STRUCTURE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<SwNameVersionType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<SwNameVersionType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"SwNameVersionVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"SwNameVersionVectorType"<<good<<std::endl;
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
// Deserializer for RequiredSoftwarePackages

class Deserializer_SwPackageInventory_RequiredSoftwarePackages : public ::com::serializer::IDeserializer<SwNameVersionVectorType>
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




//STRING of type string  
    //STRUCTURE of type SwNameVersionType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwNameVersionType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Name), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Version), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SwNameVersionType" << std::endl;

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
    //VECTOR with template type SwNameVersionType of category STRUCTURE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<SwNameVersionType>* objectp, uint32_t* readbytes){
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
            SwNameVersionType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "SwNameVersionType" << std::endl;
        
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

class Serializer_AllowCampaign_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_AllowCampaign_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for DisableCampaign

class Serializer_CancelCampaign_DisableCampaign : public ::com::serializer::ISerializer<bool>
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
// Deserializer for DisableCampaign

class Deserializer_CancelCampaign_DisableCampaign : public ::com::serializer::IDeserializer<bool>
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

class Serializer_CancelCampaign_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_CancelCampaign_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for swcluster_info

class Serializer_GetSwClusterInfo_swcluster_info : public ::com::serializer::ISerializer<SwClusterInfoVectorType>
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





//STRING of type string  





//VALUE of type SwClusterStateType with value type SwClusterStateType  
    
    uint32_t computeSerializedSize(const SwClusterStateType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SwClusterStateType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwClusterStateType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SwClusterStateType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SwClusterStateType"<< std::endl;
        return good;
    }

    //STRUCTURE of type SwClusterInfoType
    uint32_t computeSerializedSize(const SwClusterInfoType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Name));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Version));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->State));  //VALUE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwClusterInfoType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type SwNameType
        length = computeSerializedSize(&(objectp->Name));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Name))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type StrongRevisionLabelString
        length = computeSerializedSize(&(objectp->Version));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Version))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type SwClusterStateType
        length = computeSerializedSize(&(objectp->State));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"State"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->State))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"State"<<good<<std::endl;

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
    //VECTOR with template type SwClusterInfoType of category STRUCTURE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<SwClusterInfoType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<SwClusterInfoType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"SwClusterInfoVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"SwClusterInfoVectorType"<<good<<std::endl;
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
// Deserializer for swcluster_info

class Deserializer_GetSwClusterInfo_swcluster_info : public ::com::serializer::IDeserializer<SwClusterInfoVectorType>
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




//STRING of type string  




//VALUE of type SwClusterStateType with value type SwClusterStateType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwClusterStateType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SwClusterStateType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SwClusterStateType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type SwClusterInfoType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwClusterInfoType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Name), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Version), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->State), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SwClusterInfoType" << std::endl;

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
    //VECTOR with template type SwClusterInfoType of category STRUCTURE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<SwClusterInfoType>* objectp, uint32_t* readbytes){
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
            SwClusterInfoType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "SwClusterInfoType" << std::endl;
        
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
// Serializer for swpackage_info

class Serializer_GetSwPackages_swpackage_info : public ::com::serializer::ISerializer<SwPackageInfoVectorType>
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





//STRING of type string  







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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }




//VALUE of type uint64_t with value type uint64_t  
    
    uint32_t computeSerializedSize(const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint64_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));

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
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint64_t"<< std::endl;
        return good;
    }





//VALUE of type uint64_t with value type uint64_t  





//VALUE of type SwPackageStateType with value type SwPackageStateType  
    
    uint32_t computeSerializedSize(const SwPackageStateType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SwPackageStateType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwPackageStateType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SwPackageStateType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SwPackageStateType"<< std::endl;
        return good;
    }

    //STRUCTURE of type SwPackageInfoType
    uint32_t computeSerializedSize(const SwPackageInfoType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Name));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Version));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->TransferID));  //ARRAY
        length = length + computeSerializedSize(&(objectp->ConsecutiveBytesReceived));  //VALUE
        length = length + computeSerializedSize(&(objectp->ConsecutiveBlocksReceived));  //VALUE
        length = length + computeSerializedSize(&(objectp->State));  //VALUE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwPackageInfoType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type SwNameType
        length = computeSerializedSize(&(objectp->Name));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Name))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type StrongRevisionLabelString
        length = computeSerializedSize(&(objectp->Version));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Version))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize ARRAY of type TransferIdType
        length = computeSerializedSize(&(objectp->TransferID));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"TransferID"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->TransferID))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"TransferID"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint64_t
        length = computeSerializedSize(&(objectp->ConsecutiveBytesReceived));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"ConsecutiveBytesReceived"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->ConsecutiveBytesReceived))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"ConsecutiveBytesReceived"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint64_t
        length = computeSerializedSize(&(objectp->ConsecutiveBlocksReceived));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"ConsecutiveBlocksReceived"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->ConsecutiveBlocksReceived))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"ConsecutiveBlocksReceived"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type SwPackageStateType
        length = computeSerializedSize(&(objectp->State));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"State"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->State))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"State"<<good<<std::endl;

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
    //VECTOR with template type SwPackageInfoType of category STRUCTURE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<SwPackageInfoType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<SwPackageInfoType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"SwPackageInfoVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"SwPackageInfoVectorType"<<good<<std::endl;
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
// Deserializer for swpackage_info

class Deserializer_GetSwPackages_swpackage_info : public ::com::serializer::IDeserializer<SwPackageInfoVectorType>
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




//STRING of type string  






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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }




//VALUE of type uint64_t with value type uint64_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint64_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));
        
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
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint64_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }




//VALUE of type uint64_t with value type uint64_t  




//VALUE of type SwPackageStateType with value type SwPackageStateType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwPackageStateType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SwPackageStateType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SwPackageStateType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type SwPackageInfoType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwPackageInfoType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Name), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Version), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->TransferID), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->ConsecutiveBytesReceived), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->ConsecutiveBlocksReceived), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->State), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SwPackageInfoType" << std::endl;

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
    //VECTOR with template type SwPackageInfoType of category STRUCTURE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<SwPackageInfoType>* objectp, uint32_t* readbytes){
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
            SwPackageInfoType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "SwPackageInfoType" << std::endl;
        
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
// Serializer for SoftwarePackageName

class Serializer_TransferStart_SoftwarePackageName : public ::com::serializer::ISerializer<SwNameType>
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

 
};
//_____________________________________
//_____________________________________
// Deserializer for SoftwarePackageName

class Deserializer_TransferStart_SoftwarePackageName : public ::com::serializer::IDeserializer<SwNameType>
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
 
};
//_____________________________________
//_____________________________________
// Serializer for transfer_id

class Serializer_TransferStart_transfer_id : public ::com::serializer::ISerializer<TransferIdType>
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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for transfer_id

class Deserializer_TransferStart_transfer_id : public ::com::serializer::IDeserializer<TransferIdType>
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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for BlockSize

class Serializer_TransferStart_BlockSize : public ::com::serializer::ISerializer<uint32_t>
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
// Deserializer for BlockSize

class Deserializer_TransferStart_BlockSize : public ::com::serializer::IDeserializer<uint32_t>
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
// Serializer for size

class Serializer_TransferVehiclePackage_size : public ::com::serializer::ISerializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  
    
    uint32_t computeSerializedSize(const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint64_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));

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
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint64_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for size

class Deserializer_TransferVehiclePackage_size : public ::com::serializer::IDeserializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint64_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));
        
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
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint64_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for transfer_id

class Serializer_TransferVehiclePackage_transfer_id : public ::com::serializer::ISerializer<TransferIdType>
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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for transfer_id

class Deserializer_TransferVehiclePackage_transfer_id : public ::com::serializer::IDeserializer<TransferIdType>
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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for block_size

class Serializer_TransferVehiclePackage_block_size : public ::com::serializer::ISerializer<uint32_t>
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
// Deserializer for block_size

class Deserializer_TransferVehiclePackage_block_size : public ::com::serializer::IDeserializer<uint32_t>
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
// Serializer for transfer_id

class Serializer_TransferData_transfer_id : public ::com::serializer::ISerializer<TransferIdType>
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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for transfer_id

class Deserializer_TransferData_transfer_id : public ::com::serializer::IDeserializer<TransferIdType>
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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for data

class Serializer_TransferData_data : public ::com::serializer::ISerializer<ByteVectorType>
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
// Deserializer for data

class Deserializer_TransferData_data : public ::com::serializer::IDeserializer<ByteVectorType>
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
// Serializer for blockCounter

class Serializer_TransferData_blockCounter : public ::com::serializer::ISerializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  
    
    uint32_t computeSerializedSize(const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint64_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));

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
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint64_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for blockCounter

class Deserializer_TransferData_blockCounter : public ::com::serializer::IDeserializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint64_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));
        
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
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint64_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for error_code

class Serializer_TransferData_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_TransferData_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for transfer_id

class Serializer_TransferExit_transfer_id : public ::com::serializer::ISerializer<TransferIdType>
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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for transfer_id

class Deserializer_TransferExit_transfer_id : public ::com::serializer::IDeserializer<TransferIdType>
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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for error_code

class Serializer_TransferExit_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_TransferExit_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for transfer_id

class Serializer_DeleteTransfer_transfer_id : public ::com::serializer::ISerializer<TransferIdType>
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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for transfer_id

class Deserializer_DeleteTransfer_transfer_id : public ::com::serializer::IDeserializer<TransferIdType>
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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for error_code

class Serializer_DeleteTransfer_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_DeleteTransfer_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for transfer_id

class Serializer_Cancel_transfer_id : public ::com::serializer::ISerializer<TransferIdType>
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

    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    //The return value is the success of the serialization (true = success, false = something went wrong)
    uint32_t computeSerializedSize(const ara::core::Array<uint8_t, 16>* objectp){
        static_cast<void>(objectp);
        return (16U + sizeArrayLengthField);
    }
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Array<uint8_t, 16>* objectp)
    {
        static_cast<void>(objectp);
    	constexpr uint32_t arraySize = 16U;
    	
        if((16U + sizeArrayLengthField) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; target buffer too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        if(sizeArrayLengthField != 0U)
        {
            if (arraySize > (0xFFFFFFFFUL >> (32U - (sizeArrayLengthField * 8U))))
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
                writeLengthField(sizeArrayLengthField, arraySize, targetbuffer);
            }
        }
        
        // copy the array         
    	static_cast<void>(memcpy(&targetbuffer[sizeArrayLengthField], objectp, 16U));
        
        //only for debugging std::cout<< "SERIALIZE"<<"ara::core::Array<uint8_t, 16>"<<std::endl;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for transfer_id

class Deserializer_Cancel_transfer_id : public ::com::serializer::IDeserializer<TransferIdType>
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
    //ARRAY of type TransferIdType and size 16 with template type uint8_t of category VALUE
    // ==> Serializer fast path in use
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Array<uint8_t, 16>* objectp, uint32_t* readbytes)
    {              
        static_cast<void>(objectp);
        //only for debugging std::cout << "DESERIALIZE ARRAY of TYPE" << "uint8_t" << " and SIZE " << "16" << std::endl;
    	uint32_t lengthField = 0U;
        
        if(length < (sizeArrayLengthField + 16U))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        if (sizeArrayLengthField)
        {
            readLengthField(sizeArrayLengthField, lengthField, receivebuffer);
            if(lengthField != 16U)
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; received buffer length mismatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        static_cast<void>(memcpy(objectp, &receivebuffer[sizeArrayLengthField], 16U));

        *readbytes = sizeArrayLengthField + 16U;
        
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for error_code

class Serializer_Cancel_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_Cancel_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for timestampGE

class Serializer_GetCampaignHistory_timestampGE : public ::com::serializer::ISerializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  
    
    uint32_t computeSerializedSize(const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint64_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));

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
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint64_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for timestampGE

class Deserializer_GetCampaignHistory_timestampGE : public ::com::serializer::IDeserializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint64_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));
        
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
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint64_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for timestampLT

class Serializer_GetCampaignHistory_timestampLT : public ::com::serializer::ISerializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  
    
    uint32_t computeSerializedSize(const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint64_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));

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
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint64_t"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for timestampLT

class Deserializer_GetCampaignHistory_timestampLT : public ::com::serializer::IDeserializer<uint64_t>
{
public:
         



//VALUE of type uint64_t with value type uint64_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint64_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));
        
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
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint64_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for CampaignHistory

class Serializer_GetCampaignHistory_CampaignHistory : public ::com::serializer::ISerializer<CampaignHistoryType>
{
public:
         







//VALUE of type CM_CampaignFailureType with value type CM_CampaignFailureType  
    
    uint32_t computeSerializedSize(const CM_CampaignFailureType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CM_CampaignFailureType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CM_CampaignFailureType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_CampaignFailureType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"CM_CampaignFailureType"<< std::endl;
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





//VALUE of type CM_SoftwarePackageStepType with value type CM_SoftwarePackageStepType  
    
    uint32_t computeSerializedSize(const CM_SoftwarePackageStepType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CM_SoftwarePackageStepType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CM_SoftwarePackageStepType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_SoftwarePackageStepType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"CM_SoftwarePackageStepType"<< std::endl;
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

    //STRUCTURE of type UCMStepErrorType
    uint32_t computeSerializedSize(const UCMStepErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Id));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->SoftwarePackageStep));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->ReturnedError));  //VALUE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const UCMStepErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type UCMIdentifierType
        length = computeSerializedSize(&(objectp->Id));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Id"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Id))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Id"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type SoftwarePackageStepType
        length = computeSerializedSize(&(objectp->SoftwarePackageStep));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"SoftwarePackageStep"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->SoftwarePackageStep))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"SoftwarePackageStep"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint8_t
        length = computeSerializedSize(&(objectp->ReturnedError));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"ReturnedError"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->ReturnedError))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"ReturnedError"<<good<<std::endl;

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
    //STRUCTURE of type CampaignErrorType
    uint32_t computeSerializedSize(const CampaignErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->CampaignFailure));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->UCMStepError));  //STRUCTURE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CampaignErrorType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type CampaignFailureType
        length = computeSerializedSize(&(objectp->CampaignFailure));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"CampaignFailure"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->CampaignFailure))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"CampaignFailure"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRUCTURE of type UCMStepErrorType
        length = computeSerializedSize(&(objectp->UCMStepError));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"UCMStepError"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->UCMStepError))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"UCMStepError"<<good<<std::endl;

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






//STRING of type string  









//VALUE of type uint64_t with value type uint64_t  
    
    uint32_t computeSerializedSize(const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint64_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint64_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));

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
            uint64_t convert_object = ::com::serializer::swap64(*(reinterpret_cast<const uint64_t*>(objectp)));
            static_cast<void>(memcpy(targetbuffer, &convert_object, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(targetbuffer, objectp, typeSize));
        }
        //targetbuffer += typeSize;
        //total_written += typeSize;

        //only for debugging std::cout<< "SERIALIZE"<<"uint64_t"<< std::endl;
        return good;
    }





//STRING of type string  





//STRING of type string  





//VALUE of type CM_ActionType with value type CM_ActionType  
    
    uint32_t computeSerializedSize(const CM_ActionType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CM_ActionType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CM_ActionType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_ActionType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"CM_ActionType"<< std::endl;
        return good;
    }





//VALUE of type CM_ResultType with value type CM_ResultType  
    
    uint32_t computeSerializedSize(const CM_ResultType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CM_ResultType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CM_ResultType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_ResultType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"CM_ResultType"<< std::endl;
        return good;
    }





//VALUE of type uint16_t with value type uint16_t  
    
    uint32_t computeSerializedSize(const uint16_t* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(uint16_t));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const uint16_t* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint16_t));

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

        //only for debugging std::cout<< "SERIALIZE"<<"uint16_t"<< std::endl;
        return good;
    }

    //STRUCTURE of type GetHistoryType
    uint32_t computeSerializedSize(const GetHistoryType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Time));  //VALUE
        length = length + computeSerializedSize(&(objectp->Name));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Version));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Action));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Resolution));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->FailureError));  //VALUE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const GetHistoryType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize VALUE of type uint64_t
        length = computeSerializedSize(&(objectp->Time));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Time"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Time))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Time"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type SwNameType
        length = computeSerializedSize(&(objectp->Name));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Name))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type StrongRevisionLabelString
        length = computeSerializedSize(&(objectp->Version));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Version))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type ActionType
        length = computeSerializedSize(&(objectp->Action));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Action"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Action))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Action"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type ResultType
        length = computeSerializedSize(&(objectp->Resolution));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Resolution"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Resolution))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Resolution"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint16_t
        length = computeSerializedSize(&(objectp->FailureError));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"FailureError"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->FailureError))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"FailureError"<<good<<std::endl;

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
    //VECTOR with template type GetHistoryType of category STRUCTURE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<GetHistoryType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<GetHistoryType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"GetHistoryVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"GetHistoryVectorType"<<good<<std::endl;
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
    //STRUCTURE of type HistoryVectorType
    uint32_t computeSerializedSize(const HistoryVectorType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Id));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->HistoryVector));  //VECTOR
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const HistoryVectorType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type UCMIdentifierType
        length = computeSerializedSize(&(objectp->Id));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Id"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Id))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Id"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VECTOR of type GetHistoryVectorType
        length = computeSerializedSize(&(objectp->HistoryVector));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"HistoryVector"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->HistoryVector))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"HistoryVector"<<good<<std::endl;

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
    //STRUCTURE of type CampaignHistoryType
    uint32_t computeSerializedSize(const CampaignHistoryType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->CampaignError));  //STRUCTURE
        length = length + computeSerializedSize(&(objectp->HistoryVector));  //STRUCTURE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CampaignHistoryType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize STRUCTURE of type CampaignErrorType
        length = computeSerializedSize(&(objectp->CampaignError));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"CampaignError"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->CampaignError))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"CampaignError"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRUCTURE of type HistoryVectorType
        length = computeSerializedSize(&(objectp->HistoryVector));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"HistoryVector"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->HistoryVector))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"HistoryVector"<<good<<std::endl;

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
// Deserializer for CampaignHistory

class Deserializer_GetCampaignHistory_CampaignHistory : public ::com::serializer::IDeserializer<CampaignHistoryType>
{
public:
         







//VALUE of type CM_CampaignFailureType with value type CM_CampaignFailureType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CM_CampaignFailureType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_CampaignFailureType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "CM_CampaignFailureType" << std::endl;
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




//VALUE of type CM_SoftwarePackageStepType with value type CM_SoftwarePackageStepType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CM_SoftwarePackageStepType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_SoftwarePackageStepType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "CM_SoftwarePackageStepType" << std::endl;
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
    //STRUCTURE of type UCMStepErrorType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, UCMStepErrorType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->SoftwarePackageStep), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->ReturnedError), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "UCMStepErrorType" << std::endl;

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
    //STRUCTURE of type CampaignErrorType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CampaignErrorType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->CampaignFailure), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->UCMStepError), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "CampaignErrorType" << std::endl;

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






//STRING of type string  








//VALUE of type uint64_t with value type uint64_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint64_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint64_t));
        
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
            uint64_t data = 0;
            static_cast<void>(memcpy(&data, receivebuffer, typeSize));
            data = ::com::serializer::swap64(data);
            static_cast<void>(memcpy(objectp, &data, typeSize));
        }
        else
        {
            static_cast<void>(memcpy(objectp, receivebuffer, typeSize));
        }
        //only for debugging std::cout << "DESERIALIZE " << "uint64_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }




//STRING of type string  




//STRING of type string  




//VALUE of type CM_ActionType with value type CM_ActionType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CM_ActionType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_ActionType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "CM_ActionType" << std::endl;
        *readbytes = typeSize;
        return true;
    }




//VALUE of type CM_ResultType with value type CM_ResultType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CM_ResultType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_ResultType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "CM_ResultType" << std::endl;
        *readbytes = typeSize;
        return true;
    }




//VALUE of type uint16_t with value type uint16_t  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, uint16_t* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(uint16_t));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "uint16_t" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //STRUCTURE of type GetHistoryType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, GetHistoryType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Time), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Name), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Version), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Action), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Resolution), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->FailureError), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "GetHistoryType" << std::endl;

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
    //VECTOR with template type GetHistoryType of category STRUCTURE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<GetHistoryType>* objectp, uint32_t* readbytes){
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
            GetHistoryType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "GetHistoryType" << std::endl;
        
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
    //STRUCTURE of type HistoryVectorType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, HistoryVectorType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->HistoryVector), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "HistoryVectorType" << std::endl;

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
    //STRUCTURE of type CampaignHistoryType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CampaignHistoryType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->CampaignError), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->HistoryVector), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "CampaignHistoryType" << std::endl;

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
// Serializer for result

class Serializer_GetUpgradeResult_result : public ::com::serializer::ISerializer<UpgradeResultVectorType>
{
public:
         





//VALUE of type CM_UpgradeResultType with value type CM_UpgradeResultType  
    
    uint32_t computeSerializedSize(const CM_UpgradeResultType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(CM_UpgradeResultType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const CM_UpgradeResultType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_UpgradeResultType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"CM_UpgradeResultType"<< std::endl;
        return good;
    }

    //VECTOR with template type UpgradeResultType of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    uint32_t computeSerializedSize(const ara::core::Vector<UpgradeResultType>* objectp){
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
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Vector<UpgradeResultType>* objectp){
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
            //only for debugging std::cout<< "serialize"<<"UpgradeResultVectorType"<<std::endl;
            if(!(serialize(&targetbuffer[total_written], length, &((objectp->data())[i]))))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            //only for debugging std::cout<< "serialize"<<"UpgradeResultVectorType"<<good<<std::endl;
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
// Deserializer for result

class Deserializer_GetUpgradeResult_result : public ::com::serializer::IDeserializer<UpgradeResultVectorType>
{
public:
         





//VALUE of type CM_UpgradeResultType with value type CM_UpgradeResultType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, CM_UpgradeResultType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(CM_UpgradeResultType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "CM_UpgradeResultType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
    //VECTOR with template type UpgradeResultType of category TYPE_REFERENCE
    //Serializer fast path not in use for vector
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Vector<UpgradeResultType>* objectp, uint32_t* readbytes){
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
            UpgradeResultType tempObj;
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
        //only for debugging std::cout << "DESERIALIZE VECTOR of TYPE" << "UpgradeResultType" << std::endl;
        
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

class Serializer_Activate_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_Activate_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for error_code

class Serializer_Revert_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_Revert_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
// Serializer for error_code

class Serializer_Rollback_error_code : public ::com::serializer::ISerializer<ApplicationErrorType>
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

class Deserializer_Rollback_error_code : public ::com::serializer::IDeserializer<ApplicationErrorType>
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
/** Output structure Serializer/Deserializer for SwPackageInventory (structure called OutputSwPackageInventory) **/
class Serializer_Output_SwPackageInventory : public ::com::serializer::ISerializer<OutputSwPackageInventory>{
//Argument-Serializer classes as member-variables:
    Serializer_SwPackageInventory_RequiredSoftwarePackages arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSwPackageInventory* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->RequiredSoftwarePackages));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSwPackageInventory* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->RequiredSoftwarePackages));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->RequiredSoftwarePackages))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSwPackageInventory" << std::endl;

        return true;
    }
};

class Deserializer_Output_SwPackageInventory : public ::com::serializer::IDeserializer<OutputSwPackageInventory>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SwPackageInventory_RequiredSoftwarePackages arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSwPackageInventory* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->RequiredSoftwarePackages), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputSwPackageInventory" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for AllowCampaign (structure called OutputAllowCampaign) **/
class Serializer_Output_AllowCampaign : public ::com::serializer::ISerializer<OutputAllowCampaign>{
//Argument-Serializer classes as member-variables:
    Serializer_AllowCampaign_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputAllowCampaign* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputAllowCampaign* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputAllowCampaign" << std::endl;

        return true;
    }
};

class Deserializer_Output_AllowCampaign : public ::com::serializer::IDeserializer<OutputAllowCampaign>{
//Argument-Deserializer classes as member-variables:
    Deserializer_AllowCampaign_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputAllowCampaign* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputAllowCampaign" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for CancelCampaign (structure called OutputCancelCampaign) **/
class Serializer_Output_CancelCampaign : public ::com::serializer::ISerializer<OutputCancelCampaign>{
//Argument-Serializer classes as member-variables:
    Serializer_CancelCampaign_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputCancelCampaign* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputCancelCampaign* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputCancelCampaign" << std::endl;

        return true;
    }
};

class Deserializer_Output_CancelCampaign : public ::com::serializer::IDeserializer<OutputCancelCampaign>{
//Argument-Deserializer classes as member-variables:
    Deserializer_CancelCampaign_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputCancelCampaign* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputCancelCampaign" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSwClusterInfo (structure called OutputGetSwClusterInfo) **/
class Serializer_Output_GetSwClusterInfo : public ::com::serializer::ISerializer<OutputGetSwClusterInfo>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSwClusterInfo_swcluster_info arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSwClusterInfo* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->swcluster_info));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSwClusterInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->swcluster_info));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->swcluster_info))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSwClusterInfo" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSwClusterInfo : public ::com::serializer::IDeserializer<OutputGetSwClusterInfo>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSwClusterInfo_swcluster_info arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSwClusterInfo* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->swcluster_info), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSwClusterInfo" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSwPackages (structure called OutputGetSwPackages) **/
class Serializer_Output_GetSwPackages : public ::com::serializer::ISerializer<OutputGetSwPackages>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSwPackages_swpackage_info arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSwPackages* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->swpackage_info));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSwPackages* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->swpackage_info));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->swpackage_info))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSwPackages" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSwPackages : public ::com::serializer::IDeserializer<OutputGetSwPackages>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSwPackages_swpackage_info arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSwPackages* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->swpackage_info), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSwPackages" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for TransferStart (structure called OutputTransferStart) **/
class Serializer_Output_TransferStart : public ::com::serializer::ISerializer<OutputTransferStart>{
//Argument-Serializer classes as member-variables:
    Serializer_TransferStart_transfer_id arg0s;
    Serializer_TransferStart_BlockSize arg1s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputTransferStart* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->transfer_id));
        size += arg1s.computeSerializedSize(&(objectp->BlockSize));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputTransferStart* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->transfer_id));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->transfer_id))))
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
        length = arg1s.computeSerializedSize(&(objectp->BlockSize));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg1s.serialize(targetbuffer, length, &(objectp->BlockSize))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputTransferStart" << std::endl;

        return true;
    }
};

class Deserializer_Output_TransferStart : public ::com::serializer::IDeserializer<OutputTransferStart>{
//Argument-Deserializer classes as member-variables:
    Deserializer_TransferStart_transfer_id arg0d;
    Deserializer_TransferStart_BlockSize arg1d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputTransferStart* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->transfer_id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!arg1d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->BlockSize), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputTransferStart" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for TransferVehiclePackage (structure called OutputTransferVehiclePackage) **/
class Serializer_Output_TransferVehiclePackage : public ::com::serializer::ISerializer<OutputTransferVehiclePackage>{
//Argument-Serializer classes as member-variables:
    Serializer_TransferVehiclePackage_transfer_id arg0s;
    Serializer_TransferVehiclePackage_block_size arg1s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputTransferVehiclePackage* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->transfer_id));
        size += arg1s.computeSerializedSize(&(objectp->block_size));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputTransferVehiclePackage* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->transfer_id));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->transfer_id))))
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
        length = arg1s.computeSerializedSize(&(objectp->block_size));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg1s.serialize(targetbuffer, length, &(objectp->block_size))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputTransferVehiclePackage" << std::endl;

        return true;
    }
};

class Deserializer_Output_TransferVehiclePackage : public ::com::serializer::IDeserializer<OutputTransferVehiclePackage>{
//Argument-Deserializer classes as member-variables:
    Deserializer_TransferVehiclePackage_transfer_id arg0d;
    Deserializer_TransferVehiclePackage_block_size arg1d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputTransferVehiclePackage* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->transfer_id), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!arg1d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->block_size), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputTransferVehiclePackage" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for TransferData (structure called OutputTransferData) **/
class Serializer_Output_TransferData : public ::com::serializer::ISerializer<OutputTransferData>{
//Argument-Serializer classes as member-variables:
    Serializer_TransferData_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputTransferData* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputTransferData* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputTransferData" << std::endl;

        return true;
    }
};

class Deserializer_Output_TransferData : public ::com::serializer::IDeserializer<OutputTransferData>{
//Argument-Deserializer classes as member-variables:
    Deserializer_TransferData_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputTransferData* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputTransferData" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for TransferExit (structure called OutputTransferExit) **/
class Serializer_Output_TransferExit : public ::com::serializer::ISerializer<OutputTransferExit>{
//Argument-Serializer classes as member-variables:
    Serializer_TransferExit_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputTransferExit* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputTransferExit* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputTransferExit" << std::endl;

        return true;
    }
};

class Deserializer_Output_TransferExit : public ::com::serializer::IDeserializer<OutputTransferExit>{
//Argument-Deserializer classes as member-variables:
    Deserializer_TransferExit_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputTransferExit* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputTransferExit" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for DeleteTransfer (structure called OutputDeleteTransfer) **/
class Serializer_Output_DeleteTransfer : public ::com::serializer::ISerializer<OutputDeleteTransfer>{
//Argument-Serializer classes as member-variables:
    Serializer_DeleteTransfer_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputDeleteTransfer* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputDeleteTransfer* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputDeleteTransfer" << std::endl;

        return true;
    }
};

class Deserializer_Output_DeleteTransfer : public ::com::serializer::IDeserializer<OutputDeleteTransfer>{
//Argument-Deserializer classes as member-variables:
    Deserializer_DeleteTransfer_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputDeleteTransfer* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputDeleteTransfer" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for Cancel (structure called OutputCancel) **/
class Serializer_Output_Cancel : public ::com::serializer::ISerializer<OutputCancel>{
//Argument-Serializer classes as member-variables:
    Serializer_Cancel_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputCancel* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputCancel* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputCancel" << std::endl;

        return true;
    }
};

class Deserializer_Output_Cancel : public ::com::serializer::IDeserializer<OutputCancel>{
//Argument-Deserializer classes as member-variables:
    Deserializer_Cancel_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputCancel* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputCancel" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetCampaignHistory (structure called OutputGetCampaignHistory) **/
class Serializer_Output_GetCampaignHistory : public ::com::serializer::ISerializer<OutputGetCampaignHistory>{
//Argument-Serializer classes as member-variables:
    Serializer_GetCampaignHistory_CampaignHistory arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetCampaignHistory* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->CampaignHistory));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetCampaignHistory* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->CampaignHistory));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->CampaignHistory))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetCampaignHistory" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetCampaignHistory : public ::com::serializer::IDeserializer<OutputGetCampaignHistory>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetCampaignHistory_CampaignHistory arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetCampaignHistory* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->CampaignHistory), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetCampaignHistory" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetUpgradeResult (structure called OutputGetUpgradeResult) **/
class Serializer_Output_GetUpgradeResult : public ::com::serializer::ISerializer<OutputGetUpgradeResult>{
//Argument-Serializer classes as member-variables:
    Serializer_GetUpgradeResult_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetUpgradeResult* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetUpgradeResult* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetUpgradeResult" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetUpgradeResult : public ::com::serializer::IDeserializer<OutputGetUpgradeResult>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetUpgradeResult_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetUpgradeResult* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetUpgradeResult" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for Activate (structure called OutputActivate) **/
class Serializer_Output_Activate : public ::com::serializer::ISerializer<OutputActivate>{
//Argument-Serializer classes as member-variables:
    Serializer_Activate_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputActivate* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputActivate* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputActivate" << std::endl;

        return true;
    }
};

class Deserializer_Output_Activate : public ::com::serializer::IDeserializer<OutputActivate>{
//Argument-Deserializer classes as member-variables:
    Deserializer_Activate_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputActivate* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputActivate" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for Revert (structure called OutputRevert) **/
class Serializer_Output_Revert : public ::com::serializer::ISerializer<OutputRevert>{
//Argument-Serializer classes as member-variables:
    Serializer_Revert_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputRevert* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputRevert* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputRevert" << std::endl;

        return true;
    }
};

class Deserializer_Output_Revert : public ::com::serializer::IDeserializer<OutputRevert>{
//Argument-Deserializer classes as member-variables:
    Deserializer_Revert_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputRevert* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputRevert" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for Rollback (structure called OutputRollback) **/
class Serializer_Output_Rollback : public ::com::serializer::ISerializer<OutputRollback>{
//Argument-Serializer classes as member-variables:
    Serializer_Rollback_error_code arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputRollback* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->error_code));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputRollback* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputRollback" << std::endl;

        return true;
    }
};

class Deserializer_Output_Rollback : public ::com::serializer::IDeserializer<OutputRollback>{
//Argument-Deserializer classes as member-variables:
    Deserializer_Rollback_error_code arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputRollback* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputRollback" << std::endl;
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
//_____________________________________
// Serializer for SafetyState

class Serializer_SafetyState : public ::com::serializer::ISerializer<SafetyStatesVectorType>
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

class Deserializer_SafetyState : public ::com::serializer::IDeserializer<SafetyStatesVectorType>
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
// Serializer for TransferState

class Serializer_TransferState : public ::com::serializer::ISerializer<TransferStateType>
{
public:
         



//VALUE of type TransferStateType with value type TransferStateType  
    
    uint32_t computeSerializedSize(const TransferStateType* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(TransferStateType));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const TransferStateType* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(TransferStateType));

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

        //only for debugging std::cout<< "SERIALIZE"<<"TransferStateType"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for TransferState

class Deserializer_TransferState : public ::com::serializer::IDeserializer<TransferStateType>
{
public:
         



//VALUE of type TransferStateType with value type TransferStateType  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, TransferStateType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(TransferStateType));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "TransferStateType" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for RequestedPackage

class Serializer_RequestedPackage : public ::com::serializer::ISerializer<SwNameVersionType>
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





//STRING of type string  

    //STRUCTURE of type SwNameVersionType
    uint32_t computeSerializedSize(const SwNameVersionType* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Name));  //TYPE_REFERENCE
        length = length + computeSerializedSize(&(objectp->Version));  //TYPE_REFERENCE
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SwNameVersionType* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize TYPE_REFERENCE of type SwNameType
        length = computeSerializedSize(&(objectp->Name));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Name))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Name"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize TYPE_REFERENCE of type StrongRevisionLabelString
        length = computeSerializedSize(&(objectp->Version));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Version))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Version"<<good<<std::endl;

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
// Deserializer for RequestedPackage

class Deserializer_RequestedPackage : public ::com::serializer::IDeserializer<SwNameVersionType>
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




//STRING of type string  
    //STRUCTURE of type SwNameVersionType
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SwNameVersionType* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Name), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Version), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SwNameVersionType" << std::endl;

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
} // namespace vehiclepackagemanagement
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara


#endif //SERVICE_VEHICLEPACKAGEMANAGEMENT_SERIALIZER_HPP_INCLUDED
