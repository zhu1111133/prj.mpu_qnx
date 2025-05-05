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
 * \\file  sysinfointerface_serializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief    Header File for service specific serializer
 *
 */

#ifndef COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_SERIALIZER_HPP_INCLUDED

#include "com/bosch/wave3/sysinfo/sysinfointerface_common.h"

#include "serializer/SerializerUtils.hpp"
#include "serializer/IDeserializer.hpp"
#include "serializer/ISerializer.hpp"

#include <cstring>


#define LENGTH_FIELD_SIZE 4

namespace com {
namespace bosch {
namespace wave3 {
namespace sysinfo {
namespace sysinfointerface_SD {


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
//_____________________________________
// Serializer for SysInfoEvent

class Serializer_SysInfoEvent : public ::com::serializer::ISerializer<SysInfo>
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





//STRING of type string  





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





//VALUE of type uint32_t with value type uint32_t  





//VALUE of type uint32_t with value type uint32_t  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  

    //STRUCTURE of type SysInfo
    uint32_t computeSerializedSize(const SysInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->socVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->mcuVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->mcuVersion_slave));  //STRING
        length = length + computeSerializedSize(&(objectp->socBoardId));  //VALUE
        length = length + computeSerializedSize(&(objectp->mcuBoardId));  //VALUE
        length = length + computeSerializedSize(&(objectp->mcuBoardId_slave));  //VALUE
        length = length + computeSerializedSize(&(objectp->manufacturerLogisticSoftwarePartNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->manufacturerEcuSoftwareVersionNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->systemSupplierIdentifier));  //STRING
        length = length + computeSerializedSize(&(objectp->bootloaderVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->bootloaderVersion_slave));  //STRING
        length = length + computeSerializedSize(&(objectp->hardwareNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->pcba_dmc));  //STRING
        length = length + computeSerializedSize(&(objectp->pcba_dmc_slave));  //STRING
        length = length + computeSerializedSize(&(objectp->socVariant));  //STRING
        length = length + computeSerializedSize(&(objectp->versionHDMap));  //STRING
        length = length + computeSerializedSize(&(objectp->internalBuildId));  //STRING
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->socVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->socVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->mcuVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->mcuVersion_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuVersion_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->socBoardId));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socBoardId"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->socBoardId))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socBoardId"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->mcuBoardId));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuBoardId))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->mcuBoardId_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuBoardId_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->manufacturerLogisticSoftwarePartNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerLogisticSoftwarePartNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->manufacturerLogisticSoftwarePartNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerLogisticSoftwarePartNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->manufacturerEcuSoftwareVersionNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerEcuSoftwareVersionNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->manufacturerEcuSoftwareVersionNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerEcuSoftwareVersionNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->systemSupplierIdentifier));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"systemSupplierIdentifier"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->systemSupplierIdentifier))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"systemSupplierIdentifier"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->bootloaderVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->bootloaderVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->bootloaderVersion_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->bootloaderVersion_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->hardwareNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hardwareNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->hardwareNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hardwareNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->pcba_dmc));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->pcba_dmc))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->pcba_dmc_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->pcba_dmc_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->socVariant));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVariant"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->socVariant))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVariant"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->versionHDMap));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"versionHDMap"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->versionHDMap))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"versionHDMap"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->internalBuildId));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"internalBuildId"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->internalBuildId))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"internalBuildId"<<good<<std::endl;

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
// Deserializer for SysInfoEvent

class Deserializer_SysInfoEvent : public ::com::serializer::IDeserializer<SysInfo>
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




//STRING of type string  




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




//VALUE of type uint32_t with value type uint32_t  




//VALUE of type uint32_t with value type uint32_t  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  
    //STRUCTURE of type SysInfo
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfo* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->socVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuVersion_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->socBoardId), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuBoardId), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuBoardId_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->manufacturerLogisticSoftwarePartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->manufacturerEcuSoftwareVersionNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->systemSupplierIdentifier), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->bootloaderVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->bootloaderVersion_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->hardwareNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->pcba_dmc), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->pcba_dmc_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->socVariant), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->versionHDMap), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->internalBuildId), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SysInfo" << std::endl;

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
// METHODS
//
//_____________________________________
// Serializer for sysinfo

class Serializer_GetSysInfo_sysinfo : public ::com::serializer::ISerializer<SysInfo>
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





//STRING of type string  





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





//VALUE of type uint32_t with value type uint32_t  





//VALUE of type uint32_t with value type uint32_t  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  

    //STRUCTURE of type SysInfo
    uint32_t computeSerializedSize(const SysInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->socVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->mcuVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->mcuVersion_slave));  //STRING
        length = length + computeSerializedSize(&(objectp->socBoardId));  //VALUE
        length = length + computeSerializedSize(&(objectp->mcuBoardId));  //VALUE
        length = length + computeSerializedSize(&(objectp->mcuBoardId_slave));  //VALUE
        length = length + computeSerializedSize(&(objectp->manufacturerLogisticSoftwarePartNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->manufacturerEcuSoftwareVersionNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->systemSupplierIdentifier));  //STRING
        length = length + computeSerializedSize(&(objectp->bootloaderVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->bootloaderVersion_slave));  //STRING
        length = length + computeSerializedSize(&(objectp->hardwareNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->pcba_dmc));  //STRING
        length = length + computeSerializedSize(&(objectp->pcba_dmc_slave));  //STRING
        length = length + computeSerializedSize(&(objectp->socVariant));  //STRING
        length = length + computeSerializedSize(&(objectp->versionHDMap));  //STRING
        length = length + computeSerializedSize(&(objectp->internalBuildId));  //STRING
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->socVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->socVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->mcuVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->mcuVersion_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuVersion_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuVersion_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->socBoardId));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socBoardId"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->socBoardId))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socBoardId"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->mcuBoardId));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuBoardId))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize VALUE of type uint32_t
        length = computeSerializedSize(&(objectp->mcuBoardId_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->mcuBoardId_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"mcuBoardId_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->manufacturerLogisticSoftwarePartNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerLogisticSoftwarePartNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->manufacturerLogisticSoftwarePartNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerLogisticSoftwarePartNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->manufacturerEcuSoftwareVersionNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerEcuSoftwareVersionNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->manufacturerEcuSoftwareVersionNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"manufacturerEcuSoftwareVersionNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->systemSupplierIdentifier));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"systemSupplierIdentifier"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->systemSupplierIdentifier))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"systemSupplierIdentifier"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->bootloaderVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->bootloaderVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->bootloaderVersion_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->bootloaderVersion_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"bootloaderVersion_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->hardwareNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hardwareNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->hardwareNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"hardwareNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->pcba_dmc));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->pcba_dmc))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->pcba_dmc_slave));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc_slave"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->pcba_dmc_slave))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"pcba_dmc_slave"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->socVariant));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVariant"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->socVariant))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"socVariant"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->versionHDMap));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"versionHDMap"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->versionHDMap))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"versionHDMap"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->internalBuildId));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"internalBuildId"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->internalBuildId))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"internalBuildId"<<good<<std::endl;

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
// Deserializer for sysinfo

class Deserializer_GetSysInfo_sysinfo : public ::com::serializer::IDeserializer<SysInfo>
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




//STRING of type string  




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




//VALUE of type uint32_t with value type uint32_t  




//VALUE of type uint32_t with value type uint32_t  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  
    //STRUCTURE of type SysInfo
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfo* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->socVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuVersion_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->socBoardId), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuBoardId), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->mcuBoardId_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->manufacturerLogisticSoftwarePartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->manufacturerEcuSoftwareVersionNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->systemSupplierIdentifier), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->bootloaderVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->bootloaderVersion_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->hardwareNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->pcba_dmc), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->pcba_dmc_slave), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->socVariant), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->versionHDMap), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->internalBuildId), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "SysInfo" << std::endl;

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
// Serializer for sparePartNumber

class Serializer_GetSparePartNumber_sparePartNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for sparePartNumber

class Deserializer_GetSparePartNumber_sparePartNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for sparePartNumber

class Serializer_SetSparePartNumber_sparePartNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for sparePartNumber

class Deserializer_SetSparePartNumber_sparePartNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetSparePartNumber_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetSparePartNumber_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for softwarePartNumber

class Serializer_GetSoftwarePartNumber_softwarePartNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for softwarePartNumber

class Deserializer_GetSoftwarePartNumber_softwarePartNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for softwarePartNumber

class Serializer_SetSoftwarePartNumber_softwarePartNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for softwarePartNumber

class Deserializer_SetSoftwarePartNumber_softwarePartNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetSoftwarePartNumber_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetSoftwarePartNumber_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for ecuSerialNumber

class Serializer_GetEcuSerialNumber_ecuSerialNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for ecuSerialNumber

class Deserializer_GetEcuSerialNumber_ecuSerialNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for ecuSerialNumber

class Serializer_SetEcuSerialNumber_ecuSerialNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for ecuSerialNumber

class Deserializer_SetEcuSerialNumber_ecuSerialNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetEcuSerialNumber_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetEcuSerialNumber_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for vinDataIdentifier

class Serializer_GetVinDataIdentifier_vinDataIdentifier : public ::com::serializer::ISerializer<string>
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
// Deserializer for vinDataIdentifier

class Deserializer_GetVinDataIdentifier_vinDataIdentifier : public ::com::serializer::IDeserializer<string>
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
// Serializer for vinDataIdentifier

class Serializer_SetVinDataIdentifier_vinDataIdentifier : public ::com::serializer::ISerializer<string>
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
// Deserializer for vinDataIdentifier

class Deserializer_SetVinDataIdentifier_vinDataIdentifier : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetVinDataIdentifier_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetVinDataIdentifier_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for productPartNumber

class Serializer_GetProductPartNumber_productPartNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for productPartNumber

class Deserializer_GetProductPartNumber_productPartNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for productPartNumber

class Serializer_SetProductPartNumber_productPartNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for productPartNumber

class Deserializer_SetProductPartNumber_productPartNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetProductPartNumber_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetProductPartNumber_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for productSerialNumber

class Serializer_GetProductSerialNumber_productSerialNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for productSerialNumber

class Deserializer_GetProductSerialNumber_productSerialNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for productSerialNumber

class Serializer_SetProductSerialNumber_productSerialNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for productSerialNumber

class Deserializer_SetProductSerialNumber_productSerialNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetProductSerialNumber_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetProductSerialNumber_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for hardwareNumber

class Serializer_GetHardwareNumber_hardwareNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for hardwareNumber

class Deserializer_GetHardwareNumber_hardwareNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for hardwareNumber

class Serializer_SetHardwareNumber_hardwareNumber : public ::com::serializer::ISerializer<string>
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
// Deserializer for hardwareNumber

class Deserializer_SetHardwareNumber_hardwareNumber : public ::com::serializer::IDeserializer<string>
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
// Serializer for result

class Serializer_SetHardwareNumber_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetHardwareNumber_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for DID

class Serializer_GetByDID_DID : public ::com::serializer::ISerializer<string>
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
// Deserializer for DID

class Deserializer_GetByDID_DID : public ::com::serializer::IDeserializer<string>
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
// Serializer for dataUnion

class Serializer_GetByDID_dataUnion : public ::com::serializer::ISerializer<UNION_Type>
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
    //VARIANT with template type string, uint8_vec
    
    uint32_t computeSerializedSize(const ara::core::Variant<string, uint8_vec>* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeUnionLengthField + sizeUnionTypeField;
        
        // +1 because we need to satisfy SWS_CM_10098
        size_t actualType = objectp->index() + 1U;
        
        // According to the documentation, a variant always have a set value. To denote that a variant is 
        // unset, the approach is to use on template 0 boost::blank(monostate), but i dont think boost::blank 
        // is available in adaptive studio
        
        if(actualType == 1U)
        {
            length += computeSerializedSize(objectp->get<string>());
        }
        if(actualType == 2U)
        {
            length += computeSerializedSize(objectp->get<uint8_vec>());
        }
        
        return length;
    }
    
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Variant<string, uint8_vec>* objectp){
        static_cast<void>(objectp);
        // +1 because we need to satisfy SWS_CM_10098
        uint32_t actualType = static_cast<uint32_t>(objectp->index()) + 1U;
        uint32_t length = 0U;
        const uint32_t sizeOfVariantHeader = sizeUnionLengthField + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; targetbuffer to small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        // We are not adding padding as mentioned in SWS_CM_10099 because it is not clear
        // how this should work with boost variant. For eg: how should padding work if we have
        // a variant<uint32_t, string> ?
        if(actualType == 1U)
        {
            auto actualTypePtr = objectp->get<string>();
            length += computeSerializedSize(actualTypePtr);
            if(!serialize(&targetbuffer[sizeOfVariantHeader], maxsize - sizeOfVariantHeader, actualTypePtr))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        if(actualType == 2U)
        {
            auto actualTypePtr = objectp->get<uint8_vec>();
            length += computeSerializedSize(actualTypePtr);
            if(!serialize(&targetbuffer[sizeOfVariantHeader], maxsize - sizeOfVariantHeader, actualTypePtr))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        if (length > (0xFFFFFFFFUL >> (32U - (sizeUnionLengthField * 8U))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Lenght field is too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        writeLengthField(sizeUnionLengthField, length, targetbuffer);
        targetbuffer += sizeUnionLengthField;
        writeLengthField(sizeUnionTypeField, actualType, targetbuffer);

        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for dataUnion

class Deserializer_GetByDID_dataUnion : public ::com::serializer::IDeserializer<UNION_Type>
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
    //VARIANT with template type string, uint8_vec
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Variant<string, uint8_vec>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readLength = 0U;
        uint32_t actualType = 0U;
        uint32_t variantLength = 0U;
        const uint32_t sizeOfVariantHeader = sizeUnionLengthField + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > length)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; receivebuffer to small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        readLengthField(sizeUnionLengthField, variantLength, receivebuffer);
        receivebuffer += sizeUnionLengthField;
        readLength += sizeUnionLengthField;

        readLengthField(sizeUnionTypeField, actualType, receivebuffer);
        receivebuffer += sizeUnionTypeField;
        readLength += sizeUnionTypeField;
        
        // Boost does not support valueless Variant, so SWS_CM_10251 is not fulfilled
        if(actualType == 0U)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; NULL Type not supported"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        // Check if actualType is in template range
        if(actualType > 2U)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; index is not in template range"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        // We are not handling padding as mentioned in SWS_CM_10099 because it is not clear
        // how this should work with boost variant. For eg: how should padding work if we have
        // a variant<uint32_t, string> ?
        if(actualType == 1U)
        {
            string tmp;
            uint32_t subreadbytes = 0U;
            if(!deserialize(receivebuffer, length - sizeOfVariantHeader, &tmp, &subreadbytes))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            *objectp = std::move(tmp);
            readLength += subreadbytes;
        }
        if(actualType == 2U)
        {
            uint8_vec tmp;
            uint32_t subreadbytes = 0U;
            if(!deserialize(receivebuffer, length - sizeOfVariantHeader, &tmp, &subreadbytes))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            *objectp = std::move(tmp);
            readLength += subreadbytes;
        }
        
        // According to SWS_CM_10227 and SWS_CM_10099, a deserialization with less than variantLength is allowed
        if((readLength - sizeOfVariantHeader) > variantLength)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Read Length missmatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        *readbytes = sizeOfVariantHeader + variantLength;
    
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for DID

class Serializer_SetByDID_DID : public ::com::serializer::ISerializer<string>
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
// Deserializer for DID

class Deserializer_SetByDID_DID : public ::com::serializer::IDeserializer<string>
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
// Serializer for dataUnion

class Serializer_SetByDID_dataUnion : public ::com::serializer::ISerializer<UNION_Type>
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
    //VARIANT with template type string, uint8_vec
    
    uint32_t computeSerializedSize(const ara::core::Variant<string, uint8_vec>* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeUnionLengthField + sizeUnionTypeField;
        
        // +1 because we need to satisfy SWS_CM_10098
        size_t actualType = objectp->index() + 1U;
        
        // According to the documentation, a variant always have a set value. To denote that a variant is 
        // unset, the approach is to use on template 0 boost::blank(monostate), but i dont think boost::blank 
        // is available in adaptive studio
        
        if(actualType == 1U)
        {
            length += computeSerializedSize(objectp->get<string>());
        }
        if(actualType == 2U)
        {
            length += computeSerializedSize(objectp->get<uint8_vec>());
        }
        
        return length;
    }
    
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const ara::core::Variant<string, uint8_vec>* objectp){
        static_cast<void>(objectp);
        // +1 because we need to satisfy SWS_CM_10098
        uint32_t actualType = static_cast<uint32_t>(objectp->index()) + 1U;
        uint32_t length = 0U;
        const uint32_t sizeOfVariantHeader = sizeUnionLengthField + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; targetbuffer to small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        // We are not adding padding as mentioned in SWS_CM_10099 because it is not clear
        // how this should work with boost variant. For eg: how should padding work if we have
        // a variant<uint32_t, string> ?
        if(actualType == 1U)
        {
            auto actualTypePtr = objectp->get<string>();
            length += computeSerializedSize(actualTypePtr);
            if(!serialize(&targetbuffer[sizeOfVariantHeader], maxsize - sizeOfVariantHeader, actualTypePtr))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        if(actualType == 2U)
        {
            auto actualTypePtr = objectp->get<uint8_vec>();
            length += computeSerializedSize(actualTypePtr);
            if(!serialize(&targetbuffer[sizeOfVariantHeader], maxsize - sizeOfVariantHeader, actualTypePtr))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
        }
        
        if (length > (0xFFFFFFFFUL >> (32U - (sizeUnionLengthField * 8U))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Lenght field is too small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        writeLengthField(sizeUnionLengthField, length, targetbuffer);
        targetbuffer += sizeUnionLengthField;
        writeLengthField(sizeUnionTypeField, actualType, targetbuffer);

        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Deserializer for dataUnion

class Deserializer_SetByDID_dataUnion : public ::com::serializer::IDeserializer<UNION_Type>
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
    //VARIANT with template type string, uint8_vec
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, ara::core::Variant<string, uint8_vec>* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readLength = 0U;
        uint32_t actualType = 0U;
        uint32_t variantLength = 0U;
        const uint32_t sizeOfVariantHeader = sizeUnionLengthField + sizeUnionTypeField;
        
        if(sizeOfVariantHeader > length)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; receivebuffer to small"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }

        readLengthField(sizeUnionLengthField, variantLength, receivebuffer);
        receivebuffer += sizeUnionLengthField;
        readLength += sizeUnionLengthField;

        readLengthField(sizeUnionTypeField, actualType, receivebuffer);
        receivebuffer += sizeUnionTypeField;
        readLength += sizeUnionTypeField;
        
        // Boost does not support valueless Variant, so SWS_CM_10251 is not fulfilled
        if(actualType == 0U)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; NULL Type not supported"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        // Check if actualType is in template range
        if(actualType > 2U)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; index is not in template range"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        // We are not handling padding as mentioned in SWS_CM_10099 because it is not clear
        // how this should work with boost variant. For eg: how should padding work if we have
        // a variant<uint32_t, string> ?
        if(actualType == 1U)
        {
            string tmp;
            uint32_t subreadbytes = 0U;
            if(!deserialize(receivebuffer, length - sizeOfVariantHeader, &tmp, &subreadbytes))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            *objectp = std::move(tmp);
            readLength += subreadbytes;
        }
        if(actualType == 2U)
        {
            uint8_vec tmp;
            uint32_t subreadbytes = 0U;
            if(!deserialize(receivebuffer, length - sizeOfVariantHeader, &tmp, &subreadbytes))
            {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
                return false;
            }
            *objectp = std::move(tmp);
            readLength += subreadbytes;
        }
        
        // According to SWS_CM_10227 and SWS_CM_10099, a deserialization with less than variantLength is allowed
        if((readLength - sizeOfVariantHeader) > variantLength)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed; Read Length missmatch"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        
        *readbytes = sizeOfVariantHeader + variantLength;
    
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for result

class Serializer_SetByDID_result : public ::com::serializer::ISerializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  
    
    uint32_t computeSerializedSize(const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t length = 0U;

        //value length
        length = length + static_cast<uint32_t>(sizeof(SysInfoResult));

        return length;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const SysInfoResult* objectp){
        static_cast<void>(objectp);
        uint32_t total_written = 0U;
        bool good = true;
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));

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

        //only for debugging std::cout<< "SERIALIZE"<<"SysInfoResult"<< std::endl;
        return good;
    }

 
};
//_____________________________________
//_____________________________________
// Deserializer for result

class Deserializer_SetByDID_result : public ::com::serializer::IDeserializer<SysInfoResult>
{
public:
         


//VALUE of type SysInfoResult with value type SysInfoResult  

    bool deserialize(const uint8_t* receivebuffer, uint32_t length, SysInfoResult* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        const uint32_t typeSize = static_cast<uint32_t>(sizeof(SysInfoResult));
        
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
        //only for debugging std::cout << "DESERIALIZE " << "SysInfoResult" << std::endl;
        *readbytes = typeSize;
        return true;
    }
 
};
//_____________________________________
//_____________________________________
// Serializer for updateInfo

class Serializer_GetUpdateInfo_updateInfo : public ::com::serializer::ISerializer<UpdateInfo>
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





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  





//STRING of type string  

    //STRUCTURE of type UpdateInfo
    uint32_t computeSerializedSize(const UpdateInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length = sizeStructLengthField;
    
        length = length + computeSerializedSize(&(objectp->Active_sparePartNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Active_ecuSerialNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Active_softwareVersionNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Active_hardwareNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Active_supplierIdentifier));  //STRING
        length = length + computeSerializedSize(&(objectp->Active_bootloaderVersion));  //STRING
        length = length + computeSerializedSize(&(objectp->Inactive_sparePartNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Inactive_ecuSerialNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Inactive_softwareVersionNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Inactive_hardwareNumber));  //STRING
        length = length + computeSerializedSize(&(objectp->Inactive_supplierIdentifier));  //STRING
        length = length + computeSerializedSize(&(objectp->Inactive_bootloaderVersion));  //STRING
        return length;
    }

    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const UpdateInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;
        bool good = true;
        
        uint8_t* lengthfield = targetbuffer;
        

        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Active_sparePartNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_sparePartNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Active_sparePartNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_sparePartNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Active_ecuSerialNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_ecuSerialNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Active_ecuSerialNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_ecuSerialNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Active_softwareVersionNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_softwareVersionNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Active_softwareVersionNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_softwareVersionNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Active_hardwareNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_hardwareNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Active_hardwareNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_hardwareNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Active_supplierIdentifier));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_supplierIdentifier"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Active_supplierIdentifier))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_supplierIdentifier"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Active_bootloaderVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_bootloaderVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Active_bootloaderVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Active_bootloaderVersion"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Inactive_sparePartNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_sparePartNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Inactive_sparePartNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_sparePartNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Inactive_ecuSerialNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_ecuSerialNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Inactive_ecuSerialNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_ecuSerialNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Inactive_softwareVersionNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_softwareVersionNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Inactive_softwareVersionNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_softwareVersionNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Inactive_hardwareNumber));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_hardwareNumber"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Inactive_hardwareNumber))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_hardwareNumber"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Inactive_supplierIdentifier));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_supplierIdentifier"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Inactive_supplierIdentifier))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_supplierIdentifier"<<good<<std::endl;

        targetbuffer += length;
        total_written += length;
        //serialize STRING of type string
        length = computeSerializedSize(&(objectp->Inactive_bootloaderVersion));  //obvious optimization possibility for very deep objects: cache that information
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_bootloaderVersion"<<std::endl;
        if (!(serialize(targetbuffer, length, &(objectp->Inactive_bootloaderVersion))))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        //only for debugging std::cout<< "serialize"<<"Inactive_bootloaderVersion"<<good<<std::endl;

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
// Deserializer for updateInfo

class Deserializer_GetUpdateInfo_updateInfo : public ::com::serializer::IDeserializer<UpdateInfo>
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




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  




//STRING of type string  
    //STRUCTURE of type UpdateInfo
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, UpdateInfo* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        uint32_t structLength = 0U;
        
        
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Active_sparePartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Active_ecuSerialNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Active_softwareVersionNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Active_hardwareNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Active_supplierIdentifier), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Active_bootloaderVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Inactive_sparePartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Inactive_ecuSerialNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Inactive_softwareVersionNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Inactive_hardwareNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Inactive_supplierIdentifier), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        if(!deserialize(&receivebuffer[readlength], length - readlength, &(objectp->Inactive_bootloaderVersion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE STRUCT " << "UpdateInfo" << std::endl;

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
/** Output structure Serializer/Deserializer for GetSysInfo (structure called OutputGetSysInfo) **/
class Serializer_Output_GetSysInfo : public ::com::serializer::ISerializer<OutputGetSysInfo>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSysInfo_sysinfo arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSysInfo* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->sysinfo));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSysInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->sysinfo));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->sysinfo))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSysInfo" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSysInfo : public ::com::serializer::IDeserializer<OutputGetSysInfo>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSysInfo_sysinfo arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSysInfo* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->sysinfo), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSysInfo" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSparePartNumber (structure called OutputGetSparePartNumber) **/
class Serializer_Output_GetSparePartNumber : public ::com::serializer::ISerializer<OutputGetSparePartNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSparePartNumber_sparePartNumber arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSparePartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->sparePartNumber));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSparePartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->sparePartNumber));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->sparePartNumber))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSparePartNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSparePartNumber : public ::com::serializer::IDeserializer<OutputGetSparePartNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSparePartNumber_sparePartNumber arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSparePartNumber* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->sparePartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSparePartNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetSparePartNumber (structure called OutputSetSparePartNumber) **/
class Serializer_Output_SetSparePartNumber : public ::com::serializer::ISerializer<OutputSetSparePartNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_SetSparePartNumber_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetSparePartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetSparePartNumber* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetSparePartNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetSparePartNumber : public ::com::serializer::IDeserializer<OutputSetSparePartNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetSparePartNumber_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetSparePartNumber* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetSparePartNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetSoftwarePartNumber (structure called OutputGetSoftwarePartNumber) **/
class Serializer_Output_GetSoftwarePartNumber : public ::com::serializer::ISerializer<OutputGetSoftwarePartNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_GetSoftwarePartNumber_softwarePartNumber arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetSoftwarePartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->softwarePartNumber));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetSoftwarePartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->softwarePartNumber));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->softwarePartNumber))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetSoftwarePartNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetSoftwarePartNumber : public ::com::serializer::IDeserializer<OutputGetSoftwarePartNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetSoftwarePartNumber_softwarePartNumber arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetSoftwarePartNumber* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->softwarePartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetSoftwarePartNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetSoftwarePartNumber (structure called OutputSetSoftwarePartNumber) **/
class Serializer_Output_SetSoftwarePartNumber : public ::com::serializer::ISerializer<OutputSetSoftwarePartNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_SetSoftwarePartNumber_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetSoftwarePartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetSoftwarePartNumber* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetSoftwarePartNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetSoftwarePartNumber : public ::com::serializer::IDeserializer<OutputSetSoftwarePartNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetSoftwarePartNumber_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetSoftwarePartNumber* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetSoftwarePartNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetEcuSerialNumber (structure called OutputGetEcuSerialNumber) **/
class Serializer_Output_GetEcuSerialNumber : public ::com::serializer::ISerializer<OutputGetEcuSerialNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_GetEcuSerialNumber_ecuSerialNumber arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetEcuSerialNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->ecuSerialNumber));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetEcuSerialNumber* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->ecuSerialNumber));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->ecuSerialNumber))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetEcuSerialNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetEcuSerialNumber : public ::com::serializer::IDeserializer<OutputGetEcuSerialNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetEcuSerialNumber_ecuSerialNumber arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetEcuSerialNumber* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->ecuSerialNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetEcuSerialNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetEcuSerialNumber (structure called OutputSetEcuSerialNumber) **/
class Serializer_Output_SetEcuSerialNumber : public ::com::serializer::ISerializer<OutputSetEcuSerialNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_SetEcuSerialNumber_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetEcuSerialNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetEcuSerialNumber* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetEcuSerialNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetEcuSerialNumber : public ::com::serializer::IDeserializer<OutputSetEcuSerialNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetEcuSerialNumber_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetEcuSerialNumber* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetEcuSerialNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetVinDataIdentifier (structure called OutputGetVinDataIdentifier) **/
class Serializer_Output_GetVinDataIdentifier : public ::com::serializer::ISerializer<OutputGetVinDataIdentifier>{
//Argument-Serializer classes as member-variables:
    Serializer_GetVinDataIdentifier_vinDataIdentifier arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetVinDataIdentifier* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->vinDataIdentifier));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetVinDataIdentifier* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->vinDataIdentifier));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->vinDataIdentifier))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetVinDataIdentifier" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetVinDataIdentifier : public ::com::serializer::IDeserializer<OutputGetVinDataIdentifier>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetVinDataIdentifier_vinDataIdentifier arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetVinDataIdentifier* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->vinDataIdentifier), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetVinDataIdentifier" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetVinDataIdentifier (structure called OutputSetVinDataIdentifier) **/
class Serializer_Output_SetVinDataIdentifier : public ::com::serializer::ISerializer<OutputSetVinDataIdentifier>{
//Argument-Serializer classes as member-variables:
    Serializer_SetVinDataIdentifier_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetVinDataIdentifier* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetVinDataIdentifier* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetVinDataIdentifier" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetVinDataIdentifier : public ::com::serializer::IDeserializer<OutputSetVinDataIdentifier>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetVinDataIdentifier_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetVinDataIdentifier* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetVinDataIdentifier" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetProductPartNumber (structure called OutputGetProductPartNumber) **/
class Serializer_Output_GetProductPartNumber : public ::com::serializer::ISerializer<OutputGetProductPartNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_GetProductPartNumber_productPartNumber arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetProductPartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->productPartNumber));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetProductPartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->productPartNumber));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->productPartNumber))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetProductPartNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetProductPartNumber : public ::com::serializer::IDeserializer<OutputGetProductPartNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetProductPartNumber_productPartNumber arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetProductPartNumber* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->productPartNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetProductPartNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetProductPartNumber (structure called OutputSetProductPartNumber) **/
class Serializer_Output_SetProductPartNumber : public ::com::serializer::ISerializer<OutputSetProductPartNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_SetProductPartNumber_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetProductPartNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetProductPartNumber* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetProductPartNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetProductPartNumber : public ::com::serializer::IDeserializer<OutputSetProductPartNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetProductPartNumber_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetProductPartNumber* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetProductPartNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetProductSerialNumber (structure called OutputGetProductSerialNumber) **/
class Serializer_Output_GetProductSerialNumber : public ::com::serializer::ISerializer<OutputGetProductSerialNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_GetProductSerialNumber_productSerialNumber arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetProductSerialNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->productSerialNumber));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetProductSerialNumber* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->productSerialNumber));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->productSerialNumber))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetProductSerialNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetProductSerialNumber : public ::com::serializer::IDeserializer<OutputGetProductSerialNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetProductSerialNumber_productSerialNumber arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetProductSerialNumber* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->productSerialNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetProductSerialNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetProductSerialNumber (structure called OutputSetProductSerialNumber) **/
class Serializer_Output_SetProductSerialNumber : public ::com::serializer::ISerializer<OutputSetProductSerialNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_SetProductSerialNumber_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetProductSerialNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetProductSerialNumber* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetProductSerialNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetProductSerialNumber : public ::com::serializer::IDeserializer<OutputSetProductSerialNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetProductSerialNumber_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetProductSerialNumber* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetProductSerialNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetHardwareNumber (structure called OutputGetHardwareNumber) **/
class Serializer_Output_GetHardwareNumber : public ::com::serializer::ISerializer<OutputGetHardwareNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_GetHardwareNumber_hardwareNumber arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetHardwareNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->hardwareNumber));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetHardwareNumber* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->hardwareNumber));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->hardwareNumber))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetHardwareNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetHardwareNumber : public ::com::serializer::IDeserializer<OutputGetHardwareNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetHardwareNumber_hardwareNumber arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetHardwareNumber* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->hardwareNumber), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetHardwareNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetHardwareNumber (structure called OutputSetHardwareNumber) **/
class Serializer_Output_SetHardwareNumber : public ::com::serializer::ISerializer<OutputSetHardwareNumber>{
//Argument-Serializer classes as member-variables:
    Serializer_SetHardwareNumber_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetHardwareNumber* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetHardwareNumber* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetHardwareNumber" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetHardwareNumber : public ::com::serializer::IDeserializer<OutputSetHardwareNumber>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetHardwareNumber_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetHardwareNumber* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetHardwareNumber" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetByDID (structure called OutputGetByDID) **/
class Serializer_Output_GetByDID : public ::com::serializer::ISerializer<OutputGetByDID>{
//Argument-Serializer classes as member-variables:
    Serializer_GetByDID_dataUnion arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetByDID* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->dataUnion));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetByDID* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->dataUnion));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->dataUnion))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetByDID" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetByDID : public ::com::serializer::IDeserializer<OutputGetByDID>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetByDID_dataUnion arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetByDID* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->dataUnion), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetByDID" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for SetByDID (structure called OutputSetByDID) **/
class Serializer_Output_SetByDID : public ::com::serializer::ISerializer<OutputSetByDID>{
//Argument-Serializer classes as member-variables:
    Serializer_SetByDID_result arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputSetByDID* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->result));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputSetByDID* objectp){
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
        //only for debugging std::cout << "SERIALIZE " << "OutputSetByDID" << std::endl;

        return true;
    }
};

class Deserializer_Output_SetByDID : public ::com::serializer::IDeserializer<OutputSetByDID>{
//Argument-Deserializer classes as member-variables:
    Deserializer_SetByDID_result arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputSetByDID* objectp, uint32_t* readbytes){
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
        //only for debugging std::cout << "DESERIALIZE " << "OutputSetByDID" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

/** Output structure Serializer/Deserializer for GetUpdateInfo (structure called OutputGetUpdateInfo) **/
class Serializer_Output_GetUpdateInfo : public ::com::serializer::ISerializer<OutputGetUpdateInfo>{
//Argument-Serializer classes as member-variables:
    Serializer_GetUpdateInfo_updateInfo arg0s;
public:
    //In order to know how much shared memory we have to allocate we have to know how big the serialized object becomes
    uint32_t computeSerializedSize(const OutputGetUpdateInfo* objectp){
        static_cast<void>(objectp);
        uint32_t size = 0U;
        size += arg0s.computeSerializedSize(&(objectp->updateInfo));
        return size;
    }

    //In order to serialize we have to know where to put the serialized data, how much data can be written there
    // and what to serialize; the return value is the success of the serialization (true = success, false = something went wrong)
    bool serialize(uint8_t* targetbuffer, uint32_t maxsize, const OutputGetUpdateInfo* objectp){
        static_cast<void>(objectp);
        uint32_t length;
        uint32_t total_written = 0U;

        length = arg0s.computeSerializedSize(&(objectp->updateInfo));
        if((length + total_written) > maxsize)
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        if (!(arg0s.serialize(targetbuffer, length, &(objectp->updateInfo))))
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
        //only for debugging std::cout << "SERIALIZE " << "OutputGetUpdateInfo" << std::endl;

        return true;
    }
};

class Deserializer_Output_GetUpdateInfo : public ::com::serializer::IDeserializer<OutputGetUpdateInfo>{
//Argument-Deserializer classes as member-variables:
    Deserializer_GetUpdateInfo_updateInfo arg0d;
public:
    //In order to deserialize we have to know where to put the deserialized object and
    //how much data can be read from which buffer
    //the return value is the success of the deserialization (true = success, false = something went wrong)
    //additionally the number of read bytes is written into the uint32_t pointed to by readbytes
    bool deserialize(const uint8_t* receivebuffer, uint32_t length, OutputGetUpdateInfo* objectp, uint32_t* readbytes){
        static_cast<void>(objectp);
        uint32_t readlength = 0U;
        uint32_t subreadbytes = 0U;
        
        if(!arg0d.deserialize(receivebuffer + readlength, length - readlength, &(objectp->updateInfo), &subreadbytes))
        {
            std::cout<< "-----------------------------------------------------------------------------------"<< std::endl; 
            std::cout<< "[Error] - (De-)Serialization failed"<< std::endl;    
            std::cout << "in function: " << std::endl;
            std::cout << __PRETTY_FUNCTION__ << std::endl;
            std::cout << "-----------------------------------------------------------------------------------"<< std::endl;
            return false;
        }
        readlength += subreadbytes;
        //only for debugging std::cout << "DESERIALIZE " << "OutputGetUpdateInfo" << std::endl;
        *readbytes = readlength;
        return true;
    }
};

//_____________________________________________________________________________
// Fields
//
} // namespace sysinfointerface
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com


#endif //SERVICE_SYSINFOINTERFACE_SERIALIZER_HPP_INCLUDED
