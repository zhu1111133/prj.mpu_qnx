#ifndef _FDBUS_SOMEIP_H_
#define _FDBUS_SOMEIP_H_

#include <cstdint>

#include "gmock/gmock.h"


namespace fdbsomeip
{

class IDT_AlmDtcEventObj
{
public:
    uint16_t DTE_almUnitId; //IDT_AlmUnitId
    uint8_t DTE_almDtcHighByte; //IDT_AlmDtcHighByte
    uint8_t DTE_almDtcMiddleByte; //IDT_AlmDtcMiddleByte
    uint8_t DTE_almDtcLowByte; //IDT_AlmDtcLowByte
    uint8_t DTE_almDtcStatus; //IDT_AlmDtcStatus

    // void serialize(CFdbSimpleSerializer &serializer) const override
    // {
    //     serializer
    //         << DTE_almUnitId
    //         << DTE_almDtcHighByte
    //         << DTE_almDtcMiddleByte
    //         << DTE_almDtcLowByte
    //         << DTE_almDtcStatus
    //     ;
    // }
    // void deserialize(CFdbSimpleDeserializer &deserializer) override
    // {
    //     deserializer
    //         >> DTE_almUnitId
    //         >> DTE_almDtcHighByte
    //         >> DTE_almDtcMiddleByte
    //         >> DTE_almDtcLowByte
    //         >> DTE_almDtcStatus
    //     ;
    // }
};

class IDT_AlmDtcEventObjArray
{
public:
    MOCK_METHOD(void, Add, (IDT_AlmDtcEventObj obj));
};

class IDT_UpdateAlmDtcRecord
{
public:
    IDT_AlmDtcEventObjArray DTE_almDtcEventObjArray;
    uint16_t DTE_updateAlmDtcCallerId;
};

class IDT_ADAS_strt_SensorSt
{
public:
    uint8_t DTE_ADASSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FLCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FLCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_FRCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FRCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_RLCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_RLCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_RRCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_RRCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_RearCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_RearCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_FrontFarCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FrontFarCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_FrontNearCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FrontNearCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_MainLidarSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_MainLidarCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_FLLidarSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FLLidarCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_FRLidarSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_FRLidarCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_SVSFrontCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_SVSLeftCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_SVSRightCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_SVSRearCameraSysSts; //IDT_Gen_enum_SystemSts
    uint8_t DTE_SVSFrontCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_SVSLeftCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_SVSRightCameraCalSts; //IDT_Gen_enum_CalibrationSts
    uint8_t DTE_SVSRearCameraCalSts; //IDT_Gen_enum_CalibrationSts
};

} // fdbsomeip

#endif // _FDBUS_SOMEIP_H_