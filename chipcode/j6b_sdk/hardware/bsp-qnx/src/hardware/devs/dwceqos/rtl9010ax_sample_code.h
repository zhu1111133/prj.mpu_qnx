//All functions can refer to RTL9010Ax_Sample_Code_Note_v1.1.pdf.
#include <sys/cdefs.h>
/* Driver for the Marvell 88e151x gigabit ethernet PHY. */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/module.h>
#include <sys/bus.h>

#include <net/if.h>
#include <net/if_media.h>

#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>
#include "miidevs.h"

#include "miibus_if.h"


#define DEBUG 0
#if(DEBUG)
	#define DBGMSG(x) {printf x;}
#else
	#define DBGMSG(x)
#endif

#define SUCCESS      0
#define ERROR        -1

#define STATUS_VALID	0
#define STATUS_INVALID	-1

#define LinkUp       1
#define LinkDown     0

#define MASTER    	 1
#define SLAVE        0

#define CABLE_NORMAL 1
#define CABLE_OPEN 	 2
#define CABLE_SHORT  3

#define Speed_100BaseT1	1
#define Speed_1000BaseT1	2

#define Falling_edge_detection 1
#define Rising_edge_detection 0

#define OP_STATE_STANDBY	1
#define OP_STATE_NORMAL		2
#define OP_STATE_SAFETY		3

#define OP_CMD_GOTO_STANDBY 1
#define OP_CMD_GOTO_NORMAL 2
#define OP_CMD_GOTO_SLEEP 3

#define Lwake_to_rwake_is_enabled	1
#define Lwake_to_rwake_is_disabled	2

#define Wake_level_1 0 //VIH_WAKE1 and VIL_WAKE1
#define Wake_level_2 1 //VIH_WAKE2 and VIL_WAKE2

#define BIT_TST(x,n) (x&(1<<n))
#define BIT_SET(x,n) (x|=(1<<n))
#define BIT_CLR(x,n) (x&=(~(1<<n)))

#define PARAM_RESET(x) (x=0)

#define GENERAL_INTERRUPT_STATUS_PHY_STATUS_CHANGED 	0
#define GENERAL_INTERRUPT_STATUS_GENERAL_PURPOSE 			1
#define GENERAL_INTERRUPT_STATUS_LINK_STATUS_CHANGED 	2
#define GENERAL_INTERRUPT_STATUS_PTP_EVENT 						3
#define GENERAL_INTERRUPT_STATUS_PHY_FATAL_ERROR 			4

#define GENERAL_INTERRUPT_SUB_STATUS_SLEEP_ACK		0
#define GENERAL_INTERRUPT_SUB_STATUS_SLEEP_FAIL		1
#define GENERAL_INTERRUPT_SUB_STATUS_LPS_WUR			2

#define	OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_DVDD_MII	0
#define	OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_DVDD09		1
#define	OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_AVDD09		2
#define	OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_DVDD33		3
#define	OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_AVDD33		4
#define	OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_HOST_CMD		5
#define	OP_INTERRUPT_STATUS_REC_UV_AVDD33									6
#define	OP_INTERRUPT_STATUS_REC_UV_DVDD33									7
#define	OP_INTERRUPT_STATUS_REC_UV_AVDD09									8
#define	OP_INTERRUPT_STATUS_REC_UV_DVDD09									9
#define	OP_INTERRUPT_STATUS_REC_UV_DVDD_MII								10
#define	OP_INTERRUPT_STATUS_OT_EVENT											11
#define	OP_INTERRUPT_STATUS_WOKEUP_BY_REM_WAKE						12
#define	OP_INTERRUPT_STATUS_RECEIVE_WUR										13
#define	OP_INTERRUPT_STATUS_WOKEUP_BY_LOC_WAKE						14
#define	OP_INTERRUPT_STATUS_PHY_PWR_ON										15
#define	OP_INTERRUPT_STATUS_RESET_PHYRSTB									16
#define	OP_INTERRUPT_STATUS_RESET_MDIO										17

#define PCS_STATE_DISABLE_TRANSMITTER	1
#define PCS_STATE_SLAVE_SILENT				2
#define PCS_STATE_TRAINING_STATE			3
#define PCS_STATE_SEND_IDLE						4
#define PCS_STATE_SEND_IDLE_OR_DATA		5
#define PCS_STATE_LINK_SYNCHRONIZATION		6
#define PCS_STATE_SILENT_WAIT		7
#define PCS_STATE_LINK_UP		8

typedef unsigned long long  u64;
typedef unsigned long  u32;
typedef unsigned short u16;
typedef unsigned char  u8;
typedef short  s16;

typedef enum {
	Weak_RGMII_3V3 =1,
	Typical_RGMII_3V3 =2,
	Weak_RGMII_2V5 =3,
	Typical_RGMII_2V5 =4,
	Weak_RGMII_1V8 =5,
	Typical_RGMII_1V8 =6,

} RGMII_Voltage;


typedef enum {
	EXTPWR_1V8 =1,
	EXTPWR_2V5 =2,
	EXTPWR_3V3 =3,
} DVDDIO_Sel;


typedef enum {
	RXC_delay_100T1 =1,
	TXC_delay_100T1 =2,
	RXC_delay_1000T1 =3,
	TXC_delay_1000T1 =4,
} Direc_delay_Speed;


s16 RTL9010Ax_Initial_Configuration(struct mii_softc *sc);
s16 RTL9010Ax_Initial_Configuration_Check(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_NWAY_Configuration(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_NWAY_Configuration_Check(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_SGMII_Configuration(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_SGMII_Configuration_Check(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_NWAY_TC10_Configuration(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_NWAY_TC10_Configuration_Check(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration(struct mii_softc *sc);
s16 RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration_Check(struct mii_softc *sc);
s16 RTL9010Ax_100M_Additional_Setting(struct mii_softc *sc);
u8 RTL9010Ax_GetLinkStatus(struct mii_softc *sc, int SpeedType);
s16 RTL9010Ax_Soft_Reset(struct mii_softc *sc);
s16 RTL9010Ax_CableFaultLocationAndDiagnosis(struct mii_softc *sc, u16* cable_length);
u8 RTL9010Ax_SQI(struct mii_softc *sc, int SpeedType);
s16 RTL9010Ax_Check_Linkup(struct mii_softc *sc);
s16 RTL9010Ax_Sleep_request(struct mii_softc *sc);
s16 RTL9010Ax_Sleep_initial(struct mii_softc *sc);
s16 RTL9010Ax_Sleep_reject(struct mii_softc *sc);
s16 RTL9010Ax_General_Interrupt_status(struct mii_softc *sc, u16* general_int_status);
s16 RTL9010Ax_General_purpose_sub_status(struct mii_softc *sc, u16* general_sub_status);
s16 RTL9010Ax_General_Interrupt_setting(struct mii_softc *sc);
s16 RTL9010Ax_OP_Interrupt_setting(struct mii_softc *sc);
s16 RTL9010Ax_OP_Interrupt_status(struct mii_softc *sc, u32* op_status);
s16 RTL9010Ax_HOSTCMD_send_rwake(struct mii_softc *sc);
s16 RTL9010Ax_Set_OP_state(struct mii_softc *sc, u8 op_cmd);
s16 RTL9010Ax_Get_OP_state(struct mii_softc *sc);
s16 RTL9010Ax_Disable_lwake_to_rwake(struct mii_softc *sc);
s16 RTL9010Ax_Enable_lwake_to_rwake(struct mii_softc *sc);
s16 RTL9010Ax_Check_lwake_to_rwake(struct mii_softc *sc);
s16 RTL9010Ax_Check_rwake_en_dis(struct mii_softc *sc);
s16 RTL9010Ax_Disable_rwake(struct mii_softc *sc);
s16 RTL9010Ax_Enable_rwake(struct mii_softc *sc);
s16 RTL9010Ax_Get_lwake_edge(struct mii_softc *sc);
s16 RTL9010Ax_Set_lwake_edge(struct mii_softc *sc, u8 edge_select);
s16 RTL9010Ax_Wake_level_select(struct mii_softc *sc, u8 level_select);
s16 RTL9010Ax_Get_wake_level(struct mii_softc *sc);
s16 RTL9010Ax_Sleep_cap_check(struct mii_softc *sc);
s16 RTL9010Ax_RGMII_driving_strength(struct mii_softc *sc, u16 RGMII_Voltage);
s16 RTL9010Ax_PHY_ready(struct mii_softc *sc);
s16 RTL9010Ax_Get_PCS_status(struct mii_softc *sc, int SpeedType);
s16 RTL9010Ax_PCS_loopback(struct mii_softc *sc);
s16 RTL9010Ax_MDI_loopback(struct mii_softc *sc);
s16 RTL9010Ax_Remote_loopback(struct mii_softc *sc);
s16 RTL9010Ax_IOL_test(struct mii_softc *sc, u8 TestMode_selection, int SpeedType, int TestEnable);
s16 RTL9010Ax_Disable_SSC(struct mii_softc *sc);
s16 RTL9010Ax_ISR_SEL(struct mii_softc *sc, u16 DVDDIO_Sel);
s16 RTL9010Ax_RGMII_delay(struct mii_softc *sc, u16 Direc_delay_Speed);

s16 RTL9010Ax_PTP_EN_Setting(struct mii_softc *sc, u8 RS_TS_insertion_en, u8 PTP_VLAN_EN, u8 UDP_CHKSUMupdate, u8 P_DRFU_2STEP_INS_EN, u8 P_DR_2STEP_INS_EN, u8 DR_2STEP_INS_EN, u8 FU_2STEP_INS_EN, u8 P_DR_1STEP_EN, u8 SYNC_1STEP_EN);
s16 RTL9010Ax_PTP_Disable(struct mii_softc *sc);
s16 RTL9010Ax_PTP_TS_Read(struct mii_softc *sc, u8 trxts_instance_sel, u8 trxts_msgtype_sel, u8 trxts_sel, u64* ptp_trx_ts_s, u32* ptp_trx_ts_ns, u64* local_trx_ts_s, u32* local_trx_ts_ns);
s16 RTL9010Ax_PTP_Clock_Direct_Read(struct mii_softc *sc, u8 ptp_target_timer_sel, u64* ptp_cfg_s, u32* ptp_cfg_ns);
s16 RTL9010Ax_PTP_Clock_Direct_Write(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_s_hi, u16 ptp_cfg_s_mi, u16 ptp_cfg_s_lo, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo);
s16 RTL9010Ax_PTP_Clock_Increment_Step(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_s_hi, u16 ptp_cfg_s_mi, u16 ptp_cfg_s_lo, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo);
s16 RTL9010Ax_PTP_Clock_Decrement_Step(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_s_hi, u16 ptp_cfg_s_mi, u16 ptp_cfg_s_lo, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo);
s16 RTL9010Ax_PTP_Clock_Rate_Read(struct mii_softc *sc, u8 ptp_target_timer_sel, u16* ptp_cfg_ns_hi, u16* ptp_cfg_ns_lo);
s16 RTL9010Ax_PTP_Clock_Rate_Write(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo);
s16 RTL9010Ax_PTP_TAI_Presentation_Time_Set(struct mii_softc *sc, u64 ptp_tai_pt_s, u32 ptp_tai_pt_ns);
s16 RTL9010Ax_PTP_TAI_TriggerGen(struct mii_softc *sc, u8 ref_timer_sel, u8 trig_mod_sel, u8 trig_iflate, u8 pulse_dc, u8 pulse_amt_unit, u16 pulse_amt);
s16 RTL9010Ax_PTP_TAI_EventCap(struct mii_softc *sc, u8 ref_timer_sel, u8 evnt_rf_det, u8 evnt_overwr_en);
s16 RTL9010Ax_PTP_TAI_TS_Read(struct mii_softc *sc, u32* ptp_tai_ts_s, u32* ptp_tai_ts_ns);
s16 RTL9010Ax_PTP_TAI_Disable(struct mii_softc *sc);
s16 RTL9010Ax_PTP_Configure_TAI_pin(struct mii_softc *sc);
void RTL9010Ax_InitSgmii(struct mii_softc *sc);
void RTL9010Ax_InitRgmii(struct mii_softc *sc);
void RTL9010Ax_MmdTest(struct mii_softc *sc);
