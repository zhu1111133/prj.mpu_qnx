#ifndef __VEHICLE_CONFIGURATION__H__
#define __VEHICLE_CONFIGURATION__H__
#define VEHICLE_CONFIGURATION_VERSION  2.7
// Reference
//https://sites.inside-share4.bosch.com/sites/154667/_layouts/15/WopiFrame.aspx?sourcedoc=%7B0F2A5318-2A01-41AA-AC1D-2795ED1B0905%7D&file=E0X%20ADCC%20diagnostic%20requiremet%20investigation%20list_V2.7_20240105_BOSCH%20.XLSX&action=default&CT=1706885213317&OR=DocLibClassicUI
//vehicle configuration
//#define VC_LCM_STATUS(ptr)						((*((unsigned char*)ptr+3) >> 2) & 0x1 )
#define VC_ASU_ECAS_STATUS(ptr)					((*((unsigned char*)(ptr)+5) >> 1) & 0x1 )
#define VC_PURE_ELECTRIC_RANGE(ptr)				((*((unsigned char*)(ptr)+26) >> 4) & 0x7 )
#define VC_DRIVE_MODE(ptr)						((*((unsigned char*)(ptr)+34) >> 2) & 0x7 )
#define VC_LANE_DEPARTURE_WARN(ptr)				((*((unsigned char*)(ptr)+34) >> 7) & 0x1 )
#define VC_LANE_DEPARTURE_SUPPRESSION(ptr)		((*((unsigned char*)(ptr)+35)) & 0x1 )
#define VC_LANE_KEEPING_SYSTEM(ptr)				((*((unsigned char*)(ptr)+35) >> 1) & 0x3 )
#define VC_INTEGRATED_CRUISE_ASSIST(ptr)		((*((unsigned char*)(ptr)+35) >> 3) & 0x1 )
#define VC_DCLC(ptr)							((*((unsigned char*)(ptr)+35) >> 4) & 0x1 )
#define VC_H_NOP(ptr)							((*((unsigned char*)(ptr)+35) >> 5) & 0x1 )
#define VC_U_NOP(ptr)							((*((unsigned char*)(ptr)+35) >> 6) & 0x1 )
#define VC_TSR(ptr)								((*((unsigned char*)(ptr)+35) >> 7) & 0x1 )
#define VC_APA(ptr)								((*((unsigned char*)(ptr)+36)) & 0x7 )
#define VC_AMPA(ptr)							((*((unsigned char*)(ptr)+36) >> 3) & 0x1 )
#define VC_TRACKING_REVERSING(ptr)				((*((unsigned char*)(ptr)+36) >> 4) & 0x1 )
#define VC_MEB(ptr)								((*((unsigned char*)(ptr)+36) >> 6) & 0x1 )
#define VC_FSRA(ptr)							((*((unsigned char*)(ptr)+36) >> 7) & 0x1 )
#define VC_AEB(ptr)								((*((unsigned char*)(ptr)+37) >> 3) & 0xf )
#define VC_MODE_CODE(ptr)						((*((unsigned char*)(ptr)+46)) & 0xff )
#define VC_EOX_PLATFORM(ptr)					((*((unsigned char*)(ptr)+62)) & 0x1 )
#define VC_ADCC(ptr)							((*((unsigned char*)(ptr)+62) >> 1) & 0x1f )
#define VC_DRIVE_POWER_MODE(ptr)				((*((unsigned char*)(ptr)+62) >> 6) & 0x3 )
#define VC_FRONT_SUSPENSION_SPRING_MODE(ptr)	((*((unsigned char*)(ptr)+63)) & 0x3 )
#define VC_REAR_SUSPENSION_SPRING_MODE(ptr)		((*((unsigned char*)(ptr)+63) >> 2) & 0x3 )
#define VC_CHASSIS_REDUNDANCY(ptr)				((*((unsigned char*)(ptr)+63) >> 4) & 0x1 )
#define VC_LONG_RANGE_LIDAR(ptr)				((*((unsigned char*)(ptr)+63) >> 5) & 0x1 )
#define VC_BLIND_FILL_LIDAR(ptr)				((*((unsigned char*)(ptr)+63) >> 6) & 0x1 )
#define VC_FRONT_M_WAVE_RADAR(ptr)				((*((unsigned char*)(ptr)+63) >> 7) & 0x1 )
#define VC_TIRE_SPECIFACTION(ptr)				((*((unsigned char*)(ptr)+64)) & 0xff )
#define VC_ANGULAR_M_WAVE_RADAR(ptr)			((*((unsigned char*)(ptr)+65)) & 0x3 )
#define VC_ULTRASONIC_RADAR(ptr)				((*((unsigned char*)(ptr)+65) >> 2) & 0x3 )
#define VC_SURROUND_VIEW(ptr)					((*((unsigned char*)(ptr)+65) >> 4) & 0x7 )
#define VC_AROUND_CAMERA(ptr)					((*((unsigned char*)(ptr)+65) >> 7) & 0x1 )
#define VC_REAR_CAMERA(ptr)						((*((unsigned char*)(ptr)+66)) & 0x1 )
#define VC_FRONT_WIDE_ANGLE_CAMERA(ptr)			((*((unsigned char*)(ptr)+66) >> 1) & 0x1 )
#define VC_FRONT_TELEPHOTO_CAMERA(ptr)			((*((unsigned char*)(ptr)+66) >> 2) & 0x1 )
#define VC_FRONT_INTELLIGENT_CAMERA(ptr)		((*((unsigned char*)(ptr)+66) >> 3) & 0x1 )
#define VC_AUTOPILOT_CENTER(ptr)				((*((unsigned char*)(ptr)+66) >> 4) & 0x3 )
#define VC_HIGH_PRECISION_POSISION_MODULE(ptr)	((*((unsigned char*)(ptr)+66) >> 6) & 0x1 )
#define VC_DMS(ptr)								((*((unsigned char*)(ptr)+66) >> 7) & 0x1 )
#define VC_HOD(ptr)								((*((unsigned char*)(ptr)+67)) & 0x1 )
#define VC_RT_POSITION_SERVICE(ptr)				((*((unsigned char*)(ptr)+67) >> 1) & 0xf )
#define VC_SPEED_LIMITED(ptr)					((*((unsigned char*)(ptr)+94) >> 3) & 0x1 )
#define VC_SMART_LIGHT_CTRL(ptr)				((*((unsigned char*)(ptr)+129) >> 6) & 0x3 )

//vehicle configuration status
//status for 	LCM, 
//		ASU/ECAS,
//		chassis redundancy, 
//		long range lidar, 
//		blind fill lidar, 
//		front millimeter wave radar,
//		around camera
//		rear camera
//		front wide angle camera
//		front telephoto camera
//		high precision possion module
//		DMS
//		HOD
enum vechicle_configuration_status
{
	VC_EXIST, //0x0
	VC_NO_EXIST//0x1
};

//status for EOX platform
enum eox_platform_status
{
	EOX_PLATFORM_Y, //0x0
	EOX_PLATFORM_N //0x1
};

//status for pure electric range
enum pure_electric_range
{
	RANGE_500KM, //0x0
	RANGE_600KM, //0x1
	RANGE_700KM, //0x2
	RANGE_550KM, //0x3
	RANGE_660KM, //0x4
	RANGE_905KM, //0x5
	RANGE_640KM, //0x6
	RANGE_MAX
};

//status for drive mode status
enum drive_mode_status
{
	FRONT_DRIVE, //0x0
	FRONT_REAR_DRIVE, //0x1
	FULL_TIME_FOUR_WHEEL_DRIVE,//0x2
	TIMELY_FOUR_WHEEL_DRIVE, //0x3
	PART_TIME_FOUR_WHEEL_DRIVE,//0x4
	REAR_DRIVE, //0x5
	DRIVE_MODE_MAX //0x6  drive mode >= DRIVE_MODE_MAX should report DTC
};

//status for lane keeping system
enum lane_keeping_system
{
	LANE_KEEPING_Y_AND_EMERGENCY_LANE_KEEPING_N,  //0X00
	LANE_KEEPING_N_AND_EMERGENCY_LANE_KEEPING_N,  //0X01
	LANE_KEEPING_N_AND_EMERGENCY_LANE_KEEPING_Y,  //0X02
	LANE_KEEPING_Y_AND_EMERGENCY_LANE_KEEPING_Y,  //0X03
};

//status for APA system
enum APA_system
{
	S_APA, //0x000  Semi-Automatic Parking Assist
	N_APA, //0x001  No Automatic Parking Assist
	F_APA, //0X010  Full-Automatic Parking Assist
	RPA,  //0X011   remote parking assist
	AVP, //0x100 Automated Valet Parking
	APA_MAX //0X101
};

//status for AEB system
enum AEB_system
{
	N_AEB, //0x0000 No AEB
	AEB_WITH_SINGLE_RADAR, //0x0001  AEB with single radar
	FCW, //0x0010 ForwardCollisionWarning
	AEB_WITH_RADAR_CAMERA, //0x0011 AEB with radar and camera
	AEB_WITH_SINGLE_CAMERA, //0x0100 AEB with single camera
	AEB_WITH_SINGLE_CAMERA_B1, //0x0101 AEB with single camera b1
	AEB_SYSTEM_MAX //0x0110 reserved
};

//status for car mode code
enum car_mode_status
{
	E03,	//0x0
	EOY,	//0x1
	EH3,	//0x2
	CAR_MODE_MAX//0x3  //car mode >= CAR_MODE_MAX should report DTC
};

//status for ADCC
enum adcc_status
{
	CHINA,		//0x0
	ADCC_MAX	//0x1 ADCC >= ADCC_MAX should report DTC
};

//status for DRIVE POWER MODE
enum drive_power_mode_status
{
	PURE_ELECTRIC,			//0x0
	DRIVE_POWER_MODE_MAX		//0x1  DRIVE POWER MODE >= STATUS_DRIVE_POWER_MODE_MAX should report DTC
};

//status for front suspension spring mode
enum front_suspension_spring_mode_status
{
	FRONT_COIL_SPRING,				//0x0
	FRONT_AIR_SPRING,				//0x1
	FRONT_SUSPENSION_SPRING_MODE_MAX	//0x2  //front suspension spring mode >= FRONT_SUSPENSION_SPRING_MODE_MAX should report DTC
};

//status for rear suspension spring mode
enum rear_suspension_spring_mode_status
{
	REAR_COIL_SPRING,				//0x0
	REAR_AIR_SPRING,			//	0x1
	REAR_SUSPENSION_SPRING_MODE_MAX	//0x2  //rear suspension spring mode >= REAR_SUSPENSION_SPRING_MODE_MAX should report DTC
};

////status for rear suspension spring mode
enum tire_specifaction_status
{	
	T_255_55_r19, //0x00
	T_255_50_r20, //0x01
	T_255_45_r21, //0x02
	T_245_55_r18, //0x03
	T_245_50_R19, //0x04
	T_245_45_R20, //0x05
	T_255_40_R21, //0X06
	TIRE_SPECIFACTION_MAX  // tire specifaction >= TIRE_SPECIFACTION_MAX should report DTC
};

//status for angular wave radar
enum angular_m_wave_radar_status 
{
	NO_ANGULAR_M_WAVE_RADAR, //0x00
	TWO_ANGULAR_M_WAVE_RADAR, //0x01
	FOUR_ANGULAR_M_WAVE_RADAR, //0x10
	ANGULAR_M_WAVE_RADAR_MAX //angular m wave radar >= ANGULAR_M_WAVE_RADAR_MAX should report DTC
};

// status for ultrasonic radar
enum ultrasonic_radar_status
{
	FRONT_NO_REAR_4, //0x00
	FRONT_4_REAR_4, //0x01
	FRONT_6_REAR_6, //0x02
	ULTRASONIC_RADAR_MAX
};

//status for surround view
enum surround_view_status
{
	NO_SURROUND_VIEW, //0x00
	SURROUND_VIEW_540, //0x01
	SURROUND_VIEW_MAX  //surround view status >= SURROUND_VIEW_MAX should report DTC
};

// status for autopilot center
enum autopilot_center_status
{
	NO_AUTOPILOT_CENTER, //0x00
	AUTOPILOT_CENTER_A, //0x01
	AUTOPILOT_CENTER_B,  //0x02
	AUTOPILOT_CENTER_MAX // autopilot center status >= AUTOPILOT_CENTER_MAX should report DTC
};

//status for real-time position service
enum rt_position_service
{
	NO_EXIST, //0x0
	NETWORK_SUPPLIERA, //0x1
	NETWORK_SUPPLIERB, //0x2
	SATELITE_SUPPLIERA, //0x3
	SATELITE_SUPPLIERB, //0x4
	POSITION_SERVICE_MAX
};
//status for smart light control system
enum smart_light_control
{
	NO_SMART_LIGHT_CONTROL,  //0x00
	ADAPTIVE_HIGH_LOW_LIGHT, //0x01
	AUTOMATIC_HIGHT_LOW_LIGHT_SWITCHING, //0x10
	SMART_LIGHT_CONTROL_MAX  //0x11
};

#endif //__VEHICLE_CONFIGURATION__H__