/**
 * @file        snps_ddrphy_reg.h
 * @brief       Register bit field header file
 * @details     Corresponding to DesignWare lpddr5/4/4x PHY utility block (PUB) 1.02a_patch3 spec register
 * @author      yuewen@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SNPS_DDRPHY_REG_H_
#define SNPS_DDRPHY_REG_H_
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * Full register address offset, including all blocks and frequency register.
 */


/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
union reg_dfimrl {
	struct {
		volatile uint16_t DFIMRL_p0 : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_enablewritelinkecc {
	struct {
		volatile uint16_t EnableWriteLinkEcc_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dbytemiscmode {
	struct {
		volatile uint16_t Reserved     : 2;
		volatile uint16_t DByteDisable : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxdficlkdis {
	struct {
		volatile uint16_t DfiClkDqDis  : 9;
		volatile uint16_t DfiClkDqsDis : 1;
		volatile uint16_t DfiClkWckDis : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxpclkdis {
	struct {
		volatile uint16_t PClkDqDis  : 9;
		volatile uint16_t PClkDqsDis : 1;
		volatile uint16_t PClkWckDis : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdigstrben {
	struct {
		volatile uint16_t RxDigStrbEn_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxpipeen {
	struct {
		volatile uint16_t DxPipeEn_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_txdcamode {
	struct {
		volatile uint16_t TxDcaMode_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfemodecfg {
	struct {
		volatile uint16_t RxDfeMode : 3;
		volatile uint16_t RxDfeGap  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxrxstandbyen {
	struct {
		volatile uint16_t DxRxStandbyEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxdigstrobemode {
	struct {
		volatile uint16_t DxDigStrobeMode_p0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_pptdqscntinvtrntg0 {
	struct {
		volatile uint16_t PptDqsCntInvTrnTg0_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_pptdqscntinvtrntg1 {
	struct {
		volatile uint16_t PptDqsCntInvTrnTg1_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicactl04 {
	struct {
		volatile uint16_t RxReplicaTrackEn : 1;
		volatile uint16_t RxReplicaLongCal : 1;
		volatile uint16_t RxReplicaStride  : 4;
		volatile uint16_t RxReplicaStandby : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxclkt2uidlytg0 {
	struct {
		volatile uint16_t RxClkT2UIDlyTg0_r0_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_rxclkt2uidlytg1 {
	struct {
		volatile uint16_t RxClkT2UIDlyTg1_r0_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_rxclkc2uidlytg0 {
	struct {
		volatile uint16_t RxClkC2UIDlyTg0_r0_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_rxclkc2uidlytg1 {
	struct {
		volatile uint16_t RxClkC2UIDlyTg1_r0_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicarangeval {
	struct {
		volatile uint16_t RxReplicaShortCalRangeA : 8;
		volatile uint16_t RxReplicaShortCalRangeB : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_pptwck2dqocntinvtrntg0 {
	struct {
		volatile uint16_t PptWck2DqoCntInvTrnTg0_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_pptwck2dqocntinvtrntg1 {
	struct {
		volatile uint16_t PptWck2DqoCntInvTrnTg1_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dbytereserved0 {
	struct {
		volatile uint16_t DbyteReserved0_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dbytereserved1 {
	struct {
		volatile uint16_t DbyteReserved1_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_mtestmuxsel {
	struct {
		volatile uint16_t MtestMuxSel : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxendlytg0 {
	struct {
		volatile uint16_t RxEnDlyTg0_p0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_rxendlytg1 {
	struct {
		volatile uint16_t RxEnDlyTg1_p0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdigstrbdlytg0 {
	struct {
		volatile uint16_t RxDigStrbDlyTg0_r0_p0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdigstrbdlytg1 {
	struct {
		volatile uint16_t RxDigStrbDlyTg1_r0_p0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqdlytg0 {
	struct {
		volatile uint16_t TxDqDlyTg0_r0_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqdlytg1 {
	struct {
		volatile uint16_t TxDqDlyTg1_r0_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqsdlytg0 {
	struct {
		volatile uint16_t TxDqsDlyTg0_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqsdlytg1 {
	struct {
		volatile uint16_t TxDqsDlyTg1_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_txwckdlytg0 {
	struct {
		volatile uint16_t TxWckDlyTg0_p0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_txwckdlytg1 {
	struct {
		volatile uint16_t TxWckDlyTg1_p0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_txslewdiff0 {
	struct {
		volatile uint16_t TxSlewPUDIFF0 : 4;
		volatile uint16_t TxSlewPDDIFF0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_txslewdiff1 {
	struct {
		volatile uint16_t TxSlewPUDIFF1 : 4;
		volatile uint16_t TxSlewPDDIFF1 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_txmodectlse0 {
	struct {
		volatile uint16_t TxModeCtlSE0_p0 : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_txslewse0 {
	struct {
		volatile uint16_t TxSlewPUSE0 : 4;
		volatile uint16_t TxSlewPDSE0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_txmodectldiff0 {
	struct {
		volatile uint16_t TxModeCtlDIFF0_p0 : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_txmodectldiff1 {
	struct {
		volatile uint16_t TxModeCtlDIFF1_p0 : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_rxvrefctl {
	struct {
		volatile uint16_t RxVrefCtl_p0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxmodectlse0 {
	struct {
		volatile uint16_t RxModeCtlSE0_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxmodectlrxreplica {
	struct {
		volatile uint16_t RxModeCtlRxReplica_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxmodectldiff0 {
	struct {
		volatile uint16_t RxModeCtlDIFF0_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxmodectldiff1 {
	struct {
		volatile uint16_t RxModeCtlDIFF1_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxgaincurradjdiff0 {
	struct {
		volatile uint16_t RxGainCurrAdjDIFF0_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxgaincurradjdiff1 {
	struct {
		volatile uint16_t RxGainCurrAdjDIFF1_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxgaincurradjrxreplica {
	struct {
		volatile uint16_t RxGainCurrAdjRxReplica_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancese0 {
	struct {
		volatile uint16_t TxStrenCodePUSE0 : 8;
		volatile uint16_t TxStrenCodePDSE0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancediff0t {
	struct {
		volatile uint16_t TxStrenCodePUDIFF0T : 8;
		volatile uint16_t TxStrenCodePDDIFF0T : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancediff0c {
	struct {
		volatile uint16_t TxStrenCodePUDIFF0C : 8;
		volatile uint16_t TxStrenCodePDDIFF0C : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancediff1t {
	struct {
		volatile uint16_t TxStrenCodePUDIFF1T : 8;
		volatile uint16_t TxStrenCodePDDIFF1T : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancediff1c {
	struct {
		volatile uint16_t TxStrenCodePUDIFF1C : 8;
		volatile uint16_t TxStrenCodePDDIFF1C : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_odtimpedancese0 {
	struct {
		volatile uint16_t OdtStrenCodePUSE0 : 8;
		volatile uint16_t OdtStrenCodePDSE0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_odtimpedancediff0t {
	struct {
		volatile uint16_t OdtStrenCodePUDIFF0T : 8;
		volatile uint16_t OdtStrenCodePDDIFF0T : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_odtimpedancediff0c {
	struct {
		volatile uint16_t OdtStrenCodePUDIFF0C : 8;
		volatile uint16_t OdtStrenCodePDDIFF0C : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_odtimpedancediff1t {
	struct {
		volatile uint16_t OdtStrenCodePUDIFF1T : 8;
		volatile uint16_t OdtStrenCodePDDIFF1T : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_odtimpedancediff1c {
	struct {
		volatile uint16_t OdtStrenCodePUDIFF1C : 8;
		volatile uint16_t OdtStrenCodePDDIFF1C : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_vrefdac0 {
	struct {
		volatile uint16_t VrefDAC0_r0_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_vrefdac1 {
	struct {
		volatile uint16_t VrefDAC1_r0_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_vrefdac2 {
	struct {
		volatile uint16_t VrefDAC2_r0_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_vrefdac3 {
	struct {
		volatile uint16_t VrefDAC3_r0_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe0fifocheckstatus {
	struct {
		volatile uint16_t RxDfe0FifoLocErr0 : 1;
		volatile uint16_t RxDfe0FifoLocErr1 : 1;
		volatile uint16_t RxDfe0FifoLocErr2 : 1;
		volatile uint16_t RxDfe0FifoLocErr3 : 1;
		volatile uint16_t RxDfe0FifoLocErr4 : 1;
		volatile uint16_t RxDfe0FifoLocErr5 : 1;
		volatile uint16_t RxDfe0FifoLocErr6 : 1;
		volatile uint16_t RxDfe0FifoLocErr7 : 1;
		volatile uint16_t RxDfe0FifoLocErr8 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe1fifocheckstatus {
	struct {
		volatile uint16_t RxDfe1FifoLocErr0 : 1;
		volatile uint16_t RxDfe1FifoLocErr1 : 1;
		volatile uint16_t RxDfe1FifoLocErr2 : 1;
		volatile uint16_t RxDfe1FifoLocErr3 : 1;
		volatile uint16_t RxDfe1FifoLocErr4 : 1;
		volatile uint16_t RxDfe1FifoLocErr5 : 1;
		volatile uint16_t RxDfe1FifoLocErr6 : 1;
		volatile uint16_t RxDfe1FifoLocErr7 : 1;
		volatile uint16_t RxDfe1FifoLocErr8 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe0fifochkerrval {
	struct {
		volatile uint16_t RxDfe0FifoWrLocEvnERR : 5;
		volatile uint16_t RxDfe0FifoWrLocOddERR : 5;
		volatile uint16_t RxDfe0FifoPubWrLocERR : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe1fifochkerrval {
	struct {
		volatile uint16_t RxDfe1FifoWrLocEvnERR : 5;
		volatile uint16_t RxDfe1FifoWrLocOddERR : 5;
		volatile uint16_t RxDfe1FifoPubWrLocERR : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_rxclkcntl {
	struct {
		volatile uint16_t EnRxClkCorAnytime : 1;
		volatile uint16_t EnRxClkCor        : 1;
		volatile uint16_t ShortCalRangeSel  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqsdcactrlttg0 {
	struct {
		volatile uint16_t TxDQSDcaFinePDTTg0 : 4;
		volatile uint16_t TxDQSDcaFinePUTTg0 : 4;
		volatile uint16_t TxDQSDcaCoarseTTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqsdcactrlttg1 {
	struct {
		volatile uint16_t TxDQSDcaFinePDTTg1 : 4;
		volatile uint16_t TxDQSDcaFinePUTTg1 : 4;
		volatile uint16_t TxDQSDcaCoarseTTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqsdcactrlctg0 {
	struct {
		volatile uint16_t TxDQSDcaFinePDCTg0 : 4;
		volatile uint16_t TxDQSDcaFinePUCTg0 : 4;
		volatile uint16_t TxDQSDcaCoarseCTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqsdcactrlctg1 {
	struct {
		volatile uint16_t TxDQSDcaFinePDCTg1 : 4;
		volatile uint16_t TxDQSDcaFinePUCTg1 : 4;
		volatile uint16_t TxDQSDcaCoarseCTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txwckdcactrlttg0 {
	struct {
		volatile uint16_t TxWCKDcaFinePDTTg0 : 4;
		volatile uint16_t TxWCKDcaFinePUTTg0 : 4;
		volatile uint16_t TxWCKDcaCoarseTTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txwckdcactrlttg1 {
	struct {
		volatile uint16_t TxWCKDcaFinePDTTg1 : 4;
		volatile uint16_t TxWCKDcaFinePUTTg1 : 4;
		volatile uint16_t TxWCKDcaCoarseTTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txwckdcactrlctg0 {
	struct {
		volatile uint16_t TxWCKDcaFinePDCTg0 : 4;
		volatile uint16_t TxWCKDcaFinePUCTg0 : 4;
		volatile uint16_t TxWCKDcaCoarseCTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txwckdcactrlctg1 {
	struct {
		volatile uint16_t TxWCKDcaFinePDCTg1 : 4;
		volatile uint16_t TxWCKDcaFinePUCTg1 : 4;
		volatile uint16_t TxWCKDcaCoarseCTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxwckdcactrlttg0 {
	struct {
		volatile uint16_t RxWCKDcaFinePDTTg0 : 4;
		volatile uint16_t RxWCKDcaFinePUTTg0 : 4;
		volatile uint16_t RxWCKDcaCoarseTTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxwckdcactrlttg1 {
	struct {
		volatile uint16_t RxWCKDcaFinePDTTg1 : 4;
		volatile uint16_t RxWCKDcaFinePUTTg1 : 4;
		volatile uint16_t RxWCKDcaCoarseTTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxwckdcactrlctg0 {
	struct {
		volatile uint16_t RxWCKDcaFinePDCTg0 : 4;
		volatile uint16_t RxWCKDcaFinePUCTg0 : 4;
		volatile uint16_t RxWCKDcaCoarseCTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxwckdcactrlctg1 {
	struct {
		volatile uint16_t RxWCKDcaFinePDCTg1 : 4;
		volatile uint16_t RxWCKDcaFinePUCTg1 : 4;
		volatile uint16_t RxWCKDcaCoarseCTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqdcactrltg0 {
	struct {
		volatile uint16_t TxDQDcaCoarseTg0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txdqdcactrltg1 {
	struct {
		volatile uint16_t TxDQDcaCoarseTg1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe0fifoinfo {
	struct {
		volatile uint16_t RxDfe0FifoWrLocEvn : 5;
		volatile uint16_t RxDfe0FifoWrLocOdd : 5;
		volatile uint16_t RxDfe0FifoRdLoc    : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe1fifoinfo {
	struct {
		volatile uint16_t RxDfe1FifoWrLocEvn : 5;
		volatile uint16_t RxDfe1FifoWrLocOdd : 5;
		volatile uint16_t RxDfe1FifoRdLoc    : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_rxfifovisibility {
	struct {
		volatile uint16_t RxFifoVisRdPtr    : 6;
		volatile uint16_t RxFifoVisRdEnDfe0 : 1;
		volatile uint16_t RxFifoVisRdEnDfe1 : 1;
		volatile uint16_t RxFifoObsSel      : 1;
		volatile uint16_t RxFifoObsSelOvrd  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe0fifocontents {
	struct {
		volatile uint16_t RxDfe0FifoContents_r0 : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdfe1fifocontents {
	struct {
		volatile uint16_t RxDfe1FifoContents_r0 : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_wckdiffctl {
	struct {
		volatile uint16_t RxRsmResetWCK            : 1;
		volatile uint16_t RxRsmCreditFifoWrInitWCK : 1;
		volatile uint16_t RxDqsRcvPDClkEnWCK       : 1;
		volatile uint16_t RxDqsRcvPDClkEnTrackWCK  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dq0lnsel {
	struct {
		volatile uint16_t Dq0LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq1lnsel {
	struct {
		volatile uint16_t Dq1LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq2lnsel {
	struct {
		volatile uint16_t Dq2LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq3lnsel {
	struct {
		volatile uint16_t Dq3LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq4lnsel {
	struct {
		volatile uint16_t Dq4LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq5lnsel {
	struct {
		volatile uint16_t Dq5LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq6lnsel {
	struct {
		volatile uint16_t Dq6LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dq7lnsel {
	struct {
		volatile uint16_t Dq7LnSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdbytetxmode {
	struct {
		volatile uint16_t AsyncDbyteTxMode : 13;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdbyterxmode {
	struct {
		volatile uint16_t AsyncDbyteRxMode : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdbytetxen {
	struct {
		volatile uint16_t AsyncDbyteTxEn : 13;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdbytetxdata {
	struct {
		volatile uint16_t AsyncDbyteTxData : 13;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdbyterxdata {
	struct {
		volatile uint16_t AsyncDbyteRxData : 13;
	} bits;
	volatile uint16_t configs;
};

union reg_seldbcurdlytmnginfo {
	struct {
		volatile uint16_t RFU_SelDbCurDlyTmngInfo : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_dbcurrentdlytiminginfotgx {
	struct {
		volatile uint16_t DbCurrentDlyTimingInfoTg0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dxcoreloopbackmode {
	struct {
		volatile uint16_t DxCoreLoopBackMode : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxloopbacken {
	struct {
		volatile uint16_t DxLoopBackEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxrxpowerdown {
	struct {
		volatile uint16_t PowerDownRcvr      : 9;
		volatile uint16_t PowerDownRcvrDqs   : 1;
		volatile uint16_t PowerDownRcvrWck   : 1;
		volatile uint16_t RxReplicaPowerDown : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxdigstrobegensel {
	struct {
		volatile uint16_t DxDigStrobeGenSel : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxdigstrobepat {
	struct {
		volatile uint16_t DxDigStrobePat : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_dxrxstrobeenpatwck {
	struct {
		volatile uint16_t DxRxStrobeEnPatWck : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_dxodten {
	struct {
		volatile uint16_t OdtEnDq  : 9;
		volatile uint16_t OdtEnDqs : 1;
		volatile uint16_t OdtEnWck : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxpdsamplediff {
	struct {
		volatile uint16_t DQSPDsampleT : 1;
		volatile uint16_t DQSPDsampleC : 1;
		volatile uint16_t WCKPDsampleT : 1;
		volatile uint16_t WCKPDsampleC : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxclktrkerrx {
	struct {
		volatile uint16_t RxClkCTrkUnderflowUpdateTg0 : 1;
		volatile uint16_t RxClkCTrkOverflowUpdateTg0  : 1;
		volatile uint16_t RxClktTrkUnderflowUpdateTg0 : 1;
		volatile uint16_t RxClkTTrkOverflowUpdateTg0  : 1;
		volatile uint16_t RxClkCTrkUnderflowUpdateTg1 : 1;
		volatile uint16_t RxClkCTrkOverflowUpdateTg1  : 1;
		volatile uint16_t RxClkTTrkUnderflowUpdateTg1 : 1;
		volatile uint16_t RxClkTTrkOverflowUpdateTg1  : 1;
		volatile uint16_t RxClkCTrkUnderflowSnapTg0   : 1;
		volatile uint16_t RxClkCTrkOverflowSnapTg0    : 1;
		volatile uint16_t RxClktTrkUnderflowSnapTg0   : 1;
		volatile uint16_t RxClkTTrkOverflowSnapTg0    : 1;
		volatile uint16_t RxClkCTrkUnderflowSnapTg1   : 1;
		volatile uint16_t RxClkCTrkOverflowSnapTg1    : 1;
		volatile uint16_t RxClkTTrkUnderflowSnapTg1   : 1;
		volatile uint16_t RxClkTTrkOverflowSnapTg1    : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pptinfosel {
	struct {
		volatile uint16_t RFU_PptInfoSel : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_wck2dqopptinfo {
	struct {
		volatile uint16_t Wck2DqoPptInfo : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dqs2dqpptinfo {
	struct {
		volatile uint16_t Dqs2DqPptInfo : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_pptrxdqstrackinfo {
	struct {
		volatile uint16_t PptRxDqsTrackInfo : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_pptrxenevnt {
	struct {
		volatile uint16_t RFU_PptRxEnEvnt : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_pptctlstatic {
	struct {
		volatile uint16_t RFU_PptCtlStatic : 12;
	} bits;
	volatile uint16_t configs;
};

union reg_pptctldyn {
	struct {
		volatile uint16_t RFU_PptCtlDyn : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_rxtrainpattern8bitmode {
	struct {
		volatile uint16_t RxTrainPattern8BitMode_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxtrainpatternenable {
	struct {
		volatile uint16_t RxTrainPatternEnable : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_trainingparam {
	struct {
		volatile uint16_t RFU_TrainingParam : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_trainingparam1 {
	struct {
		volatile uint16_t RFU_TrainingParam1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_trainingcntr {
	struct {
		volatile uint16_t RFU_TrainingCntr_r0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicactlx {
	struct {
		volatile uint16_t RxReplicaStatusSnapNow   : 1;
		volatile uint16_t RxReplicaDlyRstMaxMin    : 1;
		volatile uint16_t RxReplicaClearRangeError : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicactl01 {
	struct {
		volatile uint16_t RxReplicaSelPathPhase : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicactl02 {
	struct {
		volatile uint16_t RxReplicaDiffLimit : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicactl03 {
	struct {
		volatile uint16_t RxReplicaRatioTrn : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmbytectrlx {
	struct {
		volatile uint16_t RFU_DtsmByteCtrl0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_txchkdataselects {
	struct {
		volatile uint16_t RFU_TxChkDataSelects : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmgateinc {
	struct {
		volatile uint16_t DtsmGateInc : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmgatedec {
	struct {
		volatile uint16_t DtsmGateDec : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmlanectrl0 {
	struct {
		volatile uint16_t RFU_DtsmLaneCtrl0_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmcmpcount {
	struct {
		volatile uint16_t DtsmCmpCount_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmerrcount {
	struct {
		volatile uint16_t DtsmErrCount_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmgoodcount {
	struct {
		volatile uint16_t DtsmGoodCount_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmgoodbar {
	struct {
		volatile uint16_t DtsmGoodBar : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmerrbar {
	struct {
		volatile uint16_t DtsmErrBar : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmcountclears {
	struct {
		volatile uint16_t RFU_DtsmCountClears : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmgoodthldxingind {
	struct {
		volatile uint16_t DtsmGoodThldXingInd : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_dtsmerrthldxingind {
	struct {
		volatile uint16_t DtsmErrThldXingInd : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_trainingincdecdtsmen {
	struct {
		volatile uint16_t TrainingIncDecDtsmEn_r0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicapathphase0 {
	struct {
		volatile uint16_t RxReplicaPathPhase0_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicapathphase1 {
	struct {
		volatile uint16_t RxReplicaPathPhase1_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicapathphase2 {
	struct {
		volatile uint16_t RxReplicaPathPhase2_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicapathphase3 {
	struct {
		volatile uint16_t RxReplicaPathPhase3_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicapathphase4 {
	struct {
		volatile uint16_t RxReplicaPathPhase4_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdlph1ui {
	struct {
		volatile uint16_t RxReplicaLcdlPh1UI : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicarationow {
	struct {
		volatile uint16_t RxReplicaRatioNow : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicarxclkdlycorrection {
	struct {
		volatile uint16_t RxReplicaDlyUIFrac   : 7;
		volatile uint16_t RxReplicaDlyUISign   : 1;
		volatile uint16_t RxReplicaDiffVld     : 1;
		volatile uint16_t RxReplicaDiffGTLimit : 1;
		volatile uint16_t RxReplicaRangeError  : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicastatusx {
	struct {
		volatile uint16_t RxRepDlyMinNeg : 8;
		volatile uint16_t RxRepDlyMaxPos : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicauicalwait {
	struct {
		volatile uint16_t RxReplicaUICalWait : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicainterval {
	struct {
		volatile uint16_t RxReplicaInterval : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dxlcdlcalphdetoutx {
	struct {
		volatile uint16_t DxLcdlCalPhDetOut0 : 12;
	} bits;
	volatile uint16_t configs;
};

union reg_dbytecntrl {
	struct {
		volatile uint16_t LoopBackDisDqsTri : 1;
		volatile uint16_t LoopBackDisWckTri : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxphase1ui {
	struct {
		volatile uint16_t DxPhase1UI : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_dxlcdlstatus {
	struct {
		volatile uint16_t DxLcdlFineSnapVal  : 9;
		volatile uint16_t DxLcdlPhdSnapVal   : 1;
		volatile uint16_t DxLcdlStickyLock   : 1;
		volatile uint16_t DxLcdlStickyUnlock : 1;
		volatile uint16_t DxLcdlLiveLock     : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dxlcdlstatusx {
	struct {
		volatile uint16_t DxLcdlCntSamePhdSnapVal : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestcntringoscdblcdldq {
	struct {
		volatile uint16_t DlyTestCntRingOscDblcdlDq_r0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestcntringoscdblcdldqs {
	struct {
		volatile uint16_t DlyTestCntRingOscDblcdlDqs : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestcntringoscdblcdlwck {
	struct {
		volatile uint16_t DlyTestCntRingOscDblcdlWck : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdiffsediff0 {
	struct {
		volatile uint16_t RxDiffSeCtlDIFF0         : 2;
		volatile uint16_t ReservedRxDiffSeCtlDIFF0 : 2;
		volatile uint16_t RxDiffSeVrefDACEnDIFF0   : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdiffsevrefdacdiff0 {
	struct {
		volatile uint16_t RxDiffSeVrefDACDIFF0_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdiffsediff1 {
	struct {
		volatile uint16_t RxDiffSeCtlDIFF1         : 2;
		volatile uint16_t ReservedRxDiffSeCtlDIFF1 : 2;
		volatile uint16_t RxDiffSeVrefDACEnDIFF1   : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxdiffsevrefdacdiff1 {
	struct {
		volatile uint16_t RxDiffSeVrefDACDIFF1_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdlstatus {
	struct {
		volatile uint16_t RxReplicaLcdlFineSnapVal  : 9;
		volatile uint16_t RxReplicaLcdlPhdSnapVal   : 1;
		volatile uint16_t RxReplicaLcdlStickyLock   : 1;
		volatile uint16_t RxReplicaLcdlStickyUnlock : 1;
		volatile uint16_t RxReplicaLcdlLiveLock     : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdlstatusx {
	struct {
		volatile uint16_t RxReplicaLcdlCntSamePhdSnapVal : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dfifreqratio {
	struct {
		volatile uint16_t DfiFreqRatio_p0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_pclkdivratio {
	struct {
		volatile uint16_t PclkDivCa0         : 2;
		volatile uint16_t ReservedPclkDivCa0 : 2;
		volatile uint16_t PclkDivCa1         : 2;
		volatile uint16_t ReservedPclkDivCa1 : 2;
		volatile uint16_t PclkDivDq0         : 2;
		volatile uint16_t ReservedPclkDivDq0 : 2;
		volatile uint16_t PclkDivDq1         : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_pclkptrinitval {
	struct {
		volatile uint16_t PclkPtrInitVal_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_cmdfifowrmodemaster {
	struct {
		volatile uint16_t CmdFifoWrModeMaster_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalclkinfo {
	struct {
		volatile uint16_t ZCalDfiClkTicksPer1uS : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_lcdldbgcntl3 {
	struct {
		volatile uint16_t StickyUnlockThreshold : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dqspreamblecontrol {
	struct {
		volatile uint16_t Reserved        : 6;
		volatile uint16_t LP4PostambleExt : 1;
		volatile uint16_t WDQSEXTENSION   : 1;
		volatile uint16_t WCKEXTENSION    : 1;
		volatile uint16_t DqPreOeExt      : 1;
		volatile uint16_t DqPstOeExt      : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dmipinpresent {
	struct {
		volatile uint16_t RdDbiEnabled : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_ckdisval {
	struct {
		volatile uint16_t Reserved    : 1;
		volatile uint16_t CkDisVal_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acdlllockparam {
	struct {
		volatile uint16_t RFU_AcDllLockParam_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acpipeen {
	struct {
		volatile uint16_t AcPipeEn_p0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtmrl {
	struct {
		volatile uint16_t HwtMRL_p0 : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dfictrlmsgcode {
	struct {
		volatile uint16_t DfiCtrlMsgCode : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_ppttrainsetup {
	struct {
		volatile uint16_t PhyMstrTrainInterval : 4;
		volatile uint16_t PhyMstrMaxReqToAck   : 3;
		volatile uint16_t PhyMstrCtrlMode      : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_ppttrainsetup2 {
	struct {
		volatile uint16_t RFU_PPTTrainSetup2_p0 : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dllgainctl {
	struct {
		volatile uint16_t AcDllGainIV : 4;
		volatile uint16_t AcDllGainTV : 4;
		volatile uint16_t DxDllGainIV : 4;
		volatile uint16_t DxDllGainTV : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_dbyterxdqsmodecntrl {
	struct {
		volatile uint16_t RxPostambleMode : 1;
		volatile uint16_t RxPreambleMode  : 1;
		volatile uint16_t LPDDR5RdqsEn    : 1;
		volatile uint16_t LPDDR5RdqsPre   : 2;
		volatile uint16_t LPDDR5RdqsPst   : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_trackingmodecntrl {
	struct {
		volatile uint16_t EnWck2DqoSnoopTracking : 1;
		volatile uint16_t Twck2dqoTrackingLimit  : 3;
		volatile uint16_t EnRxDqsTracking        : 1;
		volatile uint16_t Tdqs2dqTrackingLimit   : 3;
		volatile uint16_t DqsOscRunTimeSel       : 4;
		volatile uint16_t RxDqsTrackingThreshold : 3;
		volatile uint16_t EnDqsSampNegRxEn       : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_singleendedmode {
	struct {
		volatile uint16_t SingleEndedCK  : 1;
		volatile uint16_t SingleEndedDQS : 1;
		volatile uint16_t SingleEndedWCK : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_rxstandbyextnd {
	struct {
		volatile uint16_t RxStandbyExtnd_p0 : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dxdlllockparam {
	struct {
		volatile uint16_t RFU_DxDllLockParam_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_dfictrlrxfiforst {
	struct {
		volatile uint16_t DfiCtrlRxFifoRst : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmrunctrl {
	struct {
		volatile uint16_t ACSMRun              : 1;
		volatile uint16_t AcsmProgPtr          : 4;
		volatile uint16_t ACSMXlatEn           : 1;
		volatile uint16_t ACSMNopFlag          : 1;
		volatile uint16_t ACSMRptCntOverrideEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmdone {
	struct {
		volatile uint16_t ACSMDone : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmstartaddr {
	struct {
		volatile uint16_t ACSMStartAddr_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmstopaddr {
	struct {
		volatile uint16_t ACSMStopAddr_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmlastaddr {
	struct {
		volatile uint16_t ACSMLastAddr : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmalgaincval {
	struct {
		volatile uint16_t ACSMAlgaIncVal : 14;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmaddressmask {
	struct {
		volatile uint16_t ACSMAddressMask : 14;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmouterlooprepeatcnt {
	struct {
		volatile uint16_t ACSMOuterLoopRepeatCnt : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmckecontrol {
	struct {
		volatile uint16_t ACSMCkeControl : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmckestatus {
	struct {
		volatile uint16_t ACSMCkeStatus : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckencontrol {
	struct {
		volatile uint16_t ACSMWckEnControl : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckenstatus {
	struct {
		volatile uint16_t ACSMWckEnStatus : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmrxenpulse {
	struct {
		volatile uint16_t ACSMRxEnDelay         : 7;
		volatile uint16_t ACSMRxEnDelayReserved : 1;
		volatile uint16_t ACSMRxEnWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmrxvalpulse {
	struct {
		volatile uint16_t ACSMRxValDelay         : 7;
		volatile uint16_t ACSMRxValDelayReserved : 1;
		volatile uint16_t ACSMRxValWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmtxenpulse {
	struct {
		volatile uint16_t ACSMTxEnDelay         : 6;
		volatile uint16_t ACSMTxEnDelayReserved : 2;
		volatile uint16_t ACSMTxEnWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwrcspulse {
	struct {
		volatile uint16_t ACSMWrcsDelay         : 6;
		volatile uint16_t ACSMWrcsDelayReserved : 2;
		volatile uint16_t ACSMWrcsWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmrdcspulse {
	struct {
		volatile uint16_t ACSMRdcsDelay         : 7;
		volatile uint16_t ACSMRdcsDelayReserved : 1;
		volatile uint16_t ACSMRdcsWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsminfiniteolrc {
	struct {
		volatile uint16_t ACSMInfiniteOLRC : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmdefaultaddr {
	struct {
		volatile uint16_t ACSMDefaultAddr : 14;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmdefaultcs {
	struct {
		volatile uint16_t ACSMDefaultCs : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmstaticctrl {
	struct {
		volatile uint16_t ACSMPhaseControl : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckwritestaticlopulse {
	struct {
		volatile uint16_t ACSMWckWriteStaticLoDelay         : 6;
		volatile uint16_t ACSMWckWriteStaticLoDelayReserved : 2;
		volatile uint16_t ACSMWckWriteStaticLoWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckwritestatichipulse {
	struct {
		volatile uint16_t ACSMWckWriteStaticHiDelay         : 6;
		volatile uint16_t ACSMWckWriteStaticHiDelayReserved : 2;
		volatile uint16_t ACSMWckWriteStaticHiWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckwritetogglepulse {
	struct {
		volatile uint16_t ACSMWckWriteToggleDelay         : 6;
		volatile uint16_t ACSMWckWriteToggleDelayReserved : 2;
		volatile uint16_t ACSMWckWriteToggleWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckwritefasttogglepulse {
	struct {
		volatile uint16_t ACSMWckWriteFastToggleDelay         : 6;
		volatile uint16_t ACSMWckWriteFastToggleDelayReserved : 2;
		volatile uint16_t ACSMWckWriteFastToggleWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckreadstaticlopulse {
	struct {
		volatile uint16_t ACSMWckReadStaticLoDelay         : 6;
		volatile uint16_t ACSMWckReadStaticLoDelayReserved : 2;
		volatile uint16_t ACSMWckReadStaticLoWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckreadstatichipulse {
	struct {
		volatile uint16_t ACSMWckReadStaticHiDelay         : 6;
		volatile uint16_t ACSMWckReadStaticHiDelayReserved : 2;
		volatile uint16_t ACSMWckReadStaticHiWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckreadtogglepulse {
	struct {
		volatile uint16_t ACSMWckReadToggleDelay         : 6;
		volatile uint16_t ACSMWckReadToggleDelayReserved : 2;
		volatile uint16_t ACSMWckReadToggleWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckreadfasttogglepulse {
	struct {
		volatile uint16_t ACSMWckReadFastToggleDelay         : 6;
		volatile uint16_t ACSMWckReadFastToggleDelayReserved : 2;
		volatile uint16_t ACSMWckReadFastToggleWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckfreqswstaticlopulse {
	struct {
		volatile uint16_t ACSMWckFreqSwStaticLoDelay         : 6;
		volatile uint16_t ACSMWckFreqSwStaticLoDelayReserved : 2;
		volatile uint16_t ACSMWckFreqSwStaticLoWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckfreqswstatichipulse {
	struct {
		volatile uint16_t ACSMWckFreqSwStaticHiDelay         : 6;
		volatile uint16_t ACSMWckFreqSwStaticHiDelayReserved : 2;
		volatile uint16_t ACSMWckFreqSwStaticHiWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckfreqswtogglepulse {
	struct {
		volatile uint16_t ACSMWckFreqSwToggleDelay         : 6;
		volatile uint16_t ACSMWckFreqSwToggleDelayReserved : 2;
		volatile uint16_t ACSMWckFreqSwToggleWidth         : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckfreqswfasttogglepulse {
	struct {
		volatile uint16_t ACSMWckFreqSwFastToggleDelay : 6;
		volatile uint16_t ACSMWckFreqSwFastToggleWidth : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmwckfreerunmode {
	struct {
		volatile uint16_t ACSMWckFreeRunMode_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmlowspeedclockenable {
	struct {
		volatile uint16_t ACSMLowSpeedClockEnable : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_masterreserved {
	struct {
		volatile uint16_t MasterReserved_p0 : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmlowspeedclockdelay {
	struct {
		volatile uint16_t ACSMLowSpeedClockDelay : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmrptcntoverride {
	struct {
		volatile uint16_t ACSMRptCntOverride_p0 : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmrptcntdbl {
	struct {
		volatile uint16_t ACSMRptCntDbl_p0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmparitystatus {
	struct {
		volatile uint16_t ACSMParityStatus : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_pllctrl3 {
	struct {
		volatile uint16_t ReservedPllCtrl3 : 4;
		volatile uint16_t PllMaxRange      : 5;
		volatile uint16_t PllForceCal      : 1;
		volatile uint16_t PllEnCal         : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pllctrl1 {
	struct {
		volatile uint16_t PllCpIntCtrl         : 7;
		volatile uint16_t ReservedPllCpIntCtrl : 1;
		volatile uint16_t PllCpPropCtrl        : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_pllctrl4 {
	struct {
		volatile uint16_t PllCpIntGsCtrl         : 7;
		volatile uint16_t ReservedPllCpIntGsCtrl : 1;
		volatile uint16_t PllCpPropGsCtrl        : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_pllctrl5 {
	struct {
		volatile uint16_t PllDivSel     : 10;
		volatile uint16_t PllV2IMode    : 3;
		volatile uint16_t PllVcoLowFreq : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_pllctrl6 {
	struct {
		volatile uint16_t PllX4Mode : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_plldacvalin {
	struct {
		volatile uint16_t PllDacValIn_p0 : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_atestmode {
	struct {
		volatile uint16_t ATestPrbsEn         : 1;
		volatile uint16_t ATestPrbs7or15Mode  : 1;
		volatile uint16_t ReservedATestMode42 : 3;
		volatile uint16_t ATestPrbsChkmode    : 1;
		volatile uint16_t PrbsDdrMode         : 1;
		volatile uint16_t ReservedATestMode7  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dfimode {
	struct {
		volatile uint16_t Dfi0Enable : 1;
		volatile uint16_t Dfi1Enable : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_mtestpgminfo {
	struct {
		volatile uint16_t MtestPgmInfo : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pmienable {
	struct {
		volatile uint16_t PMIEnable : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_phytid {
	struct {
		volatile uint16_t PhyTID : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_wrlevbits {
	struct {
		volatile uint16_t WrLevForDQSL : 4;
		volatile uint16_t WrLevForDQSU : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_dbyterxentrain {
	struct {
		volatile uint16_t RFU_DbyteRxEnTrain : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_dfi0status {
	struct {
		volatile uint16_t Dfi0Status : 13;
	} bits;
	volatile uint16_t configs;
};

union reg_dfi1status {
	struct {
		volatile uint16_t Dfi1Status : 13;
	} bits;
	volatile uint16_t configs;
};

union reg_memresetl {
	struct {
		volatile uint16_t MemResetLValue  : 1;
		volatile uint16_t ProtectMemReset : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_clrpormemreset {
	struct {
		volatile uint16_t ClrPORMemReset : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pubmode {
	struct {
		volatile uint16_t HwtMemSrc : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dlltrainparam {
	struct {
		volatile uint16_t ExtendPhdTime          : 2;
		volatile uint16_t RxReplicaExtendPhdTime : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtlpcsena {
	struct {
		volatile uint16_t HwtLpCsEnA : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtlpcsenb {
	struct {
		volatile uint16_t HwtLpCsEnB : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtlpcsenbypass {
	struct {
		volatile uint16_t HwtLpCsEnBypass : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtctrl {
	struct {
		volatile uint16_t RFU_HwtCtrl : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dllcontrol {
	struct {
		volatile uint16_t DllResetRelock : 1;
		volatile uint16_t DllResetSlave  : 1;
		volatile uint16_t DllResetRSVD   : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pulsedllupdatephase {
	struct {
		volatile uint16_t RFU_PulseDllUpdatePhase : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtcontrolovr {
	struct {
		volatile uint16_t RFU_HwtControlOvr : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_hwtcontrolval {
	struct {
		volatile uint16_t RFU_HwtControlVal : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_lcdlcalphase {
	struct {
		volatile uint16_t LcdlCalPhase : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_lcdlcalctrl {
	struct {
		volatile uint16_t RFU_LcdlCalCtrl : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_pllupllprogx {
	struct {
		volatile uint16_t PllUPllProg0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_pstate {
	struct {
		volatile uint16_t PState : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_porcontrol {
	struct {
		volatile uint16_t PwrOkDlyCtrl : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pormemreset {
	struct {
		volatile uint16_t PORMemReset : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxfifoinit {
	struct {
		volatile uint16_t RxFifoInitPtr   : 1;
		volatile uint16_t InhibitRxFifoRd : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_forceclkdisable {
	struct {
		volatile uint16_t ForceClkDisable : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_clockingctrl {
	struct {
		volatile uint16_t RFU_ClockingCtrl : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_forceinternalupdate {
	struct {
		volatile uint16_t ForceInternalUpdate : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_phyconfig {
	struct {
		volatile uint16_t PhyConfigDbytes : 4;
		volatile uint16_t PhyConfigDfi    : 2;
		volatile uint16_t PhyConfigRank   : 2;
		volatile uint16_t PhyConfigDmi    : 1;
		volatile uint16_t PhyConfigLp5    : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_lp5mode {
	struct {
		volatile uint16_t LP5Mode : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_forceclkgaterenables {
	struct {
		volatile uint16_t ForcePubDxClkEnHigh : 1;
		volatile uint16_t ForcePubDxClkEnLow  : 1;
		volatile uint16_t ForcePIEClkEnHigh   : 1;
		volatile uint16_t ForcePIEClkEnLow    : 1;
		volatile uint16_t ForceACSMClkEnHigh  : 1;
		volatile uint16_t ForceACSMClkEnLow   : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_snoopcntrl {
	struct {
		volatile uint16_t SnoopCntrl : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmparityinvert {
	struct {
		volatile uint16_t ACSMParityInvert : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdtotxmode {
	struct {
		volatile uint16_t AsyncDTOTxMode : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdtotxen {
	struct {
		volatile uint16_t AsyncDTOTxEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncdtotxdata {
	struct {
		volatile uint16_t AsyncDTOTxData : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_masupdgoodctr {
	struct {
		volatile uint16_t MasUpdGoodCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_phyupd0goodctr {
	struct {
		volatile uint16_t PhyUpd0GoodCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_phyupd1goodctr {
	struct {
		volatile uint16_t PhyUpd1GoodCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_ctlupd0goodctr {
	struct {
		volatile uint16_t CtlUpd0GoodCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_ctlupd1goodctr {
	struct {
		volatile uint16_t CtlUpd1GoodCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_masupdfailctr {
	struct {
		volatile uint16_t MasUpdFailCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_phyupd0failctr {
	struct {
		volatile uint16_t PhyUpd0FailCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_phyupd1failctr {
	struct {
		volatile uint16_t PhyUpd1FailCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_phyperfctrenable {
	struct {
		volatile uint16_t MasUpdGoodCtl  : 1;
		volatile uint16_t PhyUpd0GoodCtl : 1;
		volatile uint16_t PhyUpd1GoodCtl : 1;
		volatile uint16_t CtlUpd0GoodCtl : 1;
		volatile uint16_t CtlUpd1GoodCtl : 1;
		volatile uint16_t MasUpdFailCtl  : 1;
		volatile uint16_t PhyUpd0FailCtl : 1;
		volatile uint16_t PhyUpd1FailCtl : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_ppgcfltcfgx {
	struct {
		volatile uint16_t RFU_PpgcFltCfg0 : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_pllpwrdn {
	struct {
		volatile uint16_t PllPwrDn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pllctrl0 {
	struct {
		volatile uint16_t PllLockCntSel         : 1;
		volatile uint16_t ReservedPllLockCntSel : 3;
		volatile uint16_t PllLockPhSel          : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_plltst {
	struct {
		volatile uint16_t PllAnaTstEn  : 1;
		volatile uint16_t PllAnaTstSel : 6;
		volatile uint16_t PllDigTstSel : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_plllockstatus {
	struct {
		volatile uint16_t PllLockStatus : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pllendofcal {
	struct {
		volatile uint16_t PllEndofCal : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pllstandbyeff {
	struct {
		volatile uint16_t PllStandbyEff : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_plldacvalout {
	struct {
		volatile uint16_t PllDacValOut : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestseq {
	struct {
		volatile uint16_t RFU_DlyTestSeq : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestringselx {
	struct {
		volatile uint16_t DlyTestRingSel1 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestcntdficlkiv {
	struct {
		volatile uint16_t DlyTestCntDfiClkIV : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestcntdficlk {
	struct {
		volatile uint16_t DlyTestCntDfiClk : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_plllockedstatus {
	struct {
		volatile uint16_t PllLocked   : 1;
		volatile uint16_t PllUnlocked : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_plllockedcontrol {
	struct {
		volatile uint16_t PllLockedClear        : 1;
		volatile uint16_t PllLockedHiCtrMode    : 1;
		volatile uint16_t PllLockedTransCtrMode : 1;
		volatile uint16_t PllLockedCtrsEnable   : 1;
		volatile uint16_t PllLockedCtrsClear    : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_plllockedhictr {
	struct {
		volatile uint16_t PllLockedHiCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_plllockedtransctr {
	struct {
		volatile uint16_t PllLockedTransCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_pllstandby {
	struct {
		volatile uint16_t PllStandby : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pllbypassmode {
	struct {
		volatile uint16_t PllBypassMode : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_pllstartlock {
	struct {
		volatile uint16_t PllPreset    : 1;
		volatile uint16_t PllGearShift : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_lcdldbgcntl {
	struct {
		volatile uint16_t LcdlFineOvrVal      : 9;
		volatile uint16_t LcdlFineOvr         : 1;
		volatile uint16_t LcdlFineSnap        : 1;
		volatile uint16_t LcdlTstEnable       : 1;
		volatile uint16_t LcdlFineSeed2OvrVal : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_lcdldbgcntl2 {
	struct {
		volatile uint16_t LcdlStatusSel    : 5;
		volatile uint16_t AcLcdlFineOvrVal : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_custphyrev {
	struct {
		volatile uint16_t CUSTPHYREV : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_phyrev {
	struct {
		volatile uint16_t PHYREV : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_fspstate {
	struct {
		volatile uint16_t DramFsp0xPhyPs : 5;
		volatile uint16_t DramFsp1xPhyPs : 5;
		volatile uint16_t DramFsp2xPhyPs : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_fspskiplist {
	struct {
		volatile uint16_t FspDfiSkip0 : 5;
		volatile uint16_t FspDfiSkip1 : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_txrdptrinit {
	struct {
		volatile uint16_t TxRdPtrInit : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dfiinitcomplete {
	struct {
		volatile uint16_t DfiInitComplete : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxfifochecks {
	struct {
		volatile uint16_t DoFrequentRxFifoChecks : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinterruptenable {
	struct {
		volatile uint16_t PhyTrngCmpltEn     : 1;
		volatile uint16_t PhyInitCmpltEn     : 1;
		volatile uint16_t PhyTrngFailEn      : 1;
		volatile uint16_t PhyFWReservedEn    : 5;
		volatile uint16_t PhyAcsmParityErrEn : 1;
		volatile uint16_t PhyPsDmaParityEn   : 1;
		volatile uint16_t PhyRxFifoCheckEn   : 1;
		volatile uint16_t PhyEccEn           : 1;
		volatile uint16_t PhyHWReservedEn    : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinterruptfwcontrol {
	struct {
		volatile uint16_t PhyTrngCmpltFW  : 1;
		volatile uint16_t PhyInitCmpltFW  : 1;
		volatile uint16_t PhyTrngFailFW   : 1;
		volatile uint16_t PhyFWReservedFW : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinterruptmask {
	struct {
		volatile uint16_t PhyTrngCmpltMsk     : 1;
		volatile uint16_t PhyInitCmpltMsk     : 1;
		volatile uint16_t PhyTrngFailMsk      : 1;
		volatile uint16_t PhyFWReservedMsk    : 5;
		volatile uint16_t PhyAcsmParityErrMsk : 1;
		volatile uint16_t PhyPsDmaParityMsk   : 1;
		volatile uint16_t PhyRxFifoCheckMsk   : 1;
		volatile uint16_t PhyEccMsk           : 1;
		volatile uint16_t PhyHWReservedMsk    : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinterruptclear {
	struct {
		volatile uint16_t PhyTrngCmpltClr     : 1;
		volatile uint16_t PhyInitCmpltClr     : 1;
		volatile uint16_t PhyTrngFailClr      : 1;
		volatile uint16_t PhyFWReservedClr    : 5;
		volatile uint16_t PhyAcsmParityErrClr : 1;
		volatile uint16_t PhyPsDmaParityClr   : 1;
		volatile uint16_t PhyRxFifoCheckClr   : 1;
		volatile uint16_t PhyEccClr           : 1;
		volatile uint16_t PhyHWReservedClr    : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinterruptstatus {
	struct {
		volatile uint16_t PhyTrngCmplt     : 1;
		volatile uint16_t PhyInitCmplt     : 1;
		volatile uint16_t PhyTrngFail      : 1;
		volatile uint16_t PhyFWReserved    : 5;
		volatile uint16_t PhyAcsmParityErr : 1;
		volatile uint16_t PhyPsDmaParity   : 1;
		volatile uint16_t PhyRxFifoCheck   : 1;
		volatile uint16_t PhyEccErr        : 1;
		volatile uint16_t PhyHWReserved    : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinterruptoverride {
	struct {
		volatile uint16_t PhyInterruptOverride : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmptrxlatx {
	struct {
		volatile uint16_t AcsmStartAddrVal0 : 8;
		volatile uint16_t AcsmStopAddrVal0  : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdldbgcntl {
	struct {
		volatile uint16_t RxReplicaLcdlFineOvrVal : 9;
		volatile uint16_t RxReplicaLcdlFineOvr    : 1;
		volatile uint16_t RxReplicaLcdlFineSnap   : 1;
		volatile uint16_t RxReplicaLcdlTstEnable  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdldbgcntl2 {
	struct {
		volatile uint16_t RxReplicaLcdlStickyUnlockThreshold : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicadllgainctl {
	struct {
		volatile uint16_t RxReplicaDllGainIV : 4;
		volatile uint16_t RxReplicaDllGainTV : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicadlllockparam {
	struct {
		volatile uint16_t RFU_RxReplicaDllLockParam_p0 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdlcalphase {
	struct {
		volatile uint16_t RxReplicaLcdlCalPhase : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_rxreplicalcdlcalctrl {
	struct {
		volatile uint16_t RFU_RxReplicaLcdlCalCtrl : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_acsmnopaddr {
	struct {
		volatile uint16_t ACSMNopAddr : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_pclkgatecontrol {
	struct {
		volatile uint16_t PclkEn0         : 2;
		volatile uint16_t ReservedPclkEn0 : 2;
		volatile uint16_t PclkEn1         : 2;
		volatile uint16_t ReservedPclkEn1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalrzn {
	struct {
		volatile uint16_t ZCalStrenCodePU : 8;
		volatile uint16_t ZCalStrenCodePD : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalbasectrl {
	struct {
		volatile uint16_t ZCalBasePU            : 1;
		volatile uint16_t ZCalBasePD            : 1;
		volatile uint16_t ReservedZCalBase      : 2;
		volatile uint16_t ZCalTxModeCtl         : 3;
		volatile uint16_t ReservedZCalTxModeCtl : 1;
		volatile uint16_t ZCalClkDis            : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompvref {
	struct {
		volatile uint16_t ZCalCompVrefDAC         : 7;
		volatile uint16_t ReservedZCalCompVrefDAC : 1;
		volatile uint16_t ZCalDACRangeSel         : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalrate {
	struct {
		volatile uint16_t ZCalInterval : 4;
		volatile uint16_t ZCalOnce     : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalctrl {
	struct {
		volatile uint16_t ReservedZCalCancelRoundErrDis : 1;
		volatile uint16_t ReservedZCalSlowComp          : 1;
		volatile uint16_t ZCalPURoundUp                 : 1;
		volatile uint16_t ZCalPDRoundUp                 : 1;
		volatile uint16_t ZCalMaxTestsNumber            : 9;
		volatile uint16_t ZCalDoubleLoopEn              : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompinvert {
	struct {
		volatile uint16_t ZCalCompInvertComp : 1;
		volatile uint16_t ZCalCompInvertPU   : 1;
		volatile uint16_t ZCalCompInvertPD   : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompoffset {
	struct {
		volatile uint16_t ZCalCompOffsetVal : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpuoffset {
	struct {
		volatile uint16_t ZCalPUOffsetVal : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompovr {
	struct {
		volatile uint16_t ZCalCompOvrEn          : 1;
		volatile uint16_t ReservedZCalCompOvrEn  : 7;
		volatile uint16_t ZCalCompOvrVal         : 7;
		volatile uint16_t ReservedZCalCompOvrVal : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpuovr {
	struct {
		volatile uint16_t ZCalPUOvrEn         : 1;
		volatile uint16_t ReservedZCalPUOvrEn : 7;
		volatile uint16_t ZCalPUOvrVal        : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompctrl {
	struct {
		volatile uint16_t ZCalCompGainCurrAdj  : 8;
		volatile uint16_t ZCalCompGainResAdj   : 1;
		volatile uint16_t ZCalCompBiasBypassEn : 1;
		volatile uint16_t ZCalCompBiasPowerUp  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalslewratectrl {
	struct {
		volatile uint16_t ZCalTxSlewPU : 4;
		volatile uint16_t ZCalTxSlewPD : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalclrfirstrundone {
	struct {
		volatile uint16_t ZCalClrFirstRunDone : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpdsearchgaintv {
	struct {
		volatile uint16_t ZCalPDSearchGainTVVal  : 4;
		volatile uint16_t ZCalPDSearchGainTVValB : 4;
		volatile uint16_t ZCalPDSearchGainTVAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalanasettlingtime {
	struct {
		volatile uint16_t ZCalAnaSettlingTime : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalreset {
	struct {
		volatile uint16_t ZCalReset : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalrun {
	struct {
		volatile uint16_t ZCalRun : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalbusy {
	struct {
		volatile uint16_t ZCalBusy : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompresult {
	struct {
		volatile uint16_t ZCalCompResult : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpuresult {
	struct {
		volatile uint16_t ZCalPUResult : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpdresult {
	struct {
		volatile uint16_t ZCalPDResult : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcodepu {
	struct {
		volatile uint16_t ZCalCodePU : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcodepd {
	struct {
		volatile uint16_t ZCalCodePD : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompsearchseed {
	struct {
		volatile uint16_t ZCalCompSearchSeedVal         : 7;
		volatile uint16_t ReservedZCalCompSearchSeedVal : 1;
		volatile uint16_t ZCalCompSearchSeedAuto        : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpusearchseed {
	struct {
		volatile uint16_t ZCalPUSearchSeedVal  : 8;
		volatile uint16_t ZCalPUSearchSeedAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpdsearchseed {
	struct {
		volatile uint16_t ZCalPDSearchSeedVal  : 8;
		volatile uint16_t ZCalPDSearchSeedAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompsearchgainiv {
	struct {
		volatile uint16_t ZCalCompSearchGainIVVal  : 4;
		volatile uint16_t ZCalCompSearchGainIVValB : 4;
		volatile uint16_t ZCalCompSearchGainIVAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalcompsearchgaintv {
	struct {
		volatile uint16_t ZCalCompSearchGainTVVal  : 4;
		volatile uint16_t ZCalCompSearchGainTVValB : 4;
		volatile uint16_t ZCalCompSearchGainTVAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpusearchgainiv {
	struct {
		volatile uint16_t ZCalPUSearchGainIVVal  : 4;
		volatile uint16_t ZCalPUSearchGainIVValB : 4;
		volatile uint16_t ZCalPUSearchGainIVAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpusearchgaintv {
	struct {
		volatile uint16_t ZCalPUSearchGainTVVal  : 4;
		volatile uint16_t ZCalPUSearchGainTVValB : 4;
		volatile uint16_t ZCalPUSearchGainTVAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zcalpdsearchgainiv {
	struct {
		volatile uint16_t ZCalPDSearchGainIVVal  : 4;
		volatile uint16_t ZCalPDSearchGainIVValB : 4;
		volatile uint16_t ZCalPDSearchGainIVAuto : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zqupdate {
	struct {
		volatile uint16_t ZQUpdate : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalcodepu {
	struct {
		volatile uint16_t ZQCalCodePU : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalcodepd {
	struct {
		volatile uint16_t ZQCalCodePD : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalbasectrl {
	struct {
		volatile uint16_t ZQCalBasePU : 1;
		volatile uint16_t ZQCalBasePD : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalcodeoffsetpu {
	struct {
		volatile uint16_t ZQCalCodeOffsetValPU : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalcodeoffsetpd {
	struct {
		volatile uint16_t ZQCalCodeOffsetValPD : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalcodeovrpu {
	struct {
		volatile uint16_t ZQCalCodeOvrEnPU         : 1;
		volatile uint16_t ReservedZQCalCodeOvrEnPU : 7;
		volatile uint16_t ZQCalCodeOvrValPU        : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_zqcalcodeovrpd {
	struct {
		volatile uint16_t ZQCalCodeOvrEnPD         : 1;
		volatile uint16_t ReservedZQCalCodeOvrEnPD : 7;
		volatile uint16_t ZQCalCodeOvrValPD        : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_vrefdacrefctl {
	struct {
		volatile uint16_t DacRefModeCtl : 1;
		volatile uint16_t DacRefPwrDn   : 1;
		volatile uint16_t InAObsEn      : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancecmos0 {
	struct {
		volatile uint16_t TxStrenCodePUCMOS0         : 2;
		volatile uint16_t ReservedTxStrenCodePUCMOS0 : 2;
		volatile uint16_t TxStrenCodePDCMOS0         : 2;
		volatile uint16_t ReservedTxStrenCodePDCMOS0 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancecmos1 {
	struct {
		volatile uint16_t TxStrenCodePUCMOS1         : 2;
		volatile uint16_t ReservedTxStrenCodePUCMOS1 : 2;
		volatile uint16_t TxStrenCodePDCMOS1         : 2;
		volatile uint16_t ReservedTxStrenCodePDCMOS1 : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_actxdly {
	struct {
		volatile uint16_t ACTxDly_r0_p0 : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_cktxdly {
	struct {
		volatile uint16_t CKTxDly_p0 : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_acreserved0 {
	struct {
		volatile uint16_t AcReserved0_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_acreserved1 {
	struct {
		volatile uint16_t AcReserved1_p0 : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_txckdcactrlckt {
	struct {
		volatile uint16_t TxCKDcaFinePDT : 4;
		volatile uint16_t TxCKDcaFinePUT : 4;
		volatile uint16_t TxCKDcaCoarseT : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txckdcactrlckc {
	struct {
		volatile uint16_t TxCKDcaFinePDC : 4;
		volatile uint16_t TxCKDcaFinePUC : 4;
		volatile uint16_t TxCKDcaCoarseC : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txacdcactrl {
	struct {
		volatile uint16_t TxACDcaCoarse : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_txmodectlse1 {
	struct {
		volatile uint16_t TxModeCtlSE1_p0 : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_txslewse1 {
	struct {
		volatile uint16_t TxSlewPUSE1 : 4;
		volatile uint16_t TxSlewPDSE1 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_rxmodectlse1 {
	struct {
		volatile uint16_t RxModeCtlSE1_p0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_tximpedancese1 {
	struct {
		volatile uint16_t TxStrenCodePUSE1 : 8;
		volatile uint16_t TxStrenCodePDSE1 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_odtimpedancese1 {
	struct {
		volatile uint16_t OdtStrenCodePUSE1 : 8;
		volatile uint16_t OdtStrenCodePDSE1 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_acvrefdac0 {
	struct {
		volatile uint16_t AcVrefDAC0_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_acvrefdac1 {
	struct {
		volatile uint16_t AcVrefDAC1_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_acvrefdac2 {
	struct {
		volatile uint16_t AcVrefDAC2_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_acvrefdac3 {
	struct {
		volatile uint16_t AcVrefDAC3_p0 : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_acdiffctl {
	struct {
		volatile uint16_t RxRsmResetCK            : 1;
		volatile uint16_t RxRsmCreditFifoWrInitCK : 1;
		volatile uint16_t RxDqsRcvPDClkEnCK       : 1;
		volatile uint16_t RxDqsRcvPDClkEnTrackCK  : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_accoreloopbackmode {
	struct {
		volatile uint16_t AcCoreLoopBackMode : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acloopbacken {
	struct {
		volatile uint16_t AcLoopBackEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acrxpowerdown {
	struct {
		volatile uint16_t AcRxPowerDown : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acrxstandbyen {
	struct {
		volatile uint16_t AcRxStandbyEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acdigstrobemode {
	struct {
		volatile uint16_t AcDigStrobeMode : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_acdigstrobegensel {
	struct {
		volatile uint16_t AcDigStrobeGenSel : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acdigstrobepat {
	struct {
		volatile uint16_t AcDigStrobePat : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_acodten {
	struct {
		volatile uint16_t AcOdtEn : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_acrxstrobeenpat {
	struct {
		volatile uint16_t AcRxStrobeEnPat : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca0todfi {
	struct {
		volatile uint16_t MapCA0toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca1todfi {
	struct {
		volatile uint16_t MapCA1toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca2todfi {
	struct {
		volatile uint16_t MapCA2toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca3todfi {
	struct {
		volatile uint16_t MapCA3toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca4todfi {
	struct {
		volatile uint16_t MapCA4toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca5todfi {
	struct {
		volatile uint16_t MapCA5toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_mapca6todfi {
	struct {
		volatile uint16_t MapCA6toDfi : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncactxmode {
	struct {
		volatile uint16_t AsyncAcTxMode : 12;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncacrxmode {
	struct {
		volatile uint16_t AsyncAcRxMode : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncactxen {
	struct {
		volatile uint16_t AsyncAcTxEn : 12;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncactxdata {
	struct {
		volatile uint16_t AsyncAcTxData : 12;
	} bits;
	volatile uint16_t configs;
};

union reg_asyncacrxdata {
	struct {
		volatile uint16_t AsyncAcRxData : 10;
	} bits;
	volatile uint16_t configs;
};

union reg_dfihandshakedelays {
	struct {
		volatile uint16_t PhyUpdAckDelay  : 4;
		volatile uint16_t PhyUpdReqDelay  : 4;
		volatile uint16_t CtrlUpdAckDelay : 4;
		volatile uint16_t CtrlUpdReqDelay : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_dfiphyupd {
	struct {
		volatile uint16_t DFIPHYUPDCNT  : 4;
		volatile uint16_t DFIPHYUPDRESP : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_dfilpctrlen {
	struct {
		volatile uint16_t DfiLpCtrlEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dfilpdataen {
	struct {
		volatile uint16_t DfiLpDataEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dynodtencntrl {
	struct {
		volatile uint16_t DbyteDynOdtEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_cabustrien {
	struct {
		volatile uint16_t CaBusTriEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_aclndisable {
	struct {
		volatile uint16_t AcLnDisable : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_dficlkaclndis {
	struct {
		volatile uint16_t DfiClkAcLnDis : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_pclkaclndis {
	struct {
		volatile uint16_t PClkAcLnDis : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_aclcdlcalphdetout {
	struct {
		volatile uint16_t AcLcdlCalPhDetOut : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_atestprbserrcntsex {
	struct {
		volatile uint16_t ATestPrbsErrCntSE0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_acpdsamplesecx {
	struct {
		volatile uint16_t AcPDsampleSEC0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acpdsamplediff {
	struct {
		volatile uint16_t PDsampleT : 1;
		volatile uint16_t PDsampleC : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_acphase1ui {
	struct {
		volatile uint16_t AcPhase1UI : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_aclcdlstatus {
	struct {
		volatile uint16_t AcLcdlFineSnapVal  : 9;
		volatile uint16_t AcLcdlPhdSnapVal   : 1;
		volatile uint16_t AcLcdlStickyLock   : 1;
		volatile uint16_t AcLcdlStickyUnlock : 1;
		volatile uint16_t AcLcdlLiveLock     : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_aclcdlstatusx {
	struct {
		volatile uint16_t AcLcdlCntSamePhdSnapVal : 5;
	} bits;
	volatile uint16_t configs;
};

union reg_dlytestcntringoscaclcdlx {
	struct {
		volatile uint16_t DlyTestCntRingOscAclcdl0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_ppgcctrlx {
	struct {
		volatile uint16_t RFU_PPGCCtrl1 : 4;
		volatile uint16_t reserved : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly0 {
	struct {
		volatile uint16_t PrbsTapDly0_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly1 {
	struct {
		volatile uint16_t PrbsTapDly1_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly2 {
	struct {
		volatile uint16_t PrbsTapDly2_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly3 {
	struct {
		volatile uint16_t PrbsTapDly3_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly4 {
	struct {
		volatile uint16_t PrbsTapDly4_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly5 {
	struct {
		volatile uint16_t PrbsTapDly5_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly6 {
	struct {
		volatile uint16_t PrbsTapDly6_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbstapdly7 {
	struct {
		volatile uint16_t PrbsTapDly7_i0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_genprbsbytex {
	struct {
		volatile uint16_t GenPrbsByte0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbsgenctl {
	struct {
		volatile uint16_t RFU_PrbsGenCtl : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_prbsgenstatelo {
	struct {
		volatile uint16_t PrbsGenStateLo : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbsgenstatehi {
	struct {
		volatile uint16_t PrbsGenStateHi : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_prbschkstatelo {
	struct {
		volatile uint16_t PrbsChkStateLo : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_prbschkstatehi {
	struct {
		volatile uint16_t PrbsChkStateHi : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_prbsgenctl1 {
	struct {
		volatile uint16_t RFU_PrbsGenCtl1 : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_ppgcmskpatx {
	struct {
		volatile uint16_t PpgcMskPat0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_ppgcgenoutputinvertmode {
	struct {
		volatile uint16_t PpgcGenOutputInvertMode : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_ppgcchkoutputinvertmode {
	struct {
		volatile uint16_t PpgcChkOutputInvertMode : 9;
	} bits;
	volatile uint16_t configs;
};

union reg_presequencereg0b0sx {
	struct {
		volatile uint16_t PreSequenceReg0b0s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_presequencereg0b1sx {
	struct {
		volatile uint16_t PreSequenceReg0b1s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_postsequencereg0b0sx {
	struct {
		volatile uint16_t PostSequenceReg0b0s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_postsequencereg0b1sx {
	struct {
		volatile uint16_t PostSequenceReg0b1s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdisableflagx {
	struct {
		volatile uint16_t Seq0BDisableFlag0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_startvector0bx {
	struct {
		volatile uint16_t RFU_StartVector0b0 : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bwaitcondsel {
	struct {
		volatile uint16_t Seq0bWaitCondSel : 3;
	} bits;
	volatile uint16_t configs;
};

union reg_phyinlpx {
	struct {
		volatile uint16_t PhyInLP3 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b0sx {
	struct {
		volatile uint16_t SequenceReg0b0s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b1sx {
	struct {
		volatile uint16_t SequenceReg0b1s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b2sx {
	struct {
		volatile uint16_t SequenceReg0b2s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b3sx {
	struct {
		volatile uint16_t SequenceReg0b3s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b4sx {
	struct {
		volatile uint16_t SequenceReg0b4s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b5sx {
	struct {
		volatile uint16_t SequenceReg0b5s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b6sx {
	struct {
		volatile uint16_t SequenceReg0b6s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b7sx {
	struct {
		volatile uint16_t SequenceReg0b7s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b8sx {
	struct {
		volatile uint16_t SequenceReg0b8s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b9sx {
	struct {
		volatile uint16_t SequenceReg0b9s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b10sx {
	struct {
		volatile uint16_t SequenceReg0b10s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b11sx {
	struct {
		volatile uint16_t SequenceReg0b11s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b12sx {
	struct {
		volatile uint16_t SequenceReg0b12s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b13sx {
	struct {
		volatile uint16_t SequenceReg0b13s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b14sx {
	struct {
		volatile uint16_t SequenceReg0b14s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b15sx {
	struct {
		volatile uint16_t SequenceReg0b15s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b16sx {
	struct {
		volatile uint16_t SequenceReg0b16s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b17sx {
	struct {
		volatile uint16_t SequenceReg0b17s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b18sx {
	struct {
		volatile uint16_t SequenceReg0b18s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b19sx {
	struct {
		volatile uint16_t SequenceReg0b19s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b20sx {
	struct {
		volatile uint16_t SequenceReg0b20s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b21sx {
	struct {
		volatile uint16_t SequenceReg0b21s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b22sx {
	struct {
		volatile uint16_t SequenceReg0b22s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b23sx {
	struct {
		volatile uint16_t SequenceReg0b23s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b24sx {
	struct {
		volatile uint16_t SequenceReg0b24s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b25sx {
	struct {
		volatile uint16_t SequenceReg0b25s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b26sx {
	struct {
		volatile uint16_t SequenceReg0b26s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b27sx {
	struct {
		volatile uint16_t SequenceReg0b27s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b28sx {
	struct {
		volatile uint16_t SequenceReg0b28s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b29sx {
	struct {
		volatile uint16_t SequenceReg0b29s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b30sx {
	struct {
		volatile uint16_t SequenceReg0b30s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b31sx {
	struct {
		volatile uint16_t SequenceReg0b31s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b32sx {
	struct {
		volatile uint16_t SequenceReg0b32s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b33sx {
	struct {
		volatile uint16_t SequenceReg0b33s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b34sx {
	struct {
		volatile uint16_t SequenceReg0b34s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b35sx {
	struct {
		volatile uint16_t SequenceReg0b35s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b36sx {
	struct {
		volatile uint16_t SequenceReg0b36s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b37sx {
	struct {
		volatile uint16_t SequenceReg0b37s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b38sx {
	struct {
		volatile uint16_t SequenceReg0b38s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b39sx {
	struct {
		volatile uint16_t SequenceReg0b39s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b40sx {
	struct {
		volatile uint16_t SequenceReg0b40s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b41sx {
	struct {
		volatile uint16_t SequenceReg0b41s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b42sx {
	struct {
		volatile uint16_t SequenceReg0b42s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b43sx {
	struct {
		volatile uint16_t SequenceReg0b43s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b44sx {
	struct {
		volatile uint16_t SequenceReg0b44s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b45sx {
	struct {
		volatile uint16_t SequenceReg0b45s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b46sx {
	struct {
		volatile uint16_t SequenceReg0b46s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b47sx {
	struct {
		volatile uint16_t SequenceReg0b47s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b48sx {
	struct {
		volatile uint16_t SequenceReg0b48s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b49sx {
	struct {
		volatile uint16_t SequenceReg0b49s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b50sx {
	struct {
		volatile uint16_t SequenceReg0b50s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b51sx {
	struct {
		volatile uint16_t SequenceReg0b51s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b52sx {
	struct {
		volatile uint16_t SequenceReg0b52s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b53sx {
	struct {
		volatile uint16_t SequenceReg0b53s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b54sx {
	struct {
		volatile uint16_t SequenceReg0b54s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b55sx {
	struct {
		volatile uint16_t SequenceReg0b55s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b56sx {
	struct {
		volatile uint16_t SequenceReg0b56s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b57sx {
	struct {
		volatile uint16_t SequenceReg0b57s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b58sx {
	struct {
		volatile uint16_t SequenceReg0b58s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b59sx {
	struct {
		volatile uint16_t SequenceReg0b59s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b60sx {
	struct {
		volatile uint16_t SequenceReg0b60s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b61sx {
	struct {
		volatile uint16_t SequenceReg0b61s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b62sx {
	struct {
		volatile uint16_t SequenceReg0b62s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b63sx {
	struct {
		volatile uint16_t SequenceReg0b63s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b64sx {
	struct {
		volatile uint16_t SequenceReg0b64s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b65sx {
	struct {
		volatile uint16_t SequenceReg0b65s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b66sx {
	struct {
		volatile uint16_t SequenceReg0b66s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b67sx {
	struct {
		volatile uint16_t SequenceReg0b67s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b68sx {
	struct {
		volatile uint16_t SequenceReg0b68s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b69sx {
	struct {
		volatile uint16_t SequenceReg0b69s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b70sx {
	struct {
		volatile uint16_t SequenceReg0b70s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b71sx {
	struct {
		volatile uint16_t SequenceReg0b71s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b72sx {
	struct {
		volatile uint16_t SequenceReg0b72s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b73sx {
	struct {
		volatile uint16_t SequenceReg0b73s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b74sx {
	struct {
		volatile uint16_t SequenceReg0b74s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b75sx {
	struct {
		volatile uint16_t SequenceReg0b75s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b76sx {
	struct {
		volatile uint16_t SequenceReg0b76s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b77sx {
	struct {
		volatile uint16_t SequenceReg0b77s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b78sx {
	struct {
		volatile uint16_t SequenceReg0b78s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b79sx {
	struct {
		volatile uint16_t SequenceReg0b79s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b80sx {
	struct {
		volatile uint16_t SequenceReg0b80s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b81sx {
	struct {
		volatile uint16_t SequenceReg0b81s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b82sx {
	struct {
		volatile uint16_t SequenceReg0b82s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b83sx {
	struct {
		volatile uint16_t SequenceReg0b83s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b84sx {
	struct {
		volatile uint16_t SequenceReg0b84s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b85sx {
	struct {
		volatile uint16_t SequenceReg0b85s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b86sx {
	struct {
		volatile uint16_t SequenceReg0b86s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b87sx {
	struct {
		volatile uint16_t SequenceReg0b87s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b88sx {
	struct {
		volatile uint16_t SequenceReg0b88s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b89sx {
	struct {
		volatile uint16_t SequenceReg0b89s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b90sx {
	struct {
		volatile uint16_t SequenceReg0b90s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b91sx {
	struct {
		volatile uint16_t SequenceReg0b91s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b92sx {
	struct {
		volatile uint16_t SequenceReg0b92s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b93sx {
	struct {
		volatile uint16_t SequenceReg0b93s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b94sx {
	struct {
		volatile uint16_t SequenceReg0b94s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b95sx {
	struct {
		volatile uint16_t SequenceReg0b95s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b96sx {
	struct {
		volatile uint16_t SequenceReg0b96s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b97sx {
	struct {
		volatile uint16_t SequenceReg0b97s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b98sx {
	struct {
		volatile uint16_t SequenceReg0b98s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b99sx {
	struct {
		volatile uint16_t SequenceReg0b99s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b100sx {
	struct {
		volatile uint16_t SequenceReg0b100s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b101sx {
	struct {
		volatile uint16_t SequenceReg0b101s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b102sx {
	struct {
		volatile uint16_t SequenceReg0b102s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b103sx {
	struct {
		volatile uint16_t SequenceReg0b103s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b104sx {
	struct {
		volatile uint16_t SequenceReg0b104s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b105sx {
	struct {
		volatile uint16_t SequenceReg0b105s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b106sx {
	struct {
		volatile uint16_t SequenceReg0b106s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b107sx {
	struct {
		volatile uint16_t SequenceReg0b107s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b108sx {
	struct {
		volatile uint16_t SequenceReg0b108s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b109sx {
	struct {
		volatile uint16_t SequenceReg0b109s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b110sx {
	struct {
		volatile uint16_t SequenceReg0b110s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b111sx {
	struct {
		volatile uint16_t SequenceReg0b111s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b112sx {
	struct {
		volatile uint16_t SequenceReg0b112s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b113sx {
	struct {
		volatile uint16_t SequenceReg0b113s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b114sx {
	struct {
		volatile uint16_t SequenceReg0b114s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b115sx {
	struct {
		volatile uint16_t SequenceReg0b115s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b116sx {
	struct {
		volatile uint16_t SequenceReg0b116s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b117sx {
	struct {
		volatile uint16_t SequenceReg0b117s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b118sx {
	struct {
		volatile uint16_t SequenceReg0b118s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b119sx {
	struct {
		volatile uint16_t SequenceReg0b119s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b120sx {
	struct {
		volatile uint16_t SequenceReg0b120s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b121sx {
	struct {
		volatile uint16_t SequenceReg0b121s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b122sx {
	struct {
		volatile uint16_t SequenceReg0b122s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b123sx {
	struct {
		volatile uint16_t SequenceReg0b123s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b124sx {
	struct {
		volatile uint16_t SequenceReg0b124s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b125sx {
	struct {
		volatile uint16_t SequenceReg0b125s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b126sx {
	struct {
		volatile uint16_t SequenceReg0b126s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b127sx {
	struct {
		volatile uint16_t SequenceReg0b127s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b128sx {
	struct {
		volatile uint16_t SequenceReg0b128s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b129sx {
	struct {
		volatile uint16_t SequenceReg0b129s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b130sx {
	struct {
		volatile uint16_t SequenceReg0b130s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b131sx {
	struct {
		volatile uint16_t SequenceReg0b131s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b132sx {
	struct {
		volatile uint16_t SequenceReg0b132s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b133sx {
	struct {
		volatile uint16_t SequenceReg0b133s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b134sx {
	struct {
		volatile uint16_t SequenceReg0b134s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b135sx {
	struct {
		volatile uint16_t SequenceReg0b135s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b136sx {
	struct {
		volatile uint16_t SequenceReg0b136s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b137sx {
	struct {
		volatile uint16_t SequenceReg0b137s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b138sx {
	struct {
		volatile uint16_t SequenceReg0b138s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b139sx {
	struct {
		volatile uint16_t SequenceReg0b139s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b140sx {
	struct {
		volatile uint16_t SequenceReg0b140s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b141sx {
	struct {
		volatile uint16_t SequenceReg0b141s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b142sx {
	struct {
		volatile uint16_t SequenceReg0b142s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b143sx {
	struct {
		volatile uint16_t SequenceReg0b143s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b144sx {
	struct {
		volatile uint16_t SequenceReg0b144s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b145sx {
	struct {
		volatile uint16_t SequenceReg0b145s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b146sx {
	struct {
		volatile uint16_t SequenceReg0b146s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b147sx {
	struct {
		volatile uint16_t SequenceReg0b147s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b148sx {
	struct {
		volatile uint16_t SequenceReg0b148s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b149sx {
	struct {
		volatile uint16_t SequenceReg0b149s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b150sx {
	struct {
		volatile uint16_t SequenceReg0b150s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b151sx {
	struct {
		volatile uint16_t SequenceReg0b151s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b152sx {
	struct {
		volatile uint16_t SequenceReg0b152s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b153sx {
	struct {
		volatile uint16_t SequenceReg0b153s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b154sx {
	struct {
		volatile uint16_t SequenceReg0b154s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b155sx {
	struct {
		volatile uint16_t SequenceReg0b155s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b156sx {
	struct {
		volatile uint16_t SequenceReg0b156s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b157sx {
	struct {
		volatile uint16_t SequenceReg0b157s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b158sx {
	struct {
		volatile uint16_t SequenceReg0b158s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b159sx {
	struct {
		volatile uint16_t SequenceReg0b159s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b160sx {
	struct {
		volatile uint16_t SequenceReg0b160s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b161sx {
	struct {
		volatile uint16_t SequenceReg0b161s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b162sx {
	struct {
		volatile uint16_t SequenceReg0b162s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b163sx {
	struct {
		volatile uint16_t SequenceReg0b163s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b164sx {
	struct {
		volatile uint16_t SequenceReg0b164s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b165sx {
	struct {
		volatile uint16_t SequenceReg0b165s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b166sx {
	struct {
		volatile uint16_t SequenceReg0b166s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b167sx {
	struct {
		volatile uint16_t SequenceReg0b167s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b168sx {
	struct {
		volatile uint16_t SequenceReg0b168s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b169sx {
	struct {
		volatile uint16_t SequenceReg0b169s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b170sx {
	struct {
		volatile uint16_t SequenceReg0b170s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b171sx {
	struct {
		volatile uint16_t SequenceReg0b171s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b172sx {
	struct {
		volatile uint16_t SequenceReg0b172s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b173sx {
	struct {
		volatile uint16_t SequenceReg0b173s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b174sx {
	struct {
		volatile uint16_t SequenceReg0b174s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b175sx {
	struct {
		volatile uint16_t SequenceReg0b175s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b176sx {
	struct {
		volatile uint16_t SequenceReg0b176s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b177sx {
	struct {
		volatile uint16_t SequenceReg0b177s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b178sx {
	struct {
		volatile uint16_t SequenceReg0b178s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b179sx {
	struct {
		volatile uint16_t SequenceReg0b179s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b180sx {
	struct {
		volatile uint16_t SequenceReg0b180s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b181sx {
	struct {
		volatile uint16_t SequenceReg0b181s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b182sx {
	struct {
		volatile uint16_t SequenceReg0b182s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b183sx {
	struct {
		volatile uint16_t SequenceReg0b183s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b184sx {
	struct {
		volatile uint16_t SequenceReg0b184s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b185sx {
	struct {
		volatile uint16_t SequenceReg0b185s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b186sx {
	struct {
		volatile uint16_t SequenceReg0b186s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b187sx {
	struct {
		volatile uint16_t SequenceReg0b187s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b188sx {
	struct {
		volatile uint16_t SequenceReg0b188s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b189sx {
	struct {
		volatile uint16_t SequenceReg0b189s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b190sx {
	struct {
		volatile uint16_t SequenceReg0b190s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b191sx {
	struct {
		volatile uint16_t SequenceReg0b191s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b192sx {
	struct {
		volatile uint16_t SequenceReg0b192s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b193sx {
	struct {
		volatile uint16_t SequenceReg0b193s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b194sx {
	struct {
		volatile uint16_t SequenceReg0b194s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b195sx {
	struct {
		volatile uint16_t SequenceReg0b195s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b196sx {
	struct {
		volatile uint16_t SequenceReg0b196s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b197sx {
	struct {
		volatile uint16_t SequenceReg0b197s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b198sx {
	struct {
		volatile uint16_t SequenceReg0b198s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b199sx {
	struct {
		volatile uint16_t SequenceReg0b199s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b200sx {
	struct {
		volatile uint16_t SequenceReg0b200s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b201sx {
	struct {
		volatile uint16_t SequenceReg0b201s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b202sx {
	struct {
		volatile uint16_t SequenceReg0b202s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b203sx {
	struct {
		volatile uint16_t SequenceReg0b203s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b204sx {
	struct {
		volatile uint16_t SequenceReg0b204s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b205sx {
	struct {
		volatile uint16_t SequenceReg0b205s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b206sx {
	struct {
		volatile uint16_t SequenceReg0b206s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b207sx {
	struct {
		volatile uint16_t SequenceReg0b207s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b208sx {
	struct {
		volatile uint16_t SequenceReg0b208s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b209sx {
	struct {
		volatile uint16_t SequenceReg0b209s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b210sx {
	struct {
		volatile uint16_t SequenceReg0b210s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b211sx {
	struct {
		volatile uint16_t SequenceReg0b211s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b212sx {
	struct {
		volatile uint16_t SequenceReg0b212s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b213sx {
	struct {
		volatile uint16_t SequenceReg0b213s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b214sx {
	struct {
		volatile uint16_t SequenceReg0b214s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b215sx {
	struct {
		volatile uint16_t SequenceReg0b215s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b216sx {
	struct {
		volatile uint16_t SequenceReg0b216s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b217sx {
	struct {
		volatile uint16_t SequenceReg0b217s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b218sx {
	struct {
		volatile uint16_t SequenceReg0b218s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b219sx {
	struct {
		volatile uint16_t SequenceReg0b219s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b220sx {
	struct {
		volatile uint16_t SequenceReg0b220s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b221sx {
	struct {
		volatile uint16_t SequenceReg0b221s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b222sx {
	struct {
		volatile uint16_t SequenceReg0b222s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b223sx {
	struct {
		volatile uint16_t SequenceReg0b223s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b224sx {
	struct {
		volatile uint16_t SequenceReg0b224s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b225sx {
	struct {
		volatile uint16_t SequenceReg0b225s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b226sx {
	struct {
		volatile uint16_t SequenceReg0b226s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b227sx {
	struct {
		volatile uint16_t SequenceReg0b227s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b228sx {
	struct {
		volatile uint16_t SequenceReg0b228s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b229sx {
	struct {
		volatile uint16_t SequenceReg0b229s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b230sx {
	struct {
		volatile uint16_t SequenceReg0b230s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b231sx {
	struct {
		volatile uint16_t SequenceReg0b231s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b232sx {
	struct {
		volatile uint16_t SequenceReg0b232s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b233sx {
	struct {
		volatile uint16_t SequenceReg0b233s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b234sx {
	struct {
		volatile uint16_t SequenceReg0b234s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b235sx {
	struct {
		volatile uint16_t SequenceReg0b235s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b236sx {
	struct {
		volatile uint16_t SequenceReg0b236s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b237sx {
	struct {
		volatile uint16_t SequenceReg0b237s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b238sx {
	struct {
		volatile uint16_t SequenceReg0b238s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b239sx {
	struct {
		volatile uint16_t SequenceReg0b239s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b240sx {
	struct {
		volatile uint16_t SequenceReg0b240s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b241sx {
	struct {
		volatile uint16_t SequenceReg0b241s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b242sx {
	struct {
		volatile uint16_t SequenceReg0b242s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b243sx {
	struct {
		volatile uint16_t SequenceReg0b243s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b244sx {
	struct {
		volatile uint16_t SequenceReg0b244s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b245sx {
	struct {
		volatile uint16_t SequenceReg0b245s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b246sx {
	struct {
		volatile uint16_t SequenceReg0b246s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b247sx {
	struct {
		volatile uint16_t SequenceReg0b247s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b248sx {
	struct {
		volatile uint16_t SequenceReg0b248s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b249sx {
	struct {
		volatile uint16_t SequenceReg0b249s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b250sx {
	struct {
		volatile uint16_t SequenceReg0b250s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b251sx {
	struct {
		volatile uint16_t SequenceReg0b251s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b252sx {
	struct {
		volatile uint16_t SequenceReg0b252s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b253sx {
	struct {
		volatile uint16_t SequenceReg0b253s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b254sx {
	struct {
		volatile uint16_t SequenceReg0b254s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_sequencereg0b255sx {
	struct {
		volatile uint16_t SequenceReg0b255s0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr1 {
	struct {
		volatile uint16_t Seq0BGPR1_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr2 {
	struct {
		volatile uint16_t Seq0BGPR2_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr3 {
	struct {
		volatile uint16_t Seq0BGPR3_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr4 {
	struct {
		volatile uint16_t Seq0BGPR4_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr5 {
	struct {
		volatile uint16_t Seq0BGPR5_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr6 {
	struct {
		volatile uint16_t Seq0BGPR6_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr7 {
	struct {
		volatile uint16_t Seq0BGPR7_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr8 {
	struct {
		volatile uint16_t Seq0BGPR8_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr9 {
	struct {
		volatile uint16_t Seq0BGPR9_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr10 {
	struct {
		volatile uint16_t Seq0BGPR10_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr11 {
	struct {
		volatile uint16_t Seq0BGPR11_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr12 {
	struct {
		volatile uint16_t Seq0BGPR12_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr13 {
	struct {
		volatile uint16_t Seq0BGPR13_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr14 {
	struct {
		volatile uint16_t Seq0BGPR14_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bgpr15 {
	struct {
		volatile uint16_t Seq0BGPR15_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly0 {
	struct {
		volatile uint16_t Seq0BDLY0_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly1 {
	struct {
		volatile uint16_t Seq0BDLY1_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly2 {
	struct {
		volatile uint16_t Seq0BDLY2_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly3 {
	struct {
		volatile uint16_t Seq0BDLY3_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly4 {
	struct {
		volatile uint16_t Seq0BDLY4_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly5 {
	struct {
		volatile uint16_t Seq0BDLY5_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly6 {
	struct {
		volatile uint16_t Seq0BDLY6_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bdly7 {
	struct {
		volatile uint16_t Seq0BDLY7_p0 : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_seq0bfixedaddrbits {
	struct {
		volatile uint16_t RFU_Seq0BFixedAddrBits : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_pieveccfg {
	struct {
		volatile uint16_t PieInitStartVec0 : 4;
		volatile uint16_t PieInitStartVec1 : 4;
		volatile uint16_t PieInitStartVec2 : 4;
		volatile uint16_t PieInitStartVec3 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_pieinitvecsel {
	struct {
		volatile uint16_t PieInitVecSel0 : 4;
		volatile uint16_t PieInitVecSel1 : 4;
		volatile uint16_t PieInitVecSel2 : 4;
		volatile uint16_t PieInitVecSel3 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_dctshadowregs {
	struct {
		volatile uint16_t RFU_DctShadowRegs : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dctwriteonlyshadow {
	struct {
		volatile uint16_t DctWriteOnlyShadow : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_uctwriteonly {
	struct {
		volatile uint16_t UctWriteOnly : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_uctwriteprot {
	struct {
		volatile uint16_t UctWriteProt : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_uctdatwriteonly {
	struct {
		volatile uint16_t UctDatWriteOnly : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_uctdatwriteprot {
	struct {
		volatile uint16_t UctDatWriteProt : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_uctlerr {
	struct {
		volatile uint16_t UctlErr : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_ucclkhclkenables {
	struct {
		volatile uint16_t UcclkEn   : 1;
		volatile uint16_t HclkEn    : 1;
		volatile uint16_t UcclkFull : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_arceccindications {
	struct {
		volatile uint16_t ArcIccmDbError    : 1;
		volatile uint16_t ArcIccmAdrError   : 1;
		volatile uint16_t ArcDccmDbError    : 1;
		volatile uint16_t ArcDccmAdrError   : 1;
		volatile uint16_t ArcExceptionError : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_arciccmsberrctr {
	struct {
		volatile uint16_t ArcIccmSbErrCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_arcdccmsberrctr {
	struct {
		volatile uint16_t ArcDccmSbErrCtr : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_arcsbctrenables {
	struct {
		volatile uint16_t ArcIccmSbCtrEn : 1;
		volatile uint16_t ArcDccmSbCtrEn : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_arcpmueccctl {
	struct {
		volatile uint16_t ArcPmuEccCtl : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_startdccmclear {
	struct {
		volatile uint16_t StartDCCMClear : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dccmclearrunning {
	struct {
		volatile uint16_t DCCMClearRunning : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_custpubrev {
	struct {
		volatile uint16_t CUSTPUBREV : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_pubrev {
	struct {
		volatile uint16_t PUBMNR : 4;
		volatile uint16_t PUBMDR : 4;
		volatile uint16_t PUBMJR : 8;
	} bits;
	volatile uint16_t configs;
};

union reg_dfifreqxlatx {
	struct {
		volatile uint16_t DfiFreqXlatVal0 : 4;
		volatile uint16_t DfiFreqXlatVal1 : 4;
		volatile uint16_t DfiFreqXlatVal2 : 4;
		volatile uint16_t DfiFreqXlatVal3 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmabase {
	struct {
		volatile uint16_t PsDmaBase : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmaoffset {
	struct {
		volatile uint16_t PsDmaOffset : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmalen {
	struct {
		volatile uint16_t PsDmaLen : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmastatus {
	struct {
		volatile uint16_t PsDmaParityErr      : 7;
		volatile uint16_t PsDmaXferInProgress : 1;
		volatile uint16_t PsDmaXferDone       : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmactrl {
	struct {
		volatile uint16_t PsDmaStart        : 1;
		volatile uint16_t PsDmaXlatEn       : 1;
		volatile uint16_t PsDmaProgPtr      : 2;
		volatile uint16_t PsDmaForceDestPs0 : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmaparityinvert {
	struct {
		volatile uint16_t PsDmaParityInvert : 7;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmaxlatoffsetx {
	struct {
		volatile uint16_t PsDmaXlatOffset0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmaxlatlenx {
	struct {
		volatile uint16_t PsDmaXlatLen0 : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmaxlatbasex {
	struct {
		volatile uint16_t PsDmaXlatBase0 : 4;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmahalfspeed {
	struct {
		volatile uint16_t PsDmaHalfSpeed : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_psdmaramsize {
	struct {
		volatile uint16_t PsDmaRamSize : 2;
	} bits;
	volatile uint16_t configs;
};

union reg_microcontmuxsel {
	struct {
		volatile uint16_t MicroContMuxSel : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_contexttomicro {
	struct {
		volatile uint16_t ContextToMicro : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_externalahbreset {
	struct {
		volatile uint16_t ExternalAHBReset : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_uctshadowregs {
	struct {
		volatile uint16_t UctWriteProtShadow    : 1;
		volatile uint16_t UctDatWriteProtShadow : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dctwriteonly {
	struct {
		volatile uint16_t DctWriteOnly : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_dctwriteprot {
	struct {
		volatile uint16_t DctWriteProt : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_uctwriteonlyshadow {
	struct {
		volatile uint16_t UctWriteOnlyShadow : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_uctdatwriteonlyshadow {
	struct {
		volatile uint16_t UctDatWriteOnlyShadow : 16;
	} bits;
	volatile uint16_t configs;
};

union reg_nevergatecsrclock {
	struct {
		volatile uint16_t NeverGateCsrClock : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_nevergateaccsrclock {
	struct {
		volatile uint16_t NeverGateAcCsrClock : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_dficfgrddatavalidticks {
	struct {
		volatile uint16_t DfiCfgRdDataValidTicks : 6;
	} bits;
	volatile uint16_t configs;
};

union reg_microreset {
	struct {
		volatile uint16_t StallToMicro : 1;
		volatile uint16_t TestWakeup   : 1;
		volatile uint16_t RSVDMicro    : 1;
		volatile uint16_t ResetToMicro : 1;
	} bits;
	volatile uint16_t configs;
};

union reg_sequenceroverride {
	struct {
		volatile uint16_t RFU_SequencerOverride : 11;
	} bits;
	volatile uint16_t configs;
};

union reg_dfiinitcompleteshadow {
	struct {
		volatile uint16_t DfiInitCompleteShadow : 1;
	} bits;
	volatile uint16_t configs;
};

/**
 * DWC_DDRPHYA_DBYTEj_Pk Registers struct, direct mapping to hardware address.
 * so can operate DBYTE register by struct pointer
 */
struct reg_dbyte_top {
	union reg_dfimrl dbyte0_dfimrl_p0;
	union reg_enablewritelinkecc dbyte0_enablewritelinkecc_p0;
	union reg_dbytemiscmode dbyte0_dbytemiscmode;
	union reg_dxdficlkdis dbyte0_dxdficlkdis_p0;
	union reg_dxpclkdis dbyte0_dxpclkdis_p0;
	union reg_rxdigstrben dbyte0_rxdigstrben_p0;
	union reg_dxpipeen dbyte0_dxpipeen_p0;
	union reg_txdcamode dbyte0_txdcamode_p0;
	volatile uint16_t reservred0;
	union reg_rxdfemodecfg dbyte0_rxdfemodecfg_p0;
	union reg_dxrxstandbyen dbyte0_dxrxstandbyen;
	union reg_dxdigstrobemode dbyte0_dxdigstrobemode_p0;
	union reg_pptdqscntinvtrntg0 dbyte0_pptdqscntinvtrntg0_p0;
	union reg_pptdqscntinvtrntg1 dbyte0_pptdqscntinvtrntg1_p0;
	volatile uint16_t reservred1;
	union reg_rxreplicactl04 dbyte0_rxreplicactl04_p0;
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r0_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r0_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r0_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r0_p0;
	union reg_rxreplicarangeval dbyte0_rxreplicarangeval_p0;
	union reg_pptwck2dqocntinvtrntg0 dbyte0_pptwck2dqocntinvtrntg0_p0;
	union reg_pptwck2dqocntinvtrntg1 dbyte0_pptwck2dqocntinvtrntg1_p0;
	union reg_dbytereserved0 dbyte0_dbytereserved0_p0;
	union reg_dbytereserved1 dbyte0_dbytereserved1_p0;
	volatile uint16_t reservred2;
	union reg_mtestmuxsel dbyte0_mtestmuxsel;
	volatile uint16_t reservred3[5];
	union reg_rxendlytg0 dbyte0_rxendlytg0_p0;
	union reg_rxendlytg1 dbyte0_rxendlytg1_p0;
	volatile uint16_t reservred4[2];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r0_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r0_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r0_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r0_p0;
	union reg_txdqsdlytg0 dbyte0_txdqsdlytg0_p0;
	union reg_txdqsdlytg1 dbyte0_txdqsdlytg1_p0;
	union reg_txwckdlytg0 dbyte0_txwckdlytg0_p0;
	union reg_txwckdlytg1 dbyte0_txwckdlytg1_p0;
	volatile uint16_t reservred5[2];
	union reg_txslewdiff0 dbyte0_txslewdiff0_p0;
	union reg_txslewdiff1 dbyte0_txslewdiff1_p0;
	union reg_txmodectlse0 dbyte0_txmodectlse0_p0;
	volatile uint16_t reservred6[2];
	union reg_txslewse0 dbyte0_txslewse0_p0;
	volatile uint16_t reservred7;
	union reg_txmodectldiff0 dbyte0_txmodectldiff0_p0;
	union reg_txmodectldiff1 dbyte0_txmodectldiff1_p0;
	union reg_rxvrefctl dbyte0_rxvrefctl_p0;
	union reg_rxmodectlse0 dbyte0_rxmodectlse0_p0;
	union reg_rxmodectlrxreplica dbyte0_rxmodectlrxreplica_p0;
	union reg_rxmodectldiff0 dbyte0_rxmodectldiff0_p0;
	union reg_rxmodectldiff1 dbyte0_rxmodectldiff1_p0;
	union reg_rxgaincurradjdiff0 dbyte0_rxgaincurradjdiff0_p0;
	union reg_rxgaincurradjdiff1 dbyte0_rxgaincurradjdiff1_p0;
	union reg_rxgaincurradjrxreplica dbyte0_rxgaincurradjrxreplica_p0;
	volatile uint16_t reservred8;
	union reg_tximpedancese0 dbyte0_tximpedancese0_p0;
	volatile uint16_t reservred9;
	union reg_tximpedancediff0t dbyte0_tximpedancediff0t_p0;
	union reg_tximpedancediff0c dbyte0_tximpedancediff0c_p0;
	union reg_tximpedancediff1t dbyte0_tximpedancediff1t_p0;
	union reg_tximpedancediff1c dbyte0_tximpedancediff1c_p0;
	volatile uint16_t reservred10[2];
	union reg_odtimpedancese0 dbyte0_odtimpedancese0_p0;
	volatile uint16_t reservred11;
	union reg_odtimpedancediff0t dbyte0_odtimpedancediff0t_p0;
	union reg_odtimpedancediff0c dbyte0_odtimpedancediff0c_p0;
	union reg_odtimpedancediff1t dbyte0_odtimpedancediff1t_p0;
	union reg_odtimpedancediff1c dbyte0_odtimpedancediff1c_p0;
	union reg_vrefdac0 dbyte0_vrefdac0_r0_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r0_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r0_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r0_p0;
	union reg_rxdfe0fifocheckstatus dbyte0_rxdfe0fifocheckstatus;
	union reg_rxdfe1fifocheckstatus dbyte0_rxdfe1fifocheckstatus;
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r0;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r0;
	union reg_rxclkcntl dbyte0_rxclkcntl;
	union reg_rxclkcntl dbyte0_rxclkcntl1_p0;
	volatile uint16_t reservred12[2];
	union reg_txdqsdcactrlttg0 dbyte0_txdqsdcactrlttg0_p0;
	union reg_txdqsdcactrlttg1 dbyte0_txdqsdcactrlttg1_p0;
	union reg_txdqsdcactrlctg0 dbyte0_txdqsdcactrlctg0_p0;
	union reg_txdqsdcactrlctg1 dbyte0_txdqsdcactrlctg1_p0;
	union reg_txwckdcactrlttg0 dbyte0_txwckdcactrlttg0_p0;
	union reg_txwckdcactrlttg1 dbyte0_txwckdcactrlttg1_p0;
	union reg_txwckdcactrlctg0 dbyte0_txwckdcactrlctg0_p0;
	union reg_txwckdcactrlctg1 dbyte0_txwckdcactrlctg1_p0;
	union reg_rxwckdcactrlttg0 dbyte0_rxwckdcactrlttg0_p0;
	union reg_rxwckdcactrlttg1 dbyte0_rxwckdcactrlttg1_p0;
	union reg_rxwckdcactrlctg0 dbyte0_rxwckdcactrlctg0_p0;
	union reg_rxwckdcactrlctg1 dbyte0_rxwckdcactrlctg1_p0;
	union reg_txdqdcactrltg0 dbyte0_txdqdcactrltg0_p0;
	union reg_txdqdcactrltg1 dbyte0_txdqdcactrltg1_p0;
	volatile uint16_t reservred13[8];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r0;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r0;
	union reg_rxfifovisibility dbyte0_rxfifovisibility;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r0;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r0;
	union reg_wckdiffctl dbyte0_wckdiffctl;
	volatile uint16_t reservred14[10];
	union reg_dq0lnsel dbyte0_dq0lnsel;
	union reg_dq1lnsel dbyte0_dq1lnsel;
	union reg_dq2lnsel dbyte0_dq2lnsel;
	union reg_dq3lnsel dbyte0_dq3lnsel;
	union reg_dq4lnsel dbyte0_dq4lnsel;
	union reg_dq5lnsel dbyte0_dq5lnsel;
	union reg_dq6lnsel dbyte0_dq6lnsel;
	union reg_dq7lnsel dbyte0_dq7lnsel;
	volatile uint16_t reservred15;
	union reg_asyncdbytetxmode dbyte0_asyncdbytetxmode;
	union reg_asyncdbyterxmode dbyte0_asyncdbyterxmode;
	union reg_asyncdbytetxen dbyte0_asyncdbytetxen;
	union reg_asyncdbytetxdata dbyte0_asyncdbytetxdata;
	union reg_asyncdbyterxdata dbyte0_asyncdbyterxdata;
	union reg_seldbcurdlytmnginfo dbyte0_seldbcurdlytmnginfo;
	union reg_dbcurrentdlytiminginfotgx dbyte0_dbcurrentdlytiminginfotg0;
	volatile uint16_t reservred16;
	union reg_dxcoreloopbackmode dbyte0_dxcoreloopbackmode;
	union reg_dxloopbacken dbyte0_dxloopbacken;
	union reg_dxrxpowerdown dbyte0_dxrxpowerdown;
	union reg_dxdigstrobegensel dbyte0_dxdigstrobegensel;
	union reg_dxdigstrobepat dbyte0_dxdigstrobepat;
	union reg_dxrxstrobeenpatwck dbyte0_dxrxstrobeenpatwck;
	union reg_dxodten dbyte0_dxodten;
	union reg_dxpdsamplediff dbyte0_dxpdsamplediff;
	union reg_rxclktrkerrx dbyte0_rxclktrkerr00;
	volatile uint16_t reservred17[4];
	union reg_pptinfosel dbyte0_pptinfosel;
	union reg_wck2dqopptinfo dbyte0_wck2dqopptinfo;
	union reg_dqs2dqpptinfo dbyte0_dqs2dqpptinfo;
	union reg_pptrxdqstrackinfo dbyte0_pptrxdqstrackinfo;
	union reg_pptrxenevnt dbyte0_pptrxenevnt;
	union reg_pptctlstatic dbyte0_pptctlstatic;
	union reg_pptctldyn dbyte0_pptctldyn;
	union reg_rxtrainpattern8bitmode dbyte0_rxtrainpattern8bitmode_p0;
	union reg_rxtrainpatternenable dbyte0_rxtrainpatternenable;
	union reg_trainingparam dbyte0_trainingparam;
	union reg_trainingparam1 dbyte0_trainingparam1;
	volatile uint16_t reservred18;
	union reg_trainingcntr dbyte0_trainingcntr_r0;
	volatile uint16_t reservred19;
	union reg_rxreplicactlx dbyte0_rxreplicactl00;
	union reg_rxreplicactl01 dbyte0_rxreplicactl01_p0;
	union reg_rxreplicactl02 dbyte0_rxreplicactl02_p0;
	union reg_rxreplicactl03 dbyte0_rxreplicactl03_p0;
	union reg_dtsmbytectrlx dbyte0_dtsmbytectrl0;
	union reg_dtsmbytectrlx dbyte0_dtsmbytectrl1;
	union reg_txchkdataselects dbyte0_txchkdataselects;
	union reg_dtsmgateinc dbyte0_dtsmgateinc;
	union reg_dtsmgatedec dbyte0_dtsmgatedec;
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i0;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i0;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i0;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i0;
	union reg_dtsmgoodbar dbyte0_dtsmgoodbar;
	union reg_dtsmerrbar dbyte0_dtsmerrbar;
	union reg_dtsmcountclears dbyte0_dtsmcountclears;
	union reg_dtsmgoodthldxingind dbyte0_dtsmgoodthldxingind;
	union reg_dtsmerrthldxingind dbyte0_dtsmerrthldxingind;
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r0;
	volatile uint16_t reservred20[17];
	union reg_rxreplicapathphase0 dbyte0_rxreplicapathphase0_p0;
	union reg_rxreplicapathphase1 dbyte0_rxreplicapathphase1_p0;
	union reg_rxreplicapathphase2 dbyte0_rxreplicapathphase2_p0;
	union reg_rxreplicapathphase3 dbyte0_rxreplicapathphase3_p0;
	union reg_rxreplicapathphase4 dbyte0_rxreplicapathphase4_p0;
	union reg_rxreplicalcdlph1ui dbyte0_rxreplicalcdlph1ui;
	union reg_rxreplicarationow dbyte0_rxreplicarationow;
	union reg_rxreplicarxclkdlycorrection dbyte0_rxreplicarxclkdlycorrection;
	union reg_rxreplicastatusx dbyte0_rxreplicastatus00;
	union reg_rxreplicauicalwait dbyte0_rxreplicauicalwait;
	union reg_rxreplicainterval dbyte0_rxreplicainterval;
	union reg_dxlcdlcalphdetoutx dbyte0_dxlcdlcalphdetout0;
	union reg_dxlcdlcalphdetoutx dbyte0_dxlcdlcalphdetout1;
	union reg_dxlcdlcalphdetoutx dbyte0_dxlcdlcalphdetout2;
	union reg_dbytecntrl dbyte0_dbytecntrl;
	union reg_dxphase1ui dbyte0_dxphase1ui;
	union reg_dxlcdlstatus dbyte0_dxlcdlstatus;
	union reg_dxlcdlstatusx dbyte0_dxlcdlstatus2;
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r0;
	union reg_dlytestcntringoscdblcdldqs dbyte0_dlytestcntringoscdblcdldqs;
	union reg_dlytestcntringoscdblcdlwck dbyte0_dlytestcntringoscdblcdlwck;
	volatile uint16_t reservred21[3];
	union reg_rxdiffsediff0 dbyte0_rxdiffsediff0_p0;
	union reg_rxdiffsevrefdacdiff0 dbyte0_rxdiffsevrefdacdiff0_p0;
	union reg_rxdiffsediff1 dbyte0_rxdiffsediff1_p0;
	union reg_rxdiffsevrefdacdiff1 dbyte0_rxdiffsevrefdacdiff1_p0;
	volatile uint16_t reservred22[36];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r1_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r1_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r1_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r1_p0;
	volatile uint16_t reservred23[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r1_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r1_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r1_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r1_p0;
	volatile uint16_t reservred24[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r1_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r1_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r1_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r1_p0;
	volatile uint16_t reservred25[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r1;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r1;
	volatile uint16_t reservred26[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r1;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r1;
	volatile uint16_t reservred27;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r1;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r1;
	volatile uint16_t reservred28[26];
	union reg_dbcurrentdlytiminginfotgx dbyte0_dbcurrentdlytiminginfotg1;
	volatile uint16_t reservred29[26];
	union reg_trainingcntr dbyte0_trainingcntr_r1;
	volatile uint16_t reservred30[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i1;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i1;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i1;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i1;
	volatile uint16_t reservred31[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r1;
	volatile uint16_t reservred32[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r1;
	volatile uint16_t reservred33[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r2_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r2_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r2_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r2_p0;
	volatile uint16_t reservred34[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r2_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r2_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r2_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r2_p0;
	volatile uint16_t reservred35[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r2_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r2_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r2_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r2_p0;
	volatile uint16_t reservred36[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r2;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r2;
	volatile uint16_t reservred37[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r2;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r2;
	volatile uint16_t reservred38;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r2;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r2;
	volatile uint16_t reservred39[53];
	union reg_trainingcntr dbyte0_trainingcntr_r2;
	volatile uint16_t reservred40[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i2;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i2;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i2;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i2;
	volatile uint16_t reservred41[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r2;
	volatile uint16_t reservred42[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r2;
	volatile uint16_t reservred43[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r3_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r3_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r3_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r3_p0;
	volatile uint16_t reservred44[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r3_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r3_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r3_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r3_p0;
	volatile uint16_t reservred45[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r3_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r3_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r3_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r3_p0;
	volatile uint16_t reservred46[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r3;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r3;
	volatile uint16_t reservred47[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r3;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r3;
	volatile uint16_t reservred48;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r3;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r3;
	volatile uint16_t reservred49[53];
	union reg_trainingcntr dbyte0_trainingcntr_r3;
	volatile uint16_t reservred50[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i3;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i3;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i3;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i3;
	volatile uint16_t reservred51[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r3;
	volatile uint16_t reservred52[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r3;
	volatile uint16_t reservred53[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r4_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r4_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r4_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r4_p0;
	volatile uint16_t reservred54[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r4_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r4_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r4_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r4_p0;
	volatile uint16_t reservred55[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r4_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r4_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r4_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r4_p0;
	volatile uint16_t reservred56[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r4;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r4;
	volatile uint16_t reservred57[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r4;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r4;
	volatile uint16_t reservred58;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r4;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r4;
	volatile uint16_t reservred59[53];
	union reg_trainingcntr dbyte0_trainingcntr_r4;
	volatile uint16_t reservred60[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i4;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i4;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i4;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i4;
	volatile uint16_t reservred61[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r4;
	volatile uint16_t reservred62[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r4;
	volatile uint16_t reservred63[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r5_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r5_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r5_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r5_p0;
	volatile uint16_t reservred64[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r5_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r5_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r5_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r5_p0;
	volatile uint16_t reservred65[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r5_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r5_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r5_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r5_p0;
	volatile uint16_t reservred66[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r5;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r5;
	volatile uint16_t reservred67[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r5;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r5;
	volatile uint16_t reservred68;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r5;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r5;
	volatile uint16_t reservred69[53];
	union reg_trainingcntr dbyte0_trainingcntr_r5;
	volatile uint16_t reservred70[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i5;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i5;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i5;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i5;
	volatile uint16_t reservred71[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r5;
	volatile uint16_t reservred72[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r5;
	volatile uint16_t reservred73[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r6_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r6_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r6_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r6_p0;
	volatile uint16_t reservred74[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r6_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r6_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r6_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r6_p0;
	volatile uint16_t reservred75[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r6_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r6_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r6_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r6_p0;
	volatile uint16_t reservred76[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r6;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r6;
	volatile uint16_t reservred77[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r6;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r6;
	volatile uint16_t reservred78;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r6;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r6;
	volatile uint16_t reservred79[53];
	union reg_trainingcntr dbyte0_trainingcntr_r6;
	volatile uint16_t reservred80[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i6;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i6;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i6;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i6;
	volatile uint16_t reservred81[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r6;
	volatile uint16_t reservred82[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r6;
	volatile uint16_t reservred83[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r7_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r7_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r7_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r7_p0;
	volatile uint16_t reservred84[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r7_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r7_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r7_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r7_p0;
	volatile uint16_t reservred85[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r7_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r7_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r7_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r7_p0;
	volatile uint16_t reservred86[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r7;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r7;
	volatile uint16_t reservred87[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r7;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r7;
	volatile uint16_t reservred88;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r7;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r7;
	volatile uint16_t reservred89[53];
	union reg_trainingcntr dbyte0_trainingcntr_r7;
	volatile uint16_t reservred90[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i7;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i7;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i7;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i7;
	volatile uint16_t reservred91[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r7;
	volatile uint16_t reservred92[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r7;
	volatile uint16_t reservred93[45];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r8_p0;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r8_p0;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r8_p0;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r8_p0;
	volatile uint16_t reservred94[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r8_p0;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r8_p0;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r8_p0;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r8_p0;
	volatile uint16_t reservred95[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r8_p0;
	union reg_vrefdac1 dbyte0_vrefdac1_r8_p0;
	union reg_vrefdac2 dbyte0_vrefdac2_r8_p0;
	union reg_vrefdac3 dbyte0_vrefdac3_r8_p0;
	volatile uint16_t reservred96[2];
	union reg_rxdfe0fifochkerrval dbyte0_rxdfe0fifochkerrval_r8;
	union reg_rxdfe1fifochkerrval dbyte0_rxdfe1fifochkerrval_r8;
	volatile uint16_t reservred97[26];
	union reg_rxdfe0fifoinfo dbyte0_rxdfe0fifoinfo_r8;
	union reg_rxdfe1fifoinfo dbyte0_rxdfe1fifoinfo_r8;
	volatile uint16_t reservred98;
	union reg_rxdfe0fifocontents dbyte0_rxdfe0fifocontents_r8;
	union reg_rxdfe1fifocontents dbyte0_rxdfe1fifocontents_r8;
	volatile uint16_t reservred99[53];
	union reg_trainingcntr dbyte0_trainingcntr_r8;
	volatile uint16_t reservred100[10];
	union reg_dtsmlanectrl0 dbyte0_dtsmlanectrl0_i8;
	union reg_dtsmcmpcount dbyte0_dtsmcmpcount_i8;
	union reg_dtsmerrcount dbyte0_dtsmerrcount_i8;
	union reg_dtsmgoodcount dbyte0_dtsmgoodcount_i8;
	volatile uint16_t reservred101[5];
	union reg_trainingincdecdtsmen dbyte0_trainingincdecdtsmen_r8;
	volatile uint16_t reservred102[35];
	union reg_dlytestcntringoscdblcdldq dbyte0_dlytestcntringoscdblcdldq_r8;
	volatile uint16_t reservred103[1168];
	union reg_rxreplicalcdlstatus dbyte0_rxreplicalcdlstatus;
	union reg_rxreplicalcdlstatusx dbyte0_rxreplicalcdlstatus2;
	volatile uint16_t reservred104[651];
	union reg_dfimrl dbyte1_dfimrl_p0;
	union reg_enablewritelinkecc dbyte1_enablewritelinkecc_p0;
	union reg_dbytemiscmode dbyte1_dbytemiscmode;
	union reg_dxdficlkdis dbyte1_dxdficlkdis_p0;
	union reg_dxpclkdis dbyte1_dxpclkdis_p0;
	union reg_rxdigstrben dbyte1_rxdigstrben_p0;
	union reg_dxpipeen dbyte1_dxpipeen_p0;
	union reg_txdcamode dbyte1_txdcamode_p0;
	volatile uint16_t reservred105;
	union reg_rxdfemodecfg dbyte1_rxdfemodecfg_p0;
	union reg_dxrxstandbyen dbyte1_dxrxstandbyen;
	union reg_dxdigstrobemode dbyte1_dxdigstrobemode_p0;
	union reg_pptdqscntinvtrntg0 dbyte1_pptdqscntinvtrntg0_p0;
	union reg_pptdqscntinvtrntg1 dbyte1_pptdqscntinvtrntg1_p0;
	volatile uint16_t reservred106;
	union reg_rxreplicactl04 dbyte1_rxreplicactl04_p0;
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r0_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r0_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r0_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r0_p0;
	union reg_rxreplicarangeval dbyte1_rxreplicarangeval_p0;
	union reg_pptwck2dqocntinvtrntg0 dbyte1_pptwck2dqocntinvtrntg0_p0;
	union reg_pptwck2dqocntinvtrntg1 dbyte1_pptwck2dqocntinvtrntg1_p0;
	union reg_dbytereserved0 dbyte1_dbytereserved0_p0;
	union reg_dbytereserved1 dbyte1_dbytereserved1_p0;
	volatile uint16_t reservred107;
	union reg_mtestmuxsel dbyte1_mtestmuxsel;
	volatile uint16_t reservred108[5];
	union reg_rxendlytg0 dbyte1_rxendlytg0_p0;
	union reg_rxendlytg1 dbyte1_rxendlytg1_p0;
	volatile uint16_t reservred109[2];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r0_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r0_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r0_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r0_p0;
	union reg_txdqsdlytg0 dbyte1_txdqsdlytg0_p0;
	union reg_txdqsdlytg1 dbyte1_txdqsdlytg1_p0;
	union reg_txwckdlytg0 dbyte1_txwckdlytg0_p0;
	union reg_txwckdlytg1 dbyte1_txwckdlytg1_p0;
	volatile uint16_t reservred110[2];
	union reg_txslewdiff0 dbyte1_txslewdiff0_p0;
	union reg_txslewdiff1 dbyte1_txslewdiff1_p0;
	union reg_txmodectlse0 dbyte1_txmodectlse0_p0;
	volatile uint16_t reservred111[2];
	union reg_txslewse0 dbyte1_txslewse0_p0;
	volatile uint16_t reservred112;
	union reg_txmodectldiff0 dbyte1_txmodectldiff0_p0;
	union reg_txmodectldiff1 dbyte1_txmodectldiff1_p0;
	union reg_rxvrefctl dbyte1_rxvrefctl_p0;
	union reg_rxmodectlse0 dbyte1_rxmodectlse0_p0;
	union reg_rxmodectlrxreplica dbyte1_rxmodectlrxreplica_p0;
	union reg_rxmodectldiff0 dbyte1_rxmodectldiff0_p0;
	union reg_rxmodectldiff1 dbyte1_rxmodectldiff1_p0;
	union reg_rxgaincurradjdiff0 dbyte1_rxgaincurradjdiff0_p0;
	union reg_rxgaincurradjdiff1 dbyte1_rxgaincurradjdiff1_p0;
	union reg_rxgaincurradjrxreplica dbyte1_rxgaincurradjrxreplica_p0;
	volatile uint16_t reservred113;
	union reg_tximpedancese0 dbyte1_tximpedancese0_p0;
	volatile uint16_t reservred114;
	union reg_tximpedancediff0t dbyte1_tximpedancediff0t_p0;
	union reg_tximpedancediff0c dbyte1_tximpedancediff0c_p0;
	union reg_tximpedancediff1t dbyte1_tximpedancediff1t_p0;
	union reg_tximpedancediff1c dbyte1_tximpedancediff1c_p0;
	volatile uint16_t reservred115[2];
	union reg_odtimpedancese0 dbyte1_odtimpedancese0_p0;
	volatile uint16_t reservred116;
	union reg_odtimpedancediff0t dbyte1_odtimpedancediff0t_p0;
	union reg_odtimpedancediff0c dbyte1_odtimpedancediff0c_p0;
	union reg_odtimpedancediff1t dbyte1_odtimpedancediff1t_p0;
	union reg_odtimpedancediff1c dbyte1_odtimpedancediff1c_p0;
	union reg_vrefdac0 dbyte1_vrefdac0_r0_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r0_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r0_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r0_p0;
	union reg_rxdfe0fifocheckstatus dbyte1_rxdfe0fifocheckstatus;
	union reg_rxdfe1fifocheckstatus dbyte1_rxdfe1fifocheckstatus;
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r0;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r0;
	union reg_rxclkcntl dbyte1_rxclkcntl;
	union reg_rxclkcntl dbyte1_rxclkcntl1_p0;
	volatile uint16_t reservred117[2];
	union reg_txdqsdcactrlttg0 dbyte1_txdqsdcactrlttg0_p0;
	union reg_txdqsdcactrlttg1 dbyte1_txdqsdcactrlttg1_p0;
	union reg_txdqsdcactrlctg0 dbyte1_txdqsdcactrlctg0_p0;
	union reg_txdqsdcactrlctg1 dbyte1_txdqsdcactrlctg1_p0;
	union reg_txwckdcactrlttg0 dbyte1_txwckdcactrlttg0_p0;
	union reg_txwckdcactrlttg1 dbyte1_txwckdcactrlttg1_p0;
	union reg_txwckdcactrlctg0 dbyte1_txwckdcactrlctg0_p0;
	union reg_txwckdcactrlctg1 dbyte1_txwckdcactrlctg1_p0;
	union reg_rxwckdcactrlttg0 dbyte1_rxwckdcactrlttg0_p0;
	union reg_rxwckdcactrlttg1 dbyte1_rxwckdcactrlttg1_p0;
	union reg_rxwckdcactrlctg0 dbyte1_rxwckdcactrlctg0_p0;
	union reg_rxwckdcactrlctg1 dbyte1_rxwckdcactrlctg1_p0;
	union reg_txdqdcactrltg0 dbyte1_txdqdcactrltg0_p0;
	union reg_txdqdcactrltg1 dbyte1_txdqdcactrltg1_p0;
	volatile uint16_t reservred118[8];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r0;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r0;
	union reg_rxfifovisibility dbyte1_rxfifovisibility;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r0;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r0;
	union reg_wckdiffctl dbyte1_wckdiffctl;
	volatile uint16_t reservred119[10];
	union reg_dq0lnsel dbyte1_dq0lnsel;
	union reg_dq1lnsel dbyte1_dq1lnsel;
	union reg_dq2lnsel dbyte1_dq2lnsel;
	union reg_dq3lnsel dbyte1_dq3lnsel;
	union reg_dq4lnsel dbyte1_dq4lnsel;
	union reg_dq5lnsel dbyte1_dq5lnsel;
	union reg_dq6lnsel dbyte1_dq6lnsel;
	union reg_dq7lnsel dbyte1_dq7lnsel;
	volatile uint16_t reservred120;
	union reg_asyncdbytetxmode dbyte1_asyncdbytetxmode;
	union reg_asyncdbyterxmode dbyte1_asyncdbyterxmode;
	union reg_asyncdbytetxen dbyte1_asyncdbytetxen;
	union reg_asyncdbytetxdata dbyte1_asyncdbytetxdata;
	union reg_asyncdbyterxdata dbyte1_asyncdbyterxdata;
	union reg_seldbcurdlytmnginfo dbyte1_seldbcurdlytmnginfo;
	union reg_dbcurrentdlytiminginfotgx dbyte1_dbcurrentdlytiminginfotg0;
	volatile uint16_t reservred121;
	union reg_dxcoreloopbackmode dbyte1_dxcoreloopbackmode;
	union reg_dxloopbacken dbyte1_dxloopbacken;
	union reg_dxrxpowerdown dbyte1_dxrxpowerdown;
	union reg_dxdigstrobegensel dbyte1_dxdigstrobegensel;
	union reg_dxdigstrobepat dbyte1_dxdigstrobepat;
	union reg_dxrxstrobeenpatwck dbyte1_dxrxstrobeenpatwck;
	union reg_dxodten dbyte1_dxodten;
	union reg_dxpdsamplediff dbyte1_dxpdsamplediff;
	union reg_rxclktrkerrx dbyte1_rxclktrkerr00;
	volatile uint16_t reservred122[4];
	union reg_pptinfosel dbyte1_pptinfosel;
	union reg_wck2dqopptinfo dbyte1_wck2dqopptinfo;
	union reg_dqs2dqpptinfo dbyte1_dqs2dqpptinfo;
	union reg_pptrxdqstrackinfo dbyte1_pptrxdqstrackinfo;
	union reg_pptrxenevnt dbyte1_pptrxenevnt;
	union reg_pptctlstatic dbyte1_pptctlstatic;
	union reg_pptctldyn dbyte1_pptctldyn;
	union reg_rxtrainpattern8bitmode dbyte1_rxtrainpattern8bitmode_p0;
	union reg_rxtrainpatternenable dbyte1_rxtrainpatternenable;
	union reg_trainingparam dbyte1_trainingparam;
	union reg_trainingparam1 dbyte1_trainingparam1;
	volatile uint16_t reservred123;
	union reg_trainingcntr dbyte1_trainingcntr_r0;
	volatile uint16_t reservred124;
	union reg_rxreplicactlx dbyte1_rxreplicactl00;
	union reg_rxreplicactl01 dbyte1_rxreplicactl01_p0;
	union reg_rxreplicactl02 dbyte1_rxreplicactl02_p0;
	union reg_rxreplicactl03 dbyte1_rxreplicactl03_p0;
	union reg_dtsmbytectrlx dbyte1_dtsmbytectrl0;
	union reg_dtsmbytectrlx dbyte1_dtsmbytectrl1;
	union reg_txchkdataselects dbyte1_txchkdataselects;
	union reg_dtsmgateinc dbyte1_dtsmgateinc;
	union reg_dtsmgatedec dbyte1_dtsmgatedec;
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i0;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i0;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i0;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i0;
	union reg_dtsmgoodbar dbyte1_dtsmgoodbar;
	union reg_dtsmerrbar dbyte1_dtsmerrbar;
	union reg_dtsmcountclears dbyte1_dtsmcountclears;
	union reg_dtsmgoodthldxingind dbyte1_dtsmgoodthldxingind;
	union reg_dtsmerrthldxingind dbyte1_dtsmerrthldxingind;
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r0;
	volatile uint16_t reservred125[17];
	union reg_rxreplicapathphase0 dbyte1_rxreplicapathphase0_p0;
	union reg_rxreplicapathphase1 dbyte1_rxreplicapathphase1_p0;
	union reg_rxreplicapathphase2 dbyte1_rxreplicapathphase2_p0;
	union reg_rxreplicapathphase3 dbyte1_rxreplicapathphase3_p0;
	union reg_rxreplicapathphase4 dbyte1_rxreplicapathphase4_p0;
	union reg_rxreplicalcdlph1ui dbyte1_rxreplicalcdlph1ui;
	union reg_rxreplicarationow dbyte1_rxreplicarationow;
	union reg_rxreplicarxclkdlycorrection dbyte1_rxreplicarxclkdlycorrection;
	union reg_rxreplicastatusx dbyte1_rxreplicastatus00;
	union reg_rxreplicauicalwait dbyte1_rxreplicauicalwait;
	union reg_rxreplicainterval dbyte1_rxreplicainterval;
	union reg_dxlcdlcalphdetoutx dbyte1_dxlcdlcalphdetout0;
	union reg_dxlcdlcalphdetoutx dbyte1_dxlcdlcalphdetout1;
	union reg_dxlcdlcalphdetoutx dbyte1_dxlcdlcalphdetout2;
	union reg_dbytecntrl dbyte1_dbytecntrl;
	union reg_dxphase1ui dbyte1_dxphase1ui;
	union reg_dxlcdlstatus dbyte1_dxlcdlstatus;
	union reg_dxlcdlstatusx dbyte1_dxlcdlstatus2;
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r0;
	union reg_dlytestcntringoscdblcdldqs dbyte1_dlytestcntringoscdblcdldqs;
	union reg_dlytestcntringoscdblcdlwck dbyte1_dlytestcntringoscdblcdlwck;
	volatile uint16_t reservred126[3];
	union reg_rxdiffsediff0 dbyte1_rxdiffsediff0_p0;
	union reg_rxdiffsevrefdacdiff0 dbyte1_rxdiffsevrefdacdiff0_p0;
	union reg_rxdiffsediff1 dbyte1_rxdiffsediff1_p0;
	union reg_rxdiffsevrefdacdiff1 dbyte1_rxdiffsevrefdacdiff1_p0;
	volatile uint16_t reservred127[36];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r1_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r1_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r1_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r1_p0;
	volatile uint16_t reservred128[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r1_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r1_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r1_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r1_p0;
	volatile uint16_t reservred129[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r1_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r1_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r1_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r1_p0;
	volatile uint16_t reservred130[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r1;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r1;
	volatile uint16_t reservred131[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r1;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r1;
	volatile uint16_t reservred132;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r1;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r1;
	volatile uint16_t reservred133[26];
	union reg_dbcurrentdlytiminginfotgx dbyte1_dbcurrentdlytiminginfotg1;
	volatile uint16_t reservred134[26];
	union reg_trainingcntr dbyte1_trainingcntr_r1;
	volatile uint16_t reservred135[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i1;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i1;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i1;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i1;
	volatile uint16_t reservred136[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r1;
	volatile uint16_t reservred137[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r1;
	volatile uint16_t reservred138[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r2_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r2_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r2_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r2_p0;
	volatile uint16_t reservred139[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r2_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r2_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r2_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r2_p0;
	volatile uint16_t reservred140[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r2_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r2_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r2_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r2_p0;
	volatile uint16_t reservred141[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r2;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r2;
	volatile uint16_t reservred142[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r2;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r2;
	volatile uint16_t reservred143;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r2;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r2;
	volatile uint16_t reservred144[53];
	union reg_trainingcntr dbyte1_trainingcntr_r2;
	volatile uint16_t reservred145[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i2;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i2;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i2;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i2;
	volatile uint16_t reservred146[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r2;
	volatile uint16_t reservred147[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r2;
	volatile uint16_t reservred148[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r3_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r3_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r3_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r3_p0;
	volatile uint16_t reservred149[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r3_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r3_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r3_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r3_p0;
	volatile uint16_t reservred150[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r3_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r3_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r3_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r3_p0;
	volatile uint16_t reservred151[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r3;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r3;
	volatile uint16_t reservred152[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r3;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r3;
	volatile uint16_t reservred153;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r3;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r3;
	volatile uint16_t reservred154[53];
	union reg_trainingcntr dbyte1_trainingcntr_r3;
	volatile uint16_t reservred155[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i3;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i3;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i3;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i3;
	volatile uint16_t reservred156[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r3;
	volatile uint16_t reservred157[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r3;
	volatile uint16_t reservred158[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r4_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r4_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r4_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r4_p0;
	volatile uint16_t reservred159[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r4_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r4_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r4_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r4_p0;
	volatile uint16_t reservred160[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r4_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r4_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r4_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r4_p0;
	volatile uint16_t reservred161[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r4;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r4;
	volatile uint16_t reservred162[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r4;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r4;
	volatile uint16_t reservred163;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r4;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r4;
	volatile uint16_t reservred164[53];
	union reg_trainingcntr dbyte1_trainingcntr_r4;
	volatile uint16_t reservred165[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i4;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i4;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i4;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i4;
	volatile uint16_t reservred166[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r4;
	volatile uint16_t reservred167[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r4;
	volatile uint16_t reservred168[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r5_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r5_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r5_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r5_p0;
	volatile uint16_t reservred169[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r5_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r5_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r5_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r5_p0;
	volatile uint16_t reservred170[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r5_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r5_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r5_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r5_p0;
	volatile uint16_t reservred171[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r5;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r5;
	volatile uint16_t reservred172[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r5;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r5;
	volatile uint16_t reservred173;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r5;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r5;
	volatile uint16_t reservred174[53];
	union reg_trainingcntr dbyte1_trainingcntr_r5;
	volatile uint16_t reservred175[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i5;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i5;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i5;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i5;
	volatile uint16_t reservred176[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r5;
	volatile uint16_t reservred177[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r5;
	volatile uint16_t reservred178[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r6_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r6_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r6_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r6_p0;
	volatile uint16_t reservred179[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r6_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r6_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r6_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r6_p0;
	volatile uint16_t reservred180[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r6_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r6_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r6_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r6_p0;
	volatile uint16_t reservred181[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r6;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r6;
	volatile uint16_t reservred182[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r6;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r6;
	volatile uint16_t reservred183;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r6;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r6;
	volatile uint16_t reservred184[53];
	union reg_trainingcntr dbyte1_trainingcntr_r6;
	volatile uint16_t reservred185[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i6;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i6;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i6;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i6;
	volatile uint16_t reservred186[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r6;
	volatile uint16_t reservred187[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r6;
	volatile uint16_t reservred188[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r7_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r7_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r7_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r7_p0;
	volatile uint16_t reservred189[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r7_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r7_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r7_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r7_p0;
	volatile uint16_t reservred190[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r7_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r7_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r7_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r7_p0;
	volatile uint16_t reservred191[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r7;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r7;
	volatile uint16_t reservred192[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r7;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r7;
	volatile uint16_t reservred193;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r7;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r7;
	volatile uint16_t reservred194[53];
	union reg_trainingcntr dbyte1_trainingcntr_r7;
	volatile uint16_t reservred195[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i7;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i7;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i7;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i7;
	volatile uint16_t reservred196[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r7;
	volatile uint16_t reservred197[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r7;
	volatile uint16_t reservred198[45];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r8_p0;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r8_p0;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r8_p0;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r8_p0;
	volatile uint16_t reservred199[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r8_p0;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r8_p0;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r8_p0;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r8_p0;
	volatile uint16_t reservred200[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r8_p0;
	union reg_vrefdac1 dbyte1_vrefdac1_r8_p0;
	union reg_vrefdac2 dbyte1_vrefdac2_r8_p0;
	union reg_vrefdac3 dbyte1_vrefdac3_r8_p0;
	volatile uint16_t reservred201[2];
	union reg_rxdfe0fifochkerrval dbyte1_rxdfe0fifochkerrval_r8;
	union reg_rxdfe1fifochkerrval dbyte1_rxdfe1fifochkerrval_r8;
	volatile uint16_t reservred202[26];
	union reg_rxdfe0fifoinfo dbyte1_rxdfe0fifoinfo_r8;
	union reg_rxdfe1fifoinfo dbyte1_rxdfe1fifoinfo_r8;
	volatile uint16_t reservred203;
	union reg_rxdfe0fifocontents dbyte1_rxdfe0fifocontents_r8;
	union reg_rxdfe1fifocontents dbyte1_rxdfe1fifocontents_r8;
	volatile uint16_t reservred204[53];
	union reg_trainingcntr dbyte1_trainingcntr_r8;
	volatile uint16_t reservred205[10];
	union reg_dtsmlanectrl0 dbyte1_dtsmlanectrl0_i8;
	union reg_dtsmcmpcount dbyte1_dtsmcmpcount_i8;
	union reg_dtsmerrcount dbyte1_dtsmerrcount_i8;
	union reg_dtsmgoodcount dbyte1_dtsmgoodcount_i8;
	volatile uint16_t reservred206[5];
	union reg_trainingincdecdtsmen dbyte1_trainingincdecdtsmen_r8;
	volatile uint16_t reservred207[35];
	union reg_dlytestcntringoscdblcdldq dbyte1_dlytestcntringoscdblcdldq_r8;
	volatile uint16_t reservred208[1168];
	union reg_rxreplicalcdlstatus dbyte1_rxreplicalcdlstatus;
	union reg_rxreplicalcdlstatusx dbyte1_rxreplicalcdlstatus2;
	volatile uint16_t reservred209[651];
	union reg_dfimrl dbyte2_dfimrl_p0;
	union reg_enablewritelinkecc dbyte2_enablewritelinkecc_p0;
	union reg_dbytemiscmode dbyte2_dbytemiscmode;
	union reg_dxdficlkdis dbyte2_dxdficlkdis_p0;
	union reg_dxpclkdis dbyte2_dxpclkdis_p0;
	union reg_rxdigstrben dbyte2_rxdigstrben_p0;
	union reg_dxpipeen dbyte2_dxpipeen_p0;
	union reg_txdcamode dbyte2_txdcamode_p0;
	volatile uint16_t reservred210;
	union reg_rxdfemodecfg dbyte2_rxdfemodecfg_p0;
	union reg_dxrxstandbyen dbyte2_dxrxstandbyen;
	union reg_dxdigstrobemode dbyte2_dxdigstrobemode_p0;
	union reg_pptdqscntinvtrntg0 dbyte2_pptdqscntinvtrntg0_p0;
	union reg_pptdqscntinvtrntg1 dbyte2_pptdqscntinvtrntg1_p0;
	volatile uint16_t reservred211;
	union reg_rxreplicactl04 dbyte2_rxreplicactl04_p0;
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r0_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r0_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r0_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r0_p0;
	union reg_rxreplicarangeval dbyte2_rxreplicarangeval_p0;
	union reg_pptwck2dqocntinvtrntg0 dbyte2_pptwck2dqocntinvtrntg0_p0;
	union reg_pptwck2dqocntinvtrntg1 dbyte2_pptwck2dqocntinvtrntg1_p0;
	union reg_dbytereserved0 dbyte2_dbytereserved0_p0;
	union reg_dbytereserved1 dbyte2_dbytereserved1_p0;
	volatile uint16_t reservred212;
	union reg_mtestmuxsel dbyte2_mtestmuxsel;
	volatile uint16_t reservred213[5];
	union reg_rxendlytg0 dbyte2_rxendlytg0_p0;
	union reg_rxendlytg1 dbyte2_rxendlytg1_p0;
	volatile uint16_t reservred214[2];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r0_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r0_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r0_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r0_p0;
	union reg_txdqsdlytg0 dbyte2_txdqsdlytg0_p0;
	union reg_txdqsdlytg1 dbyte2_txdqsdlytg1_p0;
	union reg_txwckdlytg0 dbyte2_txwckdlytg0_p0;
	union reg_txwckdlytg1 dbyte2_txwckdlytg1_p0;
	volatile uint16_t reservred215[2];
	union reg_txslewdiff0 dbyte2_txslewdiff0_p0;
	union reg_txslewdiff1 dbyte2_txslewdiff1_p0;
	union reg_txmodectlse0 dbyte2_txmodectlse0_p0;
	volatile uint16_t reservred216[2];
	union reg_txslewse0 dbyte2_txslewse0_p0;
	volatile uint16_t reservred217;
	union reg_txmodectldiff0 dbyte2_txmodectldiff0_p0;
	union reg_txmodectldiff1 dbyte2_txmodectldiff1_p0;
	union reg_rxvrefctl dbyte2_rxvrefctl_p0;
	union reg_rxmodectlse0 dbyte2_rxmodectlse0_p0;
	union reg_rxmodectlrxreplica dbyte2_rxmodectlrxreplica_p0;
	union reg_rxmodectldiff0 dbyte2_rxmodectldiff0_p0;
	union reg_rxmodectldiff1 dbyte2_rxmodectldiff1_p0;
	union reg_rxgaincurradjdiff0 dbyte2_rxgaincurradjdiff0_p0;
	union reg_rxgaincurradjdiff1 dbyte2_rxgaincurradjdiff1_p0;
	union reg_rxgaincurradjrxreplica dbyte2_rxgaincurradjrxreplica_p0;
	volatile uint16_t reservred218;
	union reg_tximpedancese0 dbyte2_tximpedancese0_p0;
	volatile uint16_t reservred219;
	union reg_tximpedancediff0t dbyte2_tximpedancediff0t_p0;
	union reg_tximpedancediff0c dbyte2_tximpedancediff0c_p0;
	union reg_tximpedancediff1t dbyte2_tximpedancediff1t_p0;
	union reg_tximpedancediff1c dbyte2_tximpedancediff1c_p0;
	volatile uint16_t reservred220[2];
	union reg_odtimpedancese0 dbyte2_odtimpedancese0_p0;
	volatile uint16_t reservred221;
	union reg_odtimpedancediff0t dbyte2_odtimpedancediff0t_p0;
	union reg_odtimpedancediff0c dbyte2_odtimpedancediff0c_p0;
	union reg_odtimpedancediff1t dbyte2_odtimpedancediff1t_p0;
	union reg_odtimpedancediff1c dbyte2_odtimpedancediff1c_p0;
	union reg_vrefdac0 dbyte2_vrefdac0_r0_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r0_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r0_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r0_p0;
	union reg_rxdfe0fifocheckstatus dbyte2_rxdfe0fifocheckstatus;
	union reg_rxdfe1fifocheckstatus dbyte2_rxdfe1fifocheckstatus;
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r0;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r0;
	union reg_rxclkcntl dbyte2_rxclkcntl;
	union reg_rxclkcntl dbyte2_rxclkcntl1_p0;
	volatile uint16_t reservred222[2];
	union reg_txdqsdcactrlttg0 dbyte2_txdqsdcactrlttg0_p0;
	union reg_txdqsdcactrlttg1 dbyte2_txdqsdcactrlttg1_p0;
	union reg_txdqsdcactrlctg0 dbyte2_txdqsdcactrlctg0_p0;
	union reg_txdqsdcactrlctg1 dbyte2_txdqsdcactrlctg1_p0;
	union reg_txwckdcactrlttg0 dbyte2_txwckdcactrlttg0_p0;
	union reg_txwckdcactrlttg1 dbyte2_txwckdcactrlttg1_p0;
	union reg_txwckdcactrlctg0 dbyte2_txwckdcactrlctg0_p0;
	union reg_txwckdcactrlctg1 dbyte2_txwckdcactrlctg1_p0;
	union reg_rxwckdcactrlttg0 dbyte2_rxwckdcactrlttg0_p0;
	union reg_rxwckdcactrlttg1 dbyte2_rxwckdcactrlttg1_p0;
	union reg_rxwckdcactrlctg0 dbyte2_rxwckdcactrlctg0_p0;
	union reg_rxwckdcactrlctg1 dbyte2_rxwckdcactrlctg1_p0;
	union reg_txdqdcactrltg0 dbyte2_txdqdcactrltg0_p0;
	union reg_txdqdcactrltg1 dbyte2_txdqdcactrltg1_p0;
	volatile uint16_t reservred223[8];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r0;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r0;
	union reg_rxfifovisibility dbyte2_rxfifovisibility;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r0;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r0;
	union reg_wckdiffctl dbyte2_wckdiffctl;
	volatile uint16_t reservred224[10];
	union reg_dq0lnsel dbyte2_dq0lnsel;
	union reg_dq1lnsel dbyte2_dq1lnsel;
	union reg_dq2lnsel dbyte2_dq2lnsel;
	union reg_dq3lnsel dbyte2_dq3lnsel;
	union reg_dq4lnsel dbyte2_dq4lnsel;
	union reg_dq5lnsel dbyte2_dq5lnsel;
	union reg_dq6lnsel dbyte2_dq6lnsel;
	union reg_dq7lnsel dbyte2_dq7lnsel;
	volatile uint16_t reservred225;
	union reg_asyncdbytetxmode dbyte2_asyncdbytetxmode;
	union reg_asyncdbyterxmode dbyte2_asyncdbyterxmode;
	union reg_asyncdbytetxen dbyte2_asyncdbytetxen;
	union reg_asyncdbytetxdata dbyte2_asyncdbytetxdata;
	union reg_asyncdbyterxdata dbyte2_asyncdbyterxdata;
	union reg_seldbcurdlytmnginfo dbyte2_seldbcurdlytmnginfo;
	union reg_dbcurrentdlytiminginfotgx dbyte2_dbcurrentdlytiminginfotg0;
	volatile uint16_t reservred226;
	union reg_dxcoreloopbackmode dbyte2_dxcoreloopbackmode;
	union reg_dxloopbacken dbyte2_dxloopbacken;
	union reg_dxrxpowerdown dbyte2_dxrxpowerdown;
	union reg_dxdigstrobegensel dbyte2_dxdigstrobegensel;
	union reg_dxdigstrobepat dbyte2_dxdigstrobepat;
	union reg_dxrxstrobeenpatwck dbyte2_dxrxstrobeenpatwck;
	union reg_dxodten dbyte2_dxodten;
	union reg_dxpdsamplediff dbyte2_dxpdsamplediff;
	union reg_rxclktrkerrx dbyte2_rxclktrkerr00;
	volatile uint16_t reservred227[4];
	union reg_pptinfosel dbyte2_pptinfosel;
	union reg_wck2dqopptinfo dbyte2_wck2dqopptinfo;
	union reg_dqs2dqpptinfo dbyte2_dqs2dqpptinfo;
	union reg_pptrxdqstrackinfo dbyte2_pptrxdqstrackinfo;
	union reg_pptrxenevnt dbyte2_pptrxenevnt;
	union reg_pptctlstatic dbyte2_pptctlstatic;
	union reg_pptctldyn dbyte2_pptctldyn;
	union reg_rxtrainpattern8bitmode dbyte2_rxtrainpattern8bitmode_p0;
	union reg_rxtrainpatternenable dbyte2_rxtrainpatternenable;
	union reg_trainingparam dbyte2_trainingparam;
	union reg_trainingparam1 dbyte2_trainingparam1;
	volatile uint16_t reservred228;
	union reg_trainingcntr dbyte2_trainingcntr_r0;
	volatile uint16_t reservred229;
	union reg_rxreplicactlx dbyte2_rxreplicactl00;
	union reg_rxreplicactl01 dbyte2_rxreplicactl01_p0;
	union reg_rxreplicactl02 dbyte2_rxreplicactl02_p0;
	union reg_rxreplicactl03 dbyte2_rxreplicactl03_p0;
	union reg_dtsmbytectrlx dbyte2_dtsmbytectrl0;
	union reg_dtsmbytectrlx dbyte2_dtsmbytectrl1;
	union reg_txchkdataselects dbyte2_txchkdataselects;
	union reg_dtsmgateinc dbyte2_dtsmgateinc;
	union reg_dtsmgatedec dbyte2_dtsmgatedec;
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i0;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i0;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i0;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i0;
	union reg_dtsmgoodbar dbyte2_dtsmgoodbar;
	union reg_dtsmerrbar dbyte2_dtsmerrbar;
	union reg_dtsmcountclears dbyte2_dtsmcountclears;
	union reg_dtsmgoodthldxingind dbyte2_dtsmgoodthldxingind;
	union reg_dtsmerrthldxingind dbyte2_dtsmerrthldxingind;
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r0;
	volatile uint16_t reservred230[17];
	union reg_rxreplicapathphase0 dbyte2_rxreplicapathphase0_p0;
	union reg_rxreplicapathphase1 dbyte2_rxreplicapathphase1_p0;
	union reg_rxreplicapathphase2 dbyte2_rxreplicapathphase2_p0;
	union reg_rxreplicapathphase3 dbyte2_rxreplicapathphase3_p0;
	union reg_rxreplicapathphase4 dbyte2_rxreplicapathphase4_p0;
	union reg_rxreplicalcdlph1ui dbyte2_rxreplicalcdlph1ui;
	union reg_rxreplicarationow dbyte2_rxreplicarationow;
	union reg_rxreplicarxclkdlycorrection dbyte2_rxreplicarxclkdlycorrection;
	union reg_rxreplicastatusx dbyte2_rxreplicastatus00;
	union reg_rxreplicauicalwait dbyte2_rxreplicauicalwait;
	union reg_rxreplicainterval dbyte2_rxreplicainterval;
	union reg_dxlcdlcalphdetoutx dbyte2_dxlcdlcalphdetout0;
	union reg_dxlcdlcalphdetoutx dbyte2_dxlcdlcalphdetout1;
	union reg_dxlcdlcalphdetoutx dbyte2_dxlcdlcalphdetout2;
	union reg_dbytecntrl dbyte2_dbytecntrl;
	union reg_dxphase1ui dbyte2_dxphase1ui;
	union reg_dxlcdlstatus dbyte2_dxlcdlstatus;
	union reg_dxlcdlstatusx dbyte2_dxlcdlstatus2;
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r0;
	union reg_dlytestcntringoscdblcdldqs dbyte2_dlytestcntringoscdblcdldqs;
	union reg_dlytestcntringoscdblcdlwck dbyte2_dlytestcntringoscdblcdlwck;
	volatile uint16_t reservred231[3];
	union reg_rxdiffsediff0 dbyte2_rxdiffsediff0_p0;
	union reg_rxdiffsevrefdacdiff0 dbyte2_rxdiffsevrefdacdiff0_p0;
	union reg_rxdiffsediff1 dbyte2_rxdiffsediff1_p0;
	union reg_rxdiffsevrefdacdiff1 dbyte2_rxdiffsevrefdacdiff1_p0;
	volatile uint16_t reservred232[36];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r1_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r1_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r1_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r1_p0;
	volatile uint16_t reservred233[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r1_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r1_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r1_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r1_p0;
	volatile uint16_t reservred234[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r1_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r1_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r1_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r1_p0;
	volatile uint16_t reservred235[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r1;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r1;
	volatile uint16_t reservred236[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r1;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r1;
	volatile uint16_t reservred237;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r1;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r1;
	volatile uint16_t reservred238[26];
	union reg_dbcurrentdlytiminginfotgx dbyte2_dbcurrentdlytiminginfotg1;
	volatile uint16_t reservred239[26];
	union reg_trainingcntr dbyte2_trainingcntr_r1;
	volatile uint16_t reservred240[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i1;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i1;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i1;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i1;
	volatile uint16_t reservred241[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r1;
	volatile uint16_t reservred242[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r1;
	volatile uint16_t reservred243[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r2_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r2_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r2_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r2_p0;
	volatile uint16_t reservred244[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r2_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r2_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r2_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r2_p0;
	volatile uint16_t reservred245[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r2_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r2_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r2_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r2_p0;
	volatile uint16_t reservred246[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r2;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r2;
	volatile uint16_t reservred247[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r2;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r2;
	volatile uint16_t reservred248;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r2;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r2;
	volatile uint16_t reservred249[53];
	union reg_trainingcntr dbyte2_trainingcntr_r2;
	volatile uint16_t reservred250[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i2;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i2;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i2;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i2;
	volatile uint16_t reservred251[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r2;
	volatile uint16_t reservred252[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r2;
	volatile uint16_t reservred253[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r3_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r3_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r3_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r3_p0;
	volatile uint16_t reservred254[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r3_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r3_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r3_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r3_p0;
	volatile uint16_t reservred255[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r3_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r3_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r3_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r3_p0;
	volatile uint16_t reservred256[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r3;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r3;
	volatile uint16_t reservred257[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r3;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r3;
	volatile uint16_t reservred258;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r3;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r3;
	volatile uint16_t reservred259[53];
	union reg_trainingcntr dbyte2_trainingcntr_r3;
	volatile uint16_t reservred260[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i3;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i3;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i3;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i3;
	volatile uint16_t reservred261[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r3;
	volatile uint16_t reservred262[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r3;
	volatile uint16_t reservred263[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r4_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r4_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r4_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r4_p0;
	volatile uint16_t reservred264[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r4_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r4_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r4_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r4_p0;
	volatile uint16_t reservred265[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r4_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r4_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r4_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r4_p0;
	volatile uint16_t reservred266[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r4;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r4;
	volatile uint16_t reservred267[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r4;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r4;
	volatile uint16_t reservred268;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r4;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r4;
	volatile uint16_t reservred269[53];
	union reg_trainingcntr dbyte2_trainingcntr_r4;
	volatile uint16_t reservred270[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i4;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i4;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i4;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i4;
	volatile uint16_t reservred271[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r4;
	volatile uint16_t reservred272[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r4;
	volatile uint16_t reservred273[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r5_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r5_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r5_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r5_p0;
	volatile uint16_t reservred274[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r5_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r5_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r5_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r5_p0;
	volatile uint16_t reservred275[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r5_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r5_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r5_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r5_p0;
	volatile uint16_t reservred276[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r5;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r5;
	volatile uint16_t reservred277[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r5;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r5;
	volatile uint16_t reservred278;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r5;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r5;
	volatile uint16_t reservred279[53];
	union reg_trainingcntr dbyte2_trainingcntr_r5;
	volatile uint16_t reservred280[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i5;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i5;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i5;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i5;
	volatile uint16_t reservred281[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r5;
	volatile uint16_t reservred282[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r5;
	volatile uint16_t reservred283[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r6_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r6_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r6_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r6_p0;
	volatile uint16_t reservred284[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r6_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r6_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r6_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r6_p0;
	volatile uint16_t reservred285[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r6_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r6_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r6_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r6_p0;
	volatile uint16_t reservred286[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r6;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r6;
	volatile uint16_t reservred287[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r6;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r6;
	volatile uint16_t reservred288;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r6;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r6;
	volatile uint16_t reservred289[53];
	union reg_trainingcntr dbyte2_trainingcntr_r6;
	volatile uint16_t reservred290[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i6;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i6;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i6;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i6;
	volatile uint16_t reservred291[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r6;
	volatile uint16_t reservred292[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r6;
	volatile uint16_t reservred293[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r7_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r7_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r7_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r7_p0;
	volatile uint16_t reservred294[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r7_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r7_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r7_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r7_p0;
	volatile uint16_t reservred295[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r7_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r7_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r7_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r7_p0;
	volatile uint16_t reservred296[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r7;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r7;
	volatile uint16_t reservred297[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r7;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r7;
	volatile uint16_t reservred298;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r7;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r7;
	volatile uint16_t reservred299[53];
	union reg_trainingcntr dbyte2_trainingcntr_r7;
	volatile uint16_t reservred300[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i7;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i7;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i7;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i7;
	volatile uint16_t reservred301[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r7;
	volatile uint16_t reservred302[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r7;
	volatile uint16_t reservred303[45];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r8_p0;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r8_p0;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r8_p0;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r8_p0;
	volatile uint16_t reservred304[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r8_p0;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r8_p0;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r8_p0;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r8_p0;
	volatile uint16_t reservred305[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r8_p0;
	union reg_vrefdac1 dbyte2_vrefdac1_r8_p0;
	union reg_vrefdac2 dbyte2_vrefdac2_r8_p0;
	union reg_vrefdac3 dbyte2_vrefdac3_r8_p0;
	volatile uint16_t reservred306[2];
	union reg_rxdfe0fifochkerrval dbyte2_rxdfe0fifochkerrval_r8;
	union reg_rxdfe1fifochkerrval dbyte2_rxdfe1fifochkerrval_r8;
	volatile uint16_t reservred307[26];
	union reg_rxdfe0fifoinfo dbyte2_rxdfe0fifoinfo_r8;
	union reg_rxdfe1fifoinfo dbyte2_rxdfe1fifoinfo_r8;
	volatile uint16_t reservred308;
	union reg_rxdfe0fifocontents dbyte2_rxdfe0fifocontents_r8;
	union reg_rxdfe1fifocontents dbyte2_rxdfe1fifocontents_r8;
	volatile uint16_t reservred309[53];
	union reg_trainingcntr dbyte2_trainingcntr_r8;
	volatile uint16_t reservred310[10];
	union reg_dtsmlanectrl0 dbyte2_dtsmlanectrl0_i8;
	union reg_dtsmcmpcount dbyte2_dtsmcmpcount_i8;
	union reg_dtsmerrcount dbyte2_dtsmerrcount_i8;
	union reg_dtsmgoodcount dbyte2_dtsmgoodcount_i8;
	volatile uint16_t reservred311[5];
	union reg_trainingincdecdtsmen dbyte2_trainingincdecdtsmen_r8;
	volatile uint16_t reservred312[35];
	union reg_dlytestcntringoscdblcdldq dbyte2_dlytestcntringoscdblcdldq_r8;
	volatile uint16_t reservred313[1168];
	union reg_rxreplicalcdlstatus dbyte2_rxreplicalcdlstatus;
	union reg_rxreplicalcdlstatusx dbyte2_rxreplicalcdlstatus2;
	volatile uint16_t reservred314[651];
	union reg_dfimrl dbyte3_dfimrl_p0;
	union reg_enablewritelinkecc dbyte3_enablewritelinkecc_p0;
	union reg_dbytemiscmode dbyte3_dbytemiscmode;
	union reg_dxdficlkdis dbyte3_dxdficlkdis_p0;
	union reg_dxpclkdis dbyte3_dxpclkdis_p0;
	union reg_rxdigstrben dbyte3_rxdigstrben_p0;
	union reg_dxpipeen dbyte3_dxpipeen_p0;
	union reg_txdcamode dbyte3_txdcamode_p0;
	volatile uint16_t reservred315;
	union reg_rxdfemodecfg dbyte3_rxdfemodecfg_p0;
	union reg_dxrxstandbyen dbyte3_dxrxstandbyen;
	union reg_dxdigstrobemode dbyte3_dxdigstrobemode_p0;
	union reg_pptdqscntinvtrntg0 dbyte3_pptdqscntinvtrntg0_p0;
	union reg_pptdqscntinvtrntg1 dbyte3_pptdqscntinvtrntg1_p0;
	volatile uint16_t reservred316;
	union reg_rxreplicactl04 dbyte3_rxreplicactl04_p0;
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r0_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r0_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r0_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r0_p0;
	union reg_rxreplicarangeval dbyte3_rxreplicarangeval_p0;
	union reg_pptwck2dqocntinvtrntg0 dbyte3_pptwck2dqocntinvtrntg0_p0;
	union reg_pptwck2dqocntinvtrntg1 dbyte3_pptwck2dqocntinvtrntg1_p0;
	union reg_dbytereserved0 dbyte3_dbytereserved0_p0;
	union reg_dbytereserved1 dbyte3_dbytereserved1_p0;
	volatile uint16_t reservred317;
	union reg_mtestmuxsel dbyte3_mtestmuxsel;
	volatile uint16_t reservred318[5];
	union reg_rxendlytg0 dbyte3_rxendlytg0_p0;
	union reg_rxendlytg1 dbyte3_rxendlytg1_p0;
	volatile uint16_t reservred319[2];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r0_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r0_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r0_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r0_p0;
	union reg_txdqsdlytg0 dbyte3_txdqsdlytg0_p0;
	union reg_txdqsdlytg1 dbyte3_txdqsdlytg1_p0;
	union reg_txwckdlytg0 dbyte3_txwckdlytg0_p0;
	union reg_txwckdlytg1 dbyte3_txwckdlytg1_p0;
	volatile uint16_t reservred320[2];
	union reg_txslewdiff0 dbyte3_txslewdiff0_p0;
	union reg_txslewdiff1 dbyte3_txslewdiff1_p0;
	union reg_txmodectlse0 dbyte3_txmodectlse0_p0;
	volatile uint16_t reservred321[2];
	union reg_txslewse0 dbyte3_txslewse0_p0;
	volatile uint16_t reservred322;
	union reg_txmodectldiff0 dbyte3_txmodectldiff0_p0;
	union reg_txmodectldiff1 dbyte3_txmodectldiff1_p0;
	union reg_rxvrefctl dbyte3_rxvrefctl_p0;
	union reg_rxmodectlse0 dbyte3_rxmodectlse0_p0;
	union reg_rxmodectlrxreplica dbyte3_rxmodectlrxreplica_p0;
	union reg_rxmodectldiff0 dbyte3_rxmodectldiff0_p0;
	union reg_rxmodectldiff1 dbyte3_rxmodectldiff1_p0;
	union reg_rxgaincurradjdiff0 dbyte3_rxgaincurradjdiff0_p0;
	union reg_rxgaincurradjdiff1 dbyte3_rxgaincurradjdiff1_p0;
	union reg_rxgaincurradjrxreplica dbyte3_rxgaincurradjrxreplica_p0;
	volatile uint16_t reservred323;
	union reg_tximpedancese0 dbyte3_tximpedancese0_p0;
	volatile uint16_t reservred324;
	union reg_tximpedancediff0t dbyte3_tximpedancediff0t_p0;
	union reg_tximpedancediff0c dbyte3_tximpedancediff0c_p0;
	union reg_tximpedancediff1t dbyte3_tximpedancediff1t_p0;
	union reg_tximpedancediff1c dbyte3_tximpedancediff1c_p0;
	volatile uint16_t reservred325[2];
	union reg_odtimpedancese0 dbyte3_odtimpedancese0_p0;
	volatile uint16_t reservred326;
	union reg_odtimpedancediff0t dbyte3_odtimpedancediff0t_p0;
	union reg_odtimpedancediff0c dbyte3_odtimpedancediff0c_p0;
	union reg_odtimpedancediff1t dbyte3_odtimpedancediff1t_p0;
	union reg_odtimpedancediff1c dbyte3_odtimpedancediff1c_p0;
	union reg_vrefdac0 dbyte3_vrefdac0_r0_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r0_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r0_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r0_p0;
	union reg_rxdfe0fifocheckstatus dbyte3_rxdfe0fifocheckstatus;
	union reg_rxdfe1fifocheckstatus dbyte3_rxdfe1fifocheckstatus;
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r0;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r0;
	union reg_rxclkcntl dbyte3_rxclkcntl;
	union reg_rxclkcntl dbyte3_rxclkcntl1_p0;
	volatile uint16_t reservred327[2];
	union reg_txdqsdcactrlttg0 dbyte3_txdqsdcactrlttg0_p0;
	union reg_txdqsdcactrlttg1 dbyte3_txdqsdcactrlttg1_p0;
	union reg_txdqsdcactrlctg0 dbyte3_txdqsdcactrlctg0_p0;
	union reg_txdqsdcactrlctg1 dbyte3_txdqsdcactrlctg1_p0;
	union reg_txwckdcactrlttg0 dbyte3_txwckdcactrlttg0_p0;
	union reg_txwckdcactrlttg1 dbyte3_txwckdcactrlttg1_p0;
	union reg_txwckdcactrlctg0 dbyte3_txwckdcactrlctg0_p0;
	union reg_txwckdcactrlctg1 dbyte3_txwckdcactrlctg1_p0;
	union reg_rxwckdcactrlttg0 dbyte3_rxwckdcactrlttg0_p0;
	union reg_rxwckdcactrlttg1 dbyte3_rxwckdcactrlttg1_p0;
	union reg_rxwckdcactrlctg0 dbyte3_rxwckdcactrlctg0_p0;
	union reg_rxwckdcactrlctg1 dbyte3_rxwckdcactrlctg1_p0;
	union reg_txdqdcactrltg0 dbyte3_txdqdcactrltg0_p0;
	union reg_txdqdcactrltg1 dbyte3_txdqdcactrltg1_p0;
	volatile uint16_t reservred328[8];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r0;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r0;
	union reg_rxfifovisibility dbyte3_rxfifovisibility;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r0;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r0;
	union reg_wckdiffctl dbyte3_wckdiffctl;
	volatile uint16_t reservred329[10];
	union reg_dq0lnsel dbyte3_dq0lnsel;
	union reg_dq1lnsel dbyte3_dq1lnsel;
	union reg_dq2lnsel dbyte3_dq2lnsel;
	union reg_dq3lnsel dbyte3_dq3lnsel;
	union reg_dq4lnsel dbyte3_dq4lnsel;
	union reg_dq5lnsel dbyte3_dq5lnsel;
	union reg_dq6lnsel dbyte3_dq6lnsel;
	union reg_dq7lnsel dbyte3_dq7lnsel;
	volatile uint16_t reservred330;
	union reg_asyncdbytetxmode dbyte3_asyncdbytetxmode;
	union reg_asyncdbyterxmode dbyte3_asyncdbyterxmode;
	union reg_asyncdbytetxen dbyte3_asyncdbytetxen;
	union reg_asyncdbytetxdata dbyte3_asyncdbytetxdata;
	union reg_asyncdbyterxdata dbyte3_asyncdbyterxdata;
	union reg_seldbcurdlytmnginfo dbyte3_seldbcurdlytmnginfo;
	union reg_dbcurrentdlytiminginfotgx dbyte3_dbcurrentdlytiminginfotg0;
	volatile uint16_t reservred331;
	union reg_dxcoreloopbackmode dbyte3_dxcoreloopbackmode;
	union reg_dxloopbacken dbyte3_dxloopbacken;
	union reg_dxrxpowerdown dbyte3_dxrxpowerdown;
	union reg_dxdigstrobegensel dbyte3_dxdigstrobegensel;
	union reg_dxdigstrobepat dbyte3_dxdigstrobepat;
	union reg_dxrxstrobeenpatwck dbyte3_dxrxstrobeenpatwck;
	union reg_dxodten dbyte3_dxodten;
	union reg_dxpdsamplediff dbyte3_dxpdsamplediff;
	union reg_rxclktrkerrx dbyte3_rxclktrkerr00;
	volatile uint16_t reservred332[4];
	union reg_pptinfosel dbyte3_pptinfosel;
	union reg_wck2dqopptinfo dbyte3_wck2dqopptinfo;
	union reg_dqs2dqpptinfo dbyte3_dqs2dqpptinfo;
	union reg_pptrxdqstrackinfo dbyte3_pptrxdqstrackinfo;
	union reg_pptrxenevnt dbyte3_pptrxenevnt;
	union reg_pptctlstatic dbyte3_pptctlstatic;
	union reg_pptctldyn dbyte3_pptctldyn;
	union reg_rxtrainpattern8bitmode dbyte3_rxtrainpattern8bitmode_p0;
	union reg_rxtrainpatternenable dbyte3_rxtrainpatternenable;
	union reg_trainingparam dbyte3_trainingparam;
	union reg_trainingparam1 dbyte3_trainingparam1;
	volatile uint16_t reservred333;
	union reg_trainingcntr dbyte3_trainingcntr_r0;
	volatile uint16_t reservred334;
	union reg_rxreplicactlx dbyte3_rxreplicactl00;
	union reg_rxreplicactl01 dbyte3_rxreplicactl01_p0;
	union reg_rxreplicactl02 dbyte3_rxreplicactl02_p0;
	union reg_rxreplicactl03 dbyte3_rxreplicactl03_p0;
	union reg_dtsmbytectrlx dbyte3_dtsmbytectrl0;
	union reg_dtsmbytectrlx dbyte3_dtsmbytectrl1;
	union reg_txchkdataselects dbyte3_txchkdataselects;
	union reg_dtsmgateinc dbyte3_dtsmgateinc;
	union reg_dtsmgatedec dbyte3_dtsmgatedec;
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i0;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i0;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i0;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i0;
	union reg_dtsmgoodbar dbyte3_dtsmgoodbar;
	union reg_dtsmerrbar dbyte3_dtsmerrbar;
	union reg_dtsmcountclears dbyte3_dtsmcountclears;
	union reg_dtsmgoodthldxingind dbyte3_dtsmgoodthldxingind;
	union reg_dtsmerrthldxingind dbyte3_dtsmerrthldxingind;
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r0;
	volatile uint16_t reservred335[17];
	union reg_rxreplicapathphase0 dbyte3_rxreplicapathphase0_p0;
	union reg_rxreplicapathphase1 dbyte3_rxreplicapathphase1_p0;
	union reg_rxreplicapathphase2 dbyte3_rxreplicapathphase2_p0;
	union reg_rxreplicapathphase3 dbyte3_rxreplicapathphase3_p0;
	union reg_rxreplicapathphase4 dbyte3_rxreplicapathphase4_p0;
	union reg_rxreplicalcdlph1ui dbyte3_rxreplicalcdlph1ui;
	union reg_rxreplicarationow dbyte3_rxreplicarationow;
	union reg_rxreplicarxclkdlycorrection dbyte3_rxreplicarxclkdlycorrection;
	union reg_rxreplicastatusx dbyte3_rxreplicastatus00;
	union reg_rxreplicauicalwait dbyte3_rxreplicauicalwait;
	union reg_rxreplicainterval dbyte3_rxreplicainterval;
	union reg_dxlcdlcalphdetoutx dbyte3_dxlcdlcalphdetout0;
	union reg_dxlcdlcalphdetoutx dbyte3_dxlcdlcalphdetout1;
	union reg_dxlcdlcalphdetoutx dbyte3_dxlcdlcalphdetout2;
	union reg_dbytecntrl dbyte3_dbytecntrl;
	union reg_dxphase1ui dbyte3_dxphase1ui;
	union reg_dxlcdlstatus dbyte3_dxlcdlstatus;
	union reg_dxlcdlstatusx dbyte3_dxlcdlstatus2;
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r0;
	union reg_dlytestcntringoscdblcdldqs dbyte3_dlytestcntringoscdblcdldqs;
	union reg_dlytestcntringoscdblcdlwck dbyte3_dlytestcntringoscdblcdlwck;
	volatile uint16_t reservred336[3];
	union reg_rxdiffsediff0 dbyte3_rxdiffsediff0_p0;
	union reg_rxdiffsevrefdacdiff0 dbyte3_rxdiffsevrefdacdiff0_p0;
	union reg_rxdiffsediff1 dbyte3_rxdiffsediff1_p0;
	union reg_rxdiffsevrefdacdiff1 dbyte3_rxdiffsevrefdacdiff1_p0;
	volatile uint16_t reservred337[36];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r1_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r1_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r1_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r1_p0;
	volatile uint16_t reservred338[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r1_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r1_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r1_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r1_p0;
	volatile uint16_t reservred339[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r1_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r1_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r1_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r1_p0;
	volatile uint16_t reservred340[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r1;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r1;
	volatile uint16_t reservred341[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r1;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r1;
	volatile uint16_t reservred342;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r1;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r1;
	volatile uint16_t reservred343[26];
	union reg_dbcurrentdlytiminginfotgx dbyte3_dbcurrentdlytiminginfotg1;
	volatile uint16_t reservred344[26];
	union reg_trainingcntr dbyte3_trainingcntr_r1;
	volatile uint16_t reservred345[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i1;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i1;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i1;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i1;
	volatile uint16_t reservred346[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r1;
	volatile uint16_t reservred347[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r1;
	volatile uint16_t reservred348[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r2_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r2_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r2_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r2_p0;
	volatile uint16_t reservred349[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r2_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r2_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r2_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r2_p0;
	volatile uint16_t reservred350[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r2_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r2_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r2_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r2_p0;
	volatile uint16_t reservred351[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r2;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r2;
	volatile uint16_t reservred352[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r2;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r2;
	volatile uint16_t reservred353;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r2;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r2;
	volatile uint16_t reservred354[53];
	union reg_trainingcntr dbyte3_trainingcntr_r2;
	volatile uint16_t reservred355[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i2;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i2;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i2;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i2;
	volatile uint16_t reservred356[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r2;
	volatile uint16_t reservred357[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r2;
	volatile uint16_t reservred358[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r3_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r3_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r3_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r3_p0;
	volatile uint16_t reservred359[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r3_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r3_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r3_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r3_p0;
	volatile uint16_t reservred360[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r3_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r3_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r3_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r3_p0;
	volatile uint16_t reservred361[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r3;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r3;
	volatile uint16_t reservred362[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r3;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r3;
	volatile uint16_t reservred363;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r3;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r3;
	volatile uint16_t reservred364[53];
	union reg_trainingcntr dbyte3_trainingcntr_r3;
	volatile uint16_t reservred365[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i3;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i3;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i3;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i3;
	volatile uint16_t reservred366[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r3;
	volatile uint16_t reservred367[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r3;
	volatile uint16_t reservred368[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r4_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r4_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r4_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r4_p0;
	volatile uint16_t reservred369[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r4_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r4_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r4_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r4_p0;
	volatile uint16_t reservred370[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r4_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r4_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r4_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r4_p0;
	volatile uint16_t reservred371[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r4;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r4;
	volatile uint16_t reservred372[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r4;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r4;
	volatile uint16_t reservred373;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r4;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r4;
	volatile uint16_t reservred374[53];
	union reg_trainingcntr dbyte3_trainingcntr_r4;
	volatile uint16_t reservred375[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i4;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i4;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i4;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i4;
	volatile uint16_t reservred376[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r4;
	volatile uint16_t reservred377[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r4;
	volatile uint16_t reservred378[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r5_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r5_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r5_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r5_p0;
	volatile uint16_t reservred379[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r5_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r5_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r5_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r5_p0;
	volatile uint16_t reservred380[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r5_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r5_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r5_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r5_p0;
	volatile uint16_t reservred381[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r5;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r5;
	volatile uint16_t reservred382[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r5;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r5;
	volatile uint16_t reservred383;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r5;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r5;
	volatile uint16_t reservred384[53];
	union reg_trainingcntr dbyte3_trainingcntr_r5;
	volatile uint16_t reservred385[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i5;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i5;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i5;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i5;
	volatile uint16_t reservred386[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r5;
	volatile uint16_t reservred387[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r5;
	volatile uint16_t reservred388[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r6_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r6_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r6_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r6_p0;
	volatile uint16_t reservred389[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r6_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r6_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r6_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r6_p0;
	volatile uint16_t reservred390[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r6_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r6_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r6_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r6_p0;
	volatile uint16_t reservred391[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r6;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r6;
	volatile uint16_t reservred392[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r6;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r6;
	volatile uint16_t reservred393;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r6;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r6;
	volatile uint16_t reservred394[53];
	union reg_trainingcntr dbyte3_trainingcntr_r6;
	volatile uint16_t reservred395[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i6;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i6;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i6;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i6;
	volatile uint16_t reservred396[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r6;
	volatile uint16_t reservred397[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r6;
	volatile uint16_t reservred398[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r7_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r7_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r7_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r7_p0;
	volatile uint16_t reservred399[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r7_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r7_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r7_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r7_p0;
	volatile uint16_t reservred400[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r7_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r7_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r7_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r7_p0;
	volatile uint16_t reservred401[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r7;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r7;
	volatile uint16_t reservred402[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r7;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r7;
	volatile uint16_t reservred403;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r7;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r7;
	volatile uint16_t reservred404[53];
	union reg_trainingcntr dbyte3_trainingcntr_r7;
	volatile uint16_t reservred405[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i7;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i7;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i7;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i7;
	volatile uint16_t reservred406[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r7;
	volatile uint16_t reservred407[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r7;
	volatile uint16_t reservred408[45];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r8_p0;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r8_p0;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r8_p0;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r8_p0;
	volatile uint16_t reservred409[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r8_p0;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r8_p0;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r8_p0;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r8_p0;
	volatile uint16_t reservred410[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r8_p0;
	union reg_vrefdac1 dbyte3_vrefdac1_r8_p0;
	union reg_vrefdac2 dbyte3_vrefdac2_r8_p0;
	union reg_vrefdac3 dbyte3_vrefdac3_r8_p0;
	volatile uint16_t reservred411[2];
	union reg_rxdfe0fifochkerrval dbyte3_rxdfe0fifochkerrval_r8;
	union reg_rxdfe1fifochkerrval dbyte3_rxdfe1fifochkerrval_r8;
	volatile uint16_t reservred412[26];
	union reg_rxdfe0fifoinfo dbyte3_rxdfe0fifoinfo_r8;
	union reg_rxdfe1fifoinfo dbyte3_rxdfe1fifoinfo_r8;
	volatile uint16_t reservred413;
	union reg_rxdfe0fifocontents dbyte3_rxdfe0fifocontents_r8;
	union reg_rxdfe1fifocontents dbyte3_rxdfe1fifocontents_r8;
	volatile uint16_t reservred414[53];
	union reg_trainingcntr dbyte3_trainingcntr_r8;
	volatile uint16_t reservred415[10];
	union reg_dtsmlanectrl0 dbyte3_dtsmlanectrl0_i8;
	union reg_dtsmcmpcount dbyte3_dtsmcmpcount_i8;
	union reg_dtsmerrcount dbyte3_dtsmerrcount_i8;
	union reg_dtsmgoodcount dbyte3_dtsmgoodcount_i8;
	volatile uint16_t reservred416[5];
	union reg_trainingincdecdtsmen dbyte3_trainingincdecdtsmen_r8;
	volatile uint16_t reservred417[35];
	union reg_dlytestcntringoscdblcdldq dbyte3_dlytestcntringoscdblcdldq_r8;
	volatile uint16_t reservred418[1168];
	union reg_rxreplicalcdlstatus dbyte3_rxreplicalcdlstatus;
	union reg_rxreplicalcdlstatusx dbyte3_rxreplicalcdlstatus2;
	volatile uint16_t reservred419[1032843];
	union reg_dfimrl dbyte0_dfimrl_p1;
	union reg_enablewritelinkecc dbyte0_enablewritelinkecc_p1;
	volatile uint16_t reservred420;
	union reg_dxdficlkdis dbyte0_dxdficlkdis_p1;
	union reg_dxpclkdis dbyte0_dxpclkdis_p1;
	union reg_rxdigstrben dbyte0_rxdigstrben_p1;
	union reg_dxpipeen dbyte0_dxpipeen_p1;
	union reg_txdcamode dbyte0_txdcamode_p1;
	volatile uint16_t reservred421;
	union reg_rxdfemodecfg dbyte0_rxdfemodecfg_p1;
	volatile uint16_t reservred422;
	union reg_dxdigstrobemode dbyte0_dxdigstrobemode_p1;
	union reg_pptdqscntinvtrntg0 dbyte0_pptdqscntinvtrntg0_p1;
	union reg_pptdqscntinvtrntg1 dbyte0_pptdqscntinvtrntg1_p1;
	volatile uint16_t reservred423;
	union reg_rxreplicactl04 dbyte0_rxreplicactl04_p1;
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r0_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r0_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r0_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r0_p1;
	union reg_rxreplicarangeval dbyte0_rxreplicarangeval_p1;
	union reg_pptwck2dqocntinvtrntg0 dbyte0_pptwck2dqocntinvtrntg0_p1;
	union reg_pptwck2dqocntinvtrntg1 dbyte0_pptwck2dqocntinvtrntg1_p1;
	union reg_dbytereserved0 dbyte0_dbytereserved0_p1;
	union reg_dbytereserved1 dbyte0_dbytereserved1_p1;
	volatile uint16_t reservred424[7];
	union reg_rxendlytg0 dbyte0_rxendlytg0_p1;
	union reg_rxendlytg1 dbyte0_rxendlytg1_p1;
	volatile uint16_t reservred425[2];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r0_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r0_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r0_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r0_p1;
	union reg_txdqsdlytg0 dbyte0_txdqsdlytg0_p1;
	union reg_txdqsdlytg1 dbyte0_txdqsdlytg1_p1;
	union reg_txwckdlytg0 dbyte0_txwckdlytg0_p1;
	union reg_txwckdlytg1 dbyte0_txwckdlytg1_p1;
	volatile uint16_t reservred426[2];
	union reg_txslewdiff0 dbyte0_txslewdiff0_p1;
	union reg_txslewdiff1 dbyte0_txslewdiff1_p1;
	union reg_txmodectlse0 dbyte0_txmodectlse0_p1;
	volatile uint16_t reservred427[2];
	union reg_txslewse0 dbyte0_txslewse0_p1;
	volatile uint16_t reservred428;
	union reg_txmodectldiff0 dbyte0_txmodectldiff0_p1;
	union reg_txmodectldiff1 dbyte0_txmodectldiff1_p1;
	union reg_rxvrefctl dbyte0_rxvrefctl_p1;
	union reg_rxmodectlse0 dbyte0_rxmodectlse0_p1;
	union reg_rxmodectlrxreplica dbyte0_rxmodectlrxreplica_p1;
	union reg_rxmodectldiff0 dbyte0_rxmodectldiff0_p1;
	union reg_rxmodectldiff1 dbyte0_rxmodectldiff1_p1;
	union reg_rxgaincurradjdiff0 dbyte0_rxgaincurradjdiff0_p1;
	union reg_rxgaincurradjdiff1 dbyte0_rxgaincurradjdiff1_p1;
	union reg_rxgaincurradjrxreplica dbyte0_rxgaincurradjrxreplica_p1;
	volatile uint16_t reservred429;
	union reg_tximpedancese0 dbyte0_tximpedancese0_p1;
	volatile uint16_t reservred430;
	union reg_tximpedancediff0t dbyte0_tximpedancediff0t_p1;
	union reg_tximpedancediff0c dbyte0_tximpedancediff0c_p1;
	union reg_tximpedancediff1t dbyte0_tximpedancediff1t_p1;
	union reg_tximpedancediff1c dbyte0_tximpedancediff1c_p1;
	volatile uint16_t reservred431[2];
	union reg_odtimpedancese0 dbyte0_odtimpedancese0_p1;
	volatile uint16_t reservred432;
	union reg_odtimpedancediff0t dbyte0_odtimpedancediff0t_p1;
	union reg_odtimpedancediff0c dbyte0_odtimpedancediff0c_p1;
	union reg_odtimpedancediff1t dbyte0_odtimpedancediff1t_p1;
	union reg_odtimpedancediff1c dbyte0_odtimpedancediff1c_p1;
	union reg_vrefdac0 dbyte0_vrefdac0_r0_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r0_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r0_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r0_p1;
	volatile uint16_t reservred433[8];
	union reg_txdqsdcactrlttg0 dbyte0_txdqsdcactrlttg0_p1;
	union reg_txdqsdcactrlttg1 dbyte0_txdqsdcactrlttg1_p1;
	union reg_txdqsdcactrlctg0 dbyte0_txdqsdcactrlctg0_p1;
	union reg_txdqsdcactrlctg1 dbyte0_txdqsdcactrlctg1_p1;
	union reg_txwckdcactrlttg0 dbyte0_txwckdcactrlttg0_p1;
	union reg_txwckdcactrlttg1 dbyte0_txwckdcactrlttg1_p1;
	union reg_txwckdcactrlctg0 dbyte0_txwckdcactrlctg0_p1;
	union reg_txwckdcactrlctg1 dbyte0_txwckdcactrlctg1_p1;
	union reg_rxwckdcactrlttg0 dbyte0_rxwckdcactrlttg0_p1;
	union reg_rxwckdcactrlttg1 dbyte0_rxwckdcactrlttg1_p1;
	union reg_rxwckdcactrlctg0 dbyte0_rxwckdcactrlctg0_p1;
	union reg_rxwckdcactrlctg1 dbyte0_rxwckdcactrlctg1_p1;
	union reg_txdqdcactrltg0 dbyte0_txdqdcactrltg0_p1;
	union reg_txdqdcactrltg1 dbyte0_txdqdcactrltg1_p1;
	volatile uint16_t reservred434[61];
	union reg_rxtrainpattern8bitmode dbyte0_rxtrainpattern8bitmode_p1;
	volatile uint16_t reservred435[7];
	union reg_rxreplicactl01 dbyte0_rxreplicactl01_p1;
	union reg_rxreplicactl02 dbyte0_rxreplicactl02_p1;
	union reg_rxreplicactl03 dbyte0_rxreplicactl03_p1;
	volatile uint16_t reservred436[32];
	union reg_rxreplicapathphase0 dbyte0_rxreplicapathphase0_p1;
	union reg_rxreplicapathphase1 dbyte0_rxreplicapathphase1_p1;
	union reg_rxreplicapathphase2 dbyte0_rxreplicapathphase2_p1;
	union reg_rxreplicapathphase3 dbyte0_rxreplicapathphase3_p1;
	union reg_rxreplicapathphase4 dbyte0_rxreplicapathphase4_p1;
	volatile uint16_t reservred437[19];
	union reg_rxdiffsediff0 dbyte0_rxdiffsediff0_p1;
	union reg_rxdiffsevrefdacdiff0 dbyte0_rxdiffsevrefdacdiff0_p1;
	union reg_rxdiffsediff1 dbyte0_rxdiffsediff1_p1;
	union reg_rxdiffsevrefdacdiff1 dbyte0_rxdiffsevrefdacdiff1_p1;
	volatile uint16_t reservred438[36];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r1_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r1_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r1_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r1_p1;
	volatile uint16_t reservred439[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r1_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r1_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r1_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r1_p1;
	volatile uint16_t reservred440[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r1_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r1_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r1_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r1_p1;
	volatile uint16_t reservred441[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r2_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r2_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r2_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r2_p1;
	volatile uint16_t reservred442[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r2_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r2_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r2_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r2_p1;
	volatile uint16_t reservred443[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r2_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r2_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r2_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r2_p1;
	volatile uint16_t reservred444[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r3_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r3_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r3_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r3_p1;
	volatile uint16_t reservred445[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r3_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r3_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r3_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r3_p1;
	volatile uint16_t reservred446[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r3_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r3_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r3_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r3_p1;
	volatile uint16_t reservred447[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r4_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r4_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r4_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r4_p1;
	volatile uint16_t reservred448[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r4_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r4_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r4_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r4_p1;
	volatile uint16_t reservred449[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r4_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r4_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r4_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r4_p1;
	volatile uint16_t reservred450[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r5_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r5_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r5_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r5_p1;
	volatile uint16_t reservred451[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r5_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r5_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r5_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r5_p1;
	volatile uint16_t reservred452[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r5_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r5_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r5_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r5_p1;
	volatile uint16_t reservred453[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r6_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r6_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r6_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r6_p1;
	volatile uint16_t reservred454[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r6_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r6_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r6_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r6_p1;
	volatile uint16_t reservred455[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r6_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r6_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r6_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r6_p1;
	volatile uint16_t reservred456[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r7_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r7_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r7_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r7_p1;
	volatile uint16_t reservred457[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r7_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r7_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r7_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r7_p1;
	volatile uint16_t reservred458[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r7_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r7_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r7_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r7_p1;
	volatile uint16_t reservred459[190];
	union reg_rxclkt2uidlytg0 dbyte0_rxclkt2uidlytg0_r8_p1;
	union reg_rxclkt2uidlytg1 dbyte0_rxclkt2uidlytg1_r8_p1;
	union reg_rxclkc2uidlytg0 dbyte0_rxclkc2uidlytg0_r8_p1;
	union reg_rxclkc2uidlytg1 dbyte0_rxclkc2uidlytg1_r8_p1;
	volatile uint16_t reservred460[16];
	union reg_rxdigstrbdlytg0 dbyte0_rxdigstrbdlytg0_r8_p1;
	union reg_rxdigstrbdlytg1 dbyte0_rxdigstrbdlytg1_r8_p1;
	union reg_txdqdlytg0 dbyte0_txdqdlytg0_r8_p1;
	union reg_txdqdlytg1 dbyte0_txdqdlytg1_r8_p1;
	volatile uint16_t reservred461[38];
	union reg_vrefdac0 dbyte0_vrefdac0_r8_p1;
	union reg_vrefdac1 dbyte0_vrefdac1_r8_p1;
	union reg_vrefdac2 dbyte0_vrefdac2_r8_p1;
	union reg_vrefdac3 dbyte0_vrefdac3_r8_p1;
	volatile uint16_t reservred462[1966];
	union reg_dfimrl dbyte1_dfimrl_p1;
	union reg_enablewritelinkecc dbyte1_enablewritelinkecc_p1;
	volatile uint16_t reservred463;
	union reg_dxdficlkdis dbyte1_dxdficlkdis_p1;
	union reg_dxpclkdis dbyte1_dxpclkdis_p1;
	union reg_rxdigstrben dbyte1_rxdigstrben_p1;
	union reg_dxpipeen dbyte1_dxpipeen_p1;
	union reg_txdcamode dbyte1_txdcamode_p1;
	volatile uint16_t reservred464;
	union reg_rxdfemodecfg dbyte1_rxdfemodecfg_p1;
	volatile uint16_t reservred465;
	union reg_dxdigstrobemode dbyte1_dxdigstrobemode_p1;
	union reg_pptdqscntinvtrntg0 dbyte1_pptdqscntinvtrntg0_p1;
	union reg_pptdqscntinvtrntg1 dbyte1_pptdqscntinvtrntg1_p1;
	volatile uint16_t reservred466;
	union reg_rxreplicactl04 dbyte1_rxreplicactl04_p1;
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r0_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r0_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r0_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r0_p1;
	union reg_rxreplicarangeval dbyte1_rxreplicarangeval_p1;
	union reg_pptwck2dqocntinvtrntg0 dbyte1_pptwck2dqocntinvtrntg0_p1;
	union reg_pptwck2dqocntinvtrntg1 dbyte1_pptwck2dqocntinvtrntg1_p1;
	union reg_dbytereserved0 dbyte1_dbytereserved0_p1;
	union reg_dbytereserved1 dbyte1_dbytereserved1_p1;
	volatile uint16_t reservred467[7];
	union reg_rxendlytg0 dbyte1_rxendlytg0_p1;
	union reg_rxendlytg1 dbyte1_rxendlytg1_p1;
	volatile uint16_t reservred468[2];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r0_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r0_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r0_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r0_p1;
	union reg_txdqsdlytg0 dbyte1_txdqsdlytg0_p1;
	union reg_txdqsdlytg1 dbyte1_txdqsdlytg1_p1;
	union reg_txwckdlytg0 dbyte1_txwckdlytg0_p1;
	union reg_txwckdlytg1 dbyte1_txwckdlytg1_p1;
	volatile uint16_t reservred469[2];
	union reg_txslewdiff0 dbyte1_txslewdiff0_p1;
	union reg_txslewdiff1 dbyte1_txslewdiff1_p1;
	union reg_txmodectlse0 dbyte1_txmodectlse0_p1;
	volatile uint16_t reservred470[2];
	union reg_txslewse0 dbyte1_txslewse0_p1;
	volatile uint16_t reservred471;
	union reg_txmodectldiff0 dbyte1_txmodectldiff0_p1;
	union reg_txmodectldiff1 dbyte1_txmodectldiff1_p1;
	union reg_rxvrefctl dbyte1_rxvrefctl_p1;
	union reg_rxmodectlse0 dbyte1_rxmodectlse0_p1;
	union reg_rxmodectlrxreplica dbyte1_rxmodectlrxreplica_p1;
	union reg_rxmodectldiff0 dbyte1_rxmodectldiff0_p1;
	union reg_rxmodectldiff1 dbyte1_rxmodectldiff1_p1;
	union reg_rxgaincurradjdiff0 dbyte1_rxgaincurradjdiff0_p1;
	union reg_rxgaincurradjdiff1 dbyte1_rxgaincurradjdiff1_p1;
	union reg_rxgaincurradjrxreplica dbyte1_rxgaincurradjrxreplica_p1;
	volatile uint16_t reservred472;
	union reg_tximpedancese0 dbyte1_tximpedancese0_p1;
	volatile uint16_t reservred473;
	union reg_tximpedancediff0t dbyte1_tximpedancediff0t_p1;
	union reg_tximpedancediff0c dbyte1_tximpedancediff0c_p1;
	union reg_tximpedancediff1t dbyte1_tximpedancediff1t_p1;
	union reg_tximpedancediff1c dbyte1_tximpedancediff1c_p1;
	volatile uint16_t reservred474[2];
	union reg_odtimpedancese0 dbyte1_odtimpedancese0_p1;
	volatile uint16_t reservred475;
	union reg_odtimpedancediff0t dbyte1_odtimpedancediff0t_p1;
	union reg_odtimpedancediff0c dbyte1_odtimpedancediff0c_p1;
	union reg_odtimpedancediff1t dbyte1_odtimpedancediff1t_p1;
	union reg_odtimpedancediff1c dbyte1_odtimpedancediff1c_p1;
	union reg_vrefdac0 dbyte1_vrefdac0_r0_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r0_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r0_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r0_p1;
	volatile uint16_t reservred476[8];
	union reg_txdqsdcactrlttg0 dbyte1_txdqsdcactrlttg0_p1;
	union reg_txdqsdcactrlttg1 dbyte1_txdqsdcactrlttg1_p1;
	union reg_txdqsdcactrlctg0 dbyte1_txdqsdcactrlctg0_p1;
	union reg_txdqsdcactrlctg1 dbyte1_txdqsdcactrlctg1_p1;
	union reg_txwckdcactrlttg0 dbyte1_txwckdcactrlttg0_p1;
	union reg_txwckdcactrlttg1 dbyte1_txwckdcactrlttg1_p1;
	union reg_txwckdcactrlctg0 dbyte1_txwckdcactrlctg0_p1;
	union reg_txwckdcactrlctg1 dbyte1_txwckdcactrlctg1_p1;
	union reg_rxwckdcactrlttg0 dbyte1_rxwckdcactrlttg0_p1;
	union reg_rxwckdcactrlttg1 dbyte1_rxwckdcactrlttg1_p1;
	union reg_rxwckdcactrlctg0 dbyte1_rxwckdcactrlctg0_p1;
	union reg_rxwckdcactrlctg1 dbyte1_rxwckdcactrlctg1_p1;
	union reg_txdqdcactrltg0 dbyte1_txdqdcactrltg0_p1;
	union reg_txdqdcactrltg1 dbyte1_txdqdcactrltg1_p1;
	volatile uint16_t reservred477[61];
	union reg_rxtrainpattern8bitmode dbyte1_rxtrainpattern8bitmode_p1;
	volatile uint16_t reservred478[7];
	union reg_rxreplicactl01 dbyte1_rxreplicactl01_p1;
	union reg_rxreplicactl02 dbyte1_rxreplicactl02_p1;
	union reg_rxreplicactl03 dbyte1_rxreplicactl03_p1;
	volatile uint16_t reservred479[32];
	union reg_rxreplicapathphase0 dbyte1_rxreplicapathphase0_p1;
	union reg_rxreplicapathphase1 dbyte1_rxreplicapathphase1_p1;
	union reg_rxreplicapathphase2 dbyte1_rxreplicapathphase2_p1;
	union reg_rxreplicapathphase3 dbyte1_rxreplicapathphase3_p1;
	union reg_rxreplicapathphase4 dbyte1_rxreplicapathphase4_p1;
	volatile uint16_t reservred480[19];
	union reg_rxdiffsediff0 dbyte1_rxdiffsediff0_p1;
	union reg_rxdiffsevrefdacdiff0 dbyte1_rxdiffsevrefdacdiff0_p1;
	union reg_rxdiffsediff1 dbyte1_rxdiffsediff1_p1;
	union reg_rxdiffsevrefdacdiff1 dbyte1_rxdiffsevrefdacdiff1_p1;
	volatile uint16_t reservred481[36];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r1_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r1_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r1_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r1_p1;
	volatile uint16_t reservred482[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r1_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r1_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r1_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r1_p1;
	volatile uint16_t reservred483[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r1_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r1_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r1_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r1_p1;
	volatile uint16_t reservred484[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r2_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r2_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r2_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r2_p1;
	volatile uint16_t reservred485[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r2_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r2_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r2_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r2_p1;
	volatile uint16_t reservred486[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r2_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r2_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r2_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r2_p1;
	volatile uint16_t reservred487[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r3_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r3_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r3_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r3_p1;
	volatile uint16_t reservred488[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r3_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r3_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r3_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r3_p1;
	volatile uint16_t reservred489[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r3_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r3_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r3_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r3_p1;
	volatile uint16_t reservred490[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r4_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r4_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r4_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r4_p1;
	volatile uint16_t reservred491[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r4_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r4_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r4_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r4_p1;
	volatile uint16_t reservred492[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r4_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r4_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r4_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r4_p1;
	volatile uint16_t reservred493[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r5_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r5_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r5_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r5_p1;
	volatile uint16_t reservred494[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r5_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r5_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r5_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r5_p1;
	volatile uint16_t reservred495[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r5_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r5_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r5_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r5_p1;
	volatile uint16_t reservred496[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r6_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r6_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r6_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r6_p1;
	volatile uint16_t reservred497[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r6_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r6_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r6_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r6_p1;
	volatile uint16_t reservred498[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r6_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r6_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r6_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r6_p1;
	volatile uint16_t reservred499[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r7_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r7_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r7_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r7_p1;
	volatile uint16_t reservred500[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r7_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r7_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r7_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r7_p1;
	volatile uint16_t reservred501[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r7_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r7_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r7_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r7_p1;
	volatile uint16_t reservred502[190];
	union reg_rxclkt2uidlytg0 dbyte1_rxclkt2uidlytg0_r8_p1;
	union reg_rxclkt2uidlytg1 dbyte1_rxclkt2uidlytg1_r8_p1;
	union reg_rxclkc2uidlytg0 dbyte1_rxclkc2uidlytg0_r8_p1;
	union reg_rxclkc2uidlytg1 dbyte1_rxclkc2uidlytg1_r8_p1;
	volatile uint16_t reservred503[16];
	union reg_rxdigstrbdlytg0 dbyte1_rxdigstrbdlytg0_r8_p1;
	union reg_rxdigstrbdlytg1 dbyte1_rxdigstrbdlytg1_r8_p1;
	union reg_txdqdlytg0 dbyte1_txdqdlytg0_r8_p1;
	union reg_txdqdlytg1 dbyte1_txdqdlytg1_r8_p1;
	volatile uint16_t reservred504[38];
	union reg_vrefdac0 dbyte1_vrefdac0_r8_p1;
	union reg_vrefdac1 dbyte1_vrefdac1_r8_p1;
	union reg_vrefdac2 dbyte1_vrefdac2_r8_p1;
	union reg_vrefdac3 dbyte1_vrefdac3_r8_p1;
	volatile uint16_t reservred505[1966];
	union reg_dfimrl dbyte2_dfimrl_p1;
	union reg_enablewritelinkecc dbyte2_enablewritelinkecc_p1;
	volatile uint16_t reservred506;
	union reg_dxdficlkdis dbyte2_dxdficlkdis_p1;
	union reg_dxpclkdis dbyte2_dxpclkdis_p1;
	union reg_rxdigstrben dbyte2_rxdigstrben_p1;
	union reg_dxpipeen dbyte2_dxpipeen_p1;
	union reg_txdcamode dbyte2_txdcamode_p1;
	volatile uint16_t reservred507;
	union reg_rxdfemodecfg dbyte2_rxdfemodecfg_p1;
	volatile uint16_t reservred508;
	union reg_dxdigstrobemode dbyte2_dxdigstrobemode_p1;
	union reg_pptdqscntinvtrntg0 dbyte2_pptdqscntinvtrntg0_p1;
	union reg_pptdqscntinvtrntg1 dbyte2_pptdqscntinvtrntg1_p1;
	volatile uint16_t reservred509;
	union reg_rxreplicactl04 dbyte2_rxreplicactl04_p1;
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r0_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r0_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r0_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r0_p1;
	union reg_rxreplicarangeval dbyte2_rxreplicarangeval_p1;
	union reg_pptwck2dqocntinvtrntg0 dbyte2_pptwck2dqocntinvtrntg0_p1;
	union reg_pptwck2dqocntinvtrntg1 dbyte2_pptwck2dqocntinvtrntg1_p1;
	union reg_dbytereserved0 dbyte2_dbytereserved0_p1;
	union reg_dbytereserved1 dbyte2_dbytereserved1_p1;
	volatile uint16_t reservred510[7];
	union reg_rxendlytg0 dbyte2_rxendlytg0_p1;
	union reg_rxendlytg1 dbyte2_rxendlytg1_p1;
	volatile uint16_t reservred511[2];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r0_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r0_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r0_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r0_p1;
	union reg_txdqsdlytg0 dbyte2_txdqsdlytg0_p1;
	union reg_txdqsdlytg1 dbyte2_txdqsdlytg1_p1;
	union reg_txwckdlytg0 dbyte2_txwckdlytg0_p1;
	union reg_txwckdlytg1 dbyte2_txwckdlytg1_p1;
	volatile uint16_t reservred512[2];
	union reg_txslewdiff0 dbyte2_txslewdiff0_p1;
	union reg_txslewdiff1 dbyte2_txslewdiff1_p1;
	union reg_txmodectlse0 dbyte2_txmodectlse0_p1;
	volatile uint16_t reservred513[2];
	union reg_txslewse0 dbyte2_txslewse0_p1;
	volatile uint16_t reservred514;
	union reg_txmodectldiff0 dbyte2_txmodectldiff0_p1;
	union reg_txmodectldiff1 dbyte2_txmodectldiff1_p1;
	union reg_rxvrefctl dbyte2_rxvrefctl_p1;
	union reg_rxmodectlse0 dbyte2_rxmodectlse0_p1;
	union reg_rxmodectlrxreplica dbyte2_rxmodectlrxreplica_p1;
	union reg_rxmodectldiff0 dbyte2_rxmodectldiff0_p1;
	union reg_rxmodectldiff1 dbyte2_rxmodectldiff1_p1;
	union reg_rxgaincurradjdiff0 dbyte2_rxgaincurradjdiff0_p1;
	union reg_rxgaincurradjdiff1 dbyte2_rxgaincurradjdiff1_p1;
	union reg_rxgaincurradjrxreplica dbyte2_rxgaincurradjrxreplica_p1;
	volatile uint16_t reservred515;
	union reg_tximpedancese0 dbyte2_tximpedancese0_p1;
	volatile uint16_t reservred516;
	union reg_tximpedancediff0t dbyte2_tximpedancediff0t_p1;
	union reg_tximpedancediff0c dbyte2_tximpedancediff0c_p1;
	union reg_tximpedancediff1t dbyte2_tximpedancediff1t_p1;
	union reg_tximpedancediff1c dbyte2_tximpedancediff1c_p1;
	volatile uint16_t reservred517[2];
	union reg_odtimpedancese0 dbyte2_odtimpedancese0_p1;
	volatile uint16_t reservred518;
	union reg_odtimpedancediff0t dbyte2_odtimpedancediff0t_p1;
	union reg_odtimpedancediff0c dbyte2_odtimpedancediff0c_p1;
	union reg_odtimpedancediff1t dbyte2_odtimpedancediff1t_p1;
	union reg_odtimpedancediff1c dbyte2_odtimpedancediff1c_p1;
	union reg_vrefdac0 dbyte2_vrefdac0_r0_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r0_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r0_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r0_p1;
	volatile uint16_t reservred519[8];
	union reg_txdqsdcactrlttg0 dbyte2_txdqsdcactrlttg0_p1;
	union reg_txdqsdcactrlttg1 dbyte2_txdqsdcactrlttg1_p1;
	union reg_txdqsdcactrlctg0 dbyte2_txdqsdcactrlctg0_p1;
	union reg_txdqsdcactrlctg1 dbyte2_txdqsdcactrlctg1_p1;
	union reg_txwckdcactrlttg0 dbyte2_txwckdcactrlttg0_p1;
	union reg_txwckdcactrlttg1 dbyte2_txwckdcactrlttg1_p1;
	union reg_txwckdcactrlctg0 dbyte2_txwckdcactrlctg0_p1;
	union reg_txwckdcactrlctg1 dbyte2_txwckdcactrlctg1_p1;
	union reg_rxwckdcactrlttg0 dbyte2_rxwckdcactrlttg0_p1;
	union reg_rxwckdcactrlttg1 dbyte2_rxwckdcactrlttg1_p1;
	union reg_rxwckdcactrlctg0 dbyte2_rxwckdcactrlctg0_p1;
	union reg_rxwckdcactrlctg1 dbyte2_rxwckdcactrlctg1_p1;
	union reg_txdqdcactrltg0 dbyte2_txdqdcactrltg0_p1;
	union reg_txdqdcactrltg1 dbyte2_txdqdcactrltg1_p1;
	volatile uint16_t reservred520[61];
	union reg_rxtrainpattern8bitmode dbyte2_rxtrainpattern8bitmode_p1;
	volatile uint16_t reservred521[7];
	union reg_rxreplicactl01 dbyte2_rxreplicactl01_p1;
	union reg_rxreplicactl02 dbyte2_rxreplicactl02_p1;
	union reg_rxreplicactl03 dbyte2_rxreplicactl03_p1;
	volatile uint16_t reservred522[32];
	union reg_rxreplicapathphase0 dbyte2_rxreplicapathphase0_p1;
	union reg_rxreplicapathphase1 dbyte2_rxreplicapathphase1_p1;
	union reg_rxreplicapathphase2 dbyte2_rxreplicapathphase2_p1;
	union reg_rxreplicapathphase3 dbyte2_rxreplicapathphase3_p1;
	union reg_rxreplicapathphase4 dbyte2_rxreplicapathphase4_p1;
	volatile uint16_t reservred523[19];
	union reg_rxdiffsediff0 dbyte2_rxdiffsediff0_p1;
	union reg_rxdiffsevrefdacdiff0 dbyte2_rxdiffsevrefdacdiff0_p1;
	union reg_rxdiffsediff1 dbyte2_rxdiffsediff1_p1;
	union reg_rxdiffsevrefdacdiff1 dbyte2_rxdiffsevrefdacdiff1_p1;
	volatile uint16_t reservred524[36];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r1_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r1_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r1_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r1_p1;
	volatile uint16_t reservred525[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r1_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r1_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r1_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r1_p1;
	volatile uint16_t reservred526[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r1_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r1_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r1_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r1_p1;
	volatile uint16_t reservred527[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r2_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r2_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r2_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r2_p1;
	volatile uint16_t reservred528[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r2_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r2_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r2_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r2_p1;
	volatile uint16_t reservred529[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r2_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r2_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r2_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r2_p1;
	volatile uint16_t reservred530[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r3_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r3_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r3_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r3_p1;
	volatile uint16_t reservred531[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r3_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r3_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r3_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r3_p1;
	volatile uint16_t reservred532[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r3_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r3_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r3_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r3_p1;
	volatile uint16_t reservred533[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r4_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r4_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r4_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r4_p1;
	volatile uint16_t reservred534[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r4_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r4_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r4_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r4_p1;
	volatile uint16_t reservred535[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r4_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r4_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r4_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r4_p1;
	volatile uint16_t reservred536[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r5_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r5_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r5_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r5_p1;
	volatile uint16_t reservred537[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r5_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r5_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r5_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r5_p1;
	volatile uint16_t reservred538[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r5_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r5_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r5_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r5_p1;
	volatile uint16_t reservred539[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r6_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r6_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r6_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r6_p1;
	volatile uint16_t reservred540[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r6_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r6_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r6_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r6_p1;
	volatile uint16_t reservred541[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r6_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r6_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r6_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r6_p1;
	volatile uint16_t reservred542[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r7_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r7_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r7_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r7_p1;
	volatile uint16_t reservred543[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r7_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r7_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r7_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r7_p1;
	volatile uint16_t reservred544[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r7_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r7_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r7_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r7_p1;
	volatile uint16_t reservred545[190];
	union reg_rxclkt2uidlytg0 dbyte2_rxclkt2uidlytg0_r8_p1;
	union reg_rxclkt2uidlytg1 dbyte2_rxclkt2uidlytg1_r8_p1;
	union reg_rxclkc2uidlytg0 dbyte2_rxclkc2uidlytg0_r8_p1;
	union reg_rxclkc2uidlytg1 dbyte2_rxclkc2uidlytg1_r8_p1;
	volatile uint16_t reservred546[16];
	union reg_rxdigstrbdlytg0 dbyte2_rxdigstrbdlytg0_r8_p1;
	union reg_rxdigstrbdlytg1 dbyte2_rxdigstrbdlytg1_r8_p1;
	union reg_txdqdlytg0 dbyte2_txdqdlytg0_r8_p1;
	union reg_txdqdlytg1 dbyte2_txdqdlytg1_r8_p1;
	volatile uint16_t reservred547[38];
	union reg_vrefdac0 dbyte2_vrefdac0_r8_p1;
	union reg_vrefdac1 dbyte2_vrefdac1_r8_p1;
	union reg_vrefdac2 dbyte2_vrefdac2_r8_p1;
	union reg_vrefdac3 dbyte2_vrefdac3_r8_p1;
	volatile uint16_t reservred548[1966];
	union reg_dfimrl dbyte3_dfimrl_p1;
	union reg_enablewritelinkecc dbyte3_enablewritelinkecc_p1;
	volatile uint16_t reservred549;
	union reg_dxdficlkdis dbyte3_dxdficlkdis_p1;
	union reg_dxpclkdis dbyte3_dxpclkdis_p1;
	union reg_rxdigstrben dbyte3_rxdigstrben_p1;
	union reg_dxpipeen dbyte3_dxpipeen_p1;
	union reg_txdcamode dbyte3_txdcamode_p1;
	volatile uint16_t reservred550;
	union reg_rxdfemodecfg dbyte3_rxdfemodecfg_p1;
	volatile uint16_t reservred551;
	union reg_dxdigstrobemode dbyte3_dxdigstrobemode_p1;
	union reg_pptdqscntinvtrntg0 dbyte3_pptdqscntinvtrntg0_p1;
	union reg_pptdqscntinvtrntg1 dbyte3_pptdqscntinvtrntg1_p1;
	volatile uint16_t reservred552;
	union reg_rxreplicactl04 dbyte3_rxreplicactl04_p1;
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r0_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r0_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r0_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r0_p1;
	union reg_rxreplicarangeval dbyte3_rxreplicarangeval_p1;
	union reg_pptwck2dqocntinvtrntg0 dbyte3_pptwck2dqocntinvtrntg0_p1;
	union reg_pptwck2dqocntinvtrntg1 dbyte3_pptwck2dqocntinvtrntg1_p1;
	union reg_dbytereserved0 dbyte3_dbytereserved0_p1;
	union reg_dbytereserved1 dbyte3_dbytereserved1_p1;
	volatile uint16_t reservred553[7];
	union reg_rxendlytg0 dbyte3_rxendlytg0_p1;
	union reg_rxendlytg1 dbyte3_rxendlytg1_p1;
	volatile uint16_t reservred554[2];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r0_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r0_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r0_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r0_p1;
	union reg_txdqsdlytg0 dbyte3_txdqsdlytg0_p1;
	union reg_txdqsdlytg1 dbyte3_txdqsdlytg1_p1;
	union reg_txwckdlytg0 dbyte3_txwckdlytg0_p1;
	union reg_txwckdlytg1 dbyte3_txwckdlytg1_p1;
	volatile uint16_t reservred555[2];
	union reg_txslewdiff0 dbyte3_txslewdiff0_p1;
	union reg_txslewdiff1 dbyte3_txslewdiff1_p1;
	union reg_txmodectlse0 dbyte3_txmodectlse0_p1;
	volatile uint16_t reservred556[2];
	union reg_txslewse0 dbyte3_txslewse0_p1;
	volatile uint16_t reservred557;
	union reg_txmodectldiff0 dbyte3_txmodectldiff0_p1;
	union reg_txmodectldiff1 dbyte3_txmodectldiff1_p1;
	union reg_rxvrefctl dbyte3_rxvrefctl_p1;
	union reg_rxmodectlse0 dbyte3_rxmodectlse0_p1;
	union reg_rxmodectlrxreplica dbyte3_rxmodectlrxreplica_p1;
	union reg_rxmodectldiff0 dbyte3_rxmodectldiff0_p1;
	union reg_rxmodectldiff1 dbyte3_rxmodectldiff1_p1;
	union reg_rxgaincurradjdiff0 dbyte3_rxgaincurradjdiff0_p1;
	union reg_rxgaincurradjdiff1 dbyte3_rxgaincurradjdiff1_p1;
	union reg_rxgaincurradjrxreplica dbyte3_rxgaincurradjrxreplica_p1;
	volatile uint16_t reservred558;
	union reg_tximpedancese0 dbyte3_tximpedancese0_p1;
	volatile uint16_t reservred559;
	union reg_tximpedancediff0t dbyte3_tximpedancediff0t_p1;
	union reg_tximpedancediff0c dbyte3_tximpedancediff0c_p1;
	union reg_tximpedancediff1t dbyte3_tximpedancediff1t_p1;
	union reg_tximpedancediff1c dbyte3_tximpedancediff1c_p1;
	volatile uint16_t reservred560[2];
	union reg_odtimpedancese0 dbyte3_odtimpedancese0_p1;
	volatile uint16_t reservred561;
	union reg_odtimpedancediff0t dbyte3_odtimpedancediff0t_p1;
	union reg_odtimpedancediff0c dbyte3_odtimpedancediff0c_p1;
	union reg_odtimpedancediff1t dbyte3_odtimpedancediff1t_p1;
	union reg_odtimpedancediff1c dbyte3_odtimpedancediff1c_p1;
	union reg_vrefdac0 dbyte3_vrefdac0_r0_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r0_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r0_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r0_p1;
	volatile uint16_t reservred562[8];
	union reg_txdqsdcactrlttg0 dbyte3_txdqsdcactrlttg0_p1;
	union reg_txdqsdcactrlttg1 dbyte3_txdqsdcactrlttg1_p1;
	union reg_txdqsdcactrlctg0 dbyte3_txdqsdcactrlctg0_p1;
	union reg_txdqsdcactrlctg1 dbyte3_txdqsdcactrlctg1_p1;
	union reg_txwckdcactrlttg0 dbyte3_txwckdcactrlttg0_p1;
	union reg_txwckdcactrlttg1 dbyte3_txwckdcactrlttg1_p1;
	union reg_txwckdcactrlctg0 dbyte3_txwckdcactrlctg0_p1;
	union reg_txwckdcactrlctg1 dbyte3_txwckdcactrlctg1_p1;
	union reg_rxwckdcactrlttg0 dbyte3_rxwckdcactrlttg0_p1;
	union reg_rxwckdcactrlttg1 dbyte3_rxwckdcactrlttg1_p1;
	union reg_rxwckdcactrlctg0 dbyte3_rxwckdcactrlctg0_p1;
	union reg_rxwckdcactrlctg1 dbyte3_rxwckdcactrlctg1_p1;
	union reg_txdqdcactrltg0 dbyte3_txdqdcactrltg0_p1;
	union reg_txdqdcactrltg1 dbyte3_txdqdcactrltg1_p1;
	volatile uint16_t reservred563[61];
	union reg_rxtrainpattern8bitmode dbyte3_rxtrainpattern8bitmode_p1;
	volatile uint16_t reservred564[7];
	union reg_rxreplicactl01 dbyte3_rxreplicactl01_p1;
	union reg_rxreplicactl02 dbyte3_rxreplicactl02_p1;
	union reg_rxreplicactl03 dbyte3_rxreplicactl03_p1;
	volatile uint16_t reservred565[32];
	union reg_rxreplicapathphase0 dbyte3_rxreplicapathphase0_p1;
	union reg_rxreplicapathphase1 dbyte3_rxreplicapathphase1_p1;
	union reg_rxreplicapathphase2 dbyte3_rxreplicapathphase2_p1;
	union reg_rxreplicapathphase3 dbyte3_rxreplicapathphase3_p1;
	union reg_rxreplicapathphase4 dbyte3_rxreplicapathphase4_p1;
	volatile uint16_t reservred566[19];
	union reg_rxdiffsediff0 dbyte3_rxdiffsediff0_p1;
	union reg_rxdiffsevrefdacdiff0 dbyte3_rxdiffsevrefdacdiff0_p1;
	union reg_rxdiffsediff1 dbyte3_rxdiffsediff1_p1;
	union reg_rxdiffsevrefdacdiff1 dbyte3_rxdiffsevrefdacdiff1_p1;
	volatile uint16_t reservred567[36];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r1_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r1_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r1_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r1_p1;
	volatile uint16_t reservred568[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r1_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r1_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r1_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r1_p1;
	volatile uint16_t reservred569[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r1_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r1_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r1_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r1_p1;
	volatile uint16_t reservred570[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r2_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r2_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r2_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r2_p1;
	volatile uint16_t reservred571[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r2_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r2_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r2_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r2_p1;
	volatile uint16_t reservred572[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r2_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r2_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r2_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r2_p1;
	volatile uint16_t reservred573[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r3_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r3_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r3_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r3_p1;
	volatile uint16_t reservred574[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r3_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r3_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r3_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r3_p1;
	volatile uint16_t reservred575[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r3_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r3_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r3_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r3_p1;
	volatile uint16_t reservred576[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r4_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r4_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r4_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r4_p1;
	volatile uint16_t reservred577[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r4_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r4_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r4_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r4_p1;
	volatile uint16_t reservred578[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r4_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r4_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r4_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r4_p1;
	volatile uint16_t reservred579[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r5_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r5_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r5_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r5_p1;
	volatile uint16_t reservred580[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r5_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r5_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r5_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r5_p1;
	volatile uint16_t reservred581[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r5_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r5_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r5_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r5_p1;
	volatile uint16_t reservred582[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r6_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r6_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r6_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r6_p1;
	volatile uint16_t reservred583[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r6_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r6_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r6_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r6_p1;
	volatile uint16_t reservred584[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r6_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r6_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r6_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r6_p1;
	volatile uint16_t reservred585[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r7_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r7_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r7_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r7_p1;
	volatile uint16_t reservred586[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r7_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r7_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r7_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r7_p1;
	volatile uint16_t reservred587[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r7_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r7_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r7_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r7_p1;
	volatile uint16_t reservred588[190];
	union reg_rxclkt2uidlytg0 dbyte3_rxclkt2uidlytg0_r8_p1;
	union reg_rxclkt2uidlytg1 dbyte3_rxclkt2uidlytg1_r8_p1;
	union reg_rxclkc2uidlytg0 dbyte3_rxclkc2uidlytg0_r8_p1;
	union reg_rxclkc2uidlytg1 dbyte3_rxclkc2uidlytg1_r8_p1;
	volatile uint16_t reservred589[16];
	union reg_rxdigstrbdlytg0 dbyte3_rxdigstrbdlytg0_r8_p1;
	union reg_rxdigstrbdlytg1 dbyte3_rxdigstrbdlytg1_r8_p1;
	union reg_txdqdlytg0 dbyte3_txdqdlytg0_r8_p1;
	union reg_txdqdlytg1 dbyte3_txdqdlytg1_r8_p1;
	volatile uint16_t reservred590[38];
	union reg_vrefdac0 dbyte3_vrefdac0_r8_p1;
	union reg_vrefdac1 dbyte3_vrefdac1_r8_p1;
	union reg_vrefdac2 dbyte3_vrefdac2_r8_p1;
	union reg_vrefdac3 dbyte3_vrefdac3_r8_p1;
};

/**
 * DWC_DDRPHYA_MASTERj_Pk Registers struct, direct mapping to hardware address.
 * so can operate MASTER register by struct pointer
 */
struct reg_master_top {
	union reg_dfifreqratio dfifreqratio_p0;
	union reg_pclkdivratio pclkdivratio_p0;
	union reg_pclkptrinitval pclkptrinitval_p0;
	union reg_cmdfifowrmodemaster cmdfifowrmodemaster_p0;
	union reg_zcalclkinfo zcalclkinfo_p0;
	volatile uint16_t reservred0;
	union reg_lcdldbgcntl3 lcdldbgcntl3_p0;
	union reg_dqspreamblecontrol dqspreamblecontrol_p0;
	union reg_dmipinpresent dmipinpresent_p0;
	union reg_ckdisval ckdisval_p0;
	union reg_acdlllockparam acdlllockparam_p0;
	volatile uint16_t reservred1;
	union reg_acpipeen acpipeen_p0;
	union reg_hwtmrl hwtmrl_p0;
	union reg_dfictrlmsgcode dfictrlmsgcode;
	volatile uint16_t reservred2;
	union reg_ppttrainsetup ppttrainsetup_p0;
	union reg_ppttrainsetup2 ppttrainsetup2_p0;
	union reg_dllgainctl dllgainctl_p0;
	union reg_dbyterxdqsmodecntrl dbyterxdqsmodecntrl_p0;
	union reg_trackingmodecntrl trackingmodecntrl_p0;
	union reg_singleendedmode singleendedmode_p0;
	union reg_rxstandbyextnd rxstandbyextnd_p0;
	union reg_dxdlllockparam dxdlllockparam_p0;
	union reg_dfictrlrxfiforst dfictrlrxfiforst;
	volatile uint16_t reservred3;
	union reg_mtestmuxsel mtestmuxsel;
	// union reg_inhibittxrdptrinit inhibittxrdptrinit_p0;
	volatile uint16_t reservred4[5];
	union reg_acsmrunctrl acsmrunctrl;
	union reg_acsmdone acsmdone;
	union reg_acsmstartaddr acsmstartaddr_p0;
	union reg_acsmstopaddr acsmstopaddr_p0;
	union reg_acsmlastaddr acsmlastaddr;
	union reg_acsmalgaincval acsmalgaincval;
	union reg_acsmaddressmask acsmaddressmask;
	union reg_acsmouterlooprepeatcnt acsmouterlooprepeatcnt;
	union reg_acsmckecontrol acsmckecontrol;
	union reg_acsmckestatus acsmckestatus;
	union reg_acsmwckencontrol acsmwckencontrol;
	union reg_acsmwckenstatus acsmwckenstatus;
	union reg_acsmrxenpulse acsmrxenpulse_p0;
	union reg_acsmrxvalpulse acsmrxvalpulse_p0;
	union reg_acsmtxenpulse acsmtxenpulse_p0;
	union reg_acsmwrcspulse acsmwrcspulse_p0;
	union reg_acsmrdcspulse acsmrdcspulse_p0;
	union reg_acsminfiniteolrc acsminfiniteolrc;
	union reg_acsmdefaultaddr acsmdefaultaddr;
	union reg_acsmdefaultcs acsmdefaultcs;
	union reg_acsmstaticctrl acsmstaticctrl;
	union reg_acsmwckwritestaticlopulse acsmwckwritestaticlopulse_p0;
	union reg_acsmwckwritestatichipulse acsmwckwritestatichipulse_p0;
	union reg_acsmwckwritetogglepulse acsmwckwritetogglepulse_p0;
	union reg_acsmwckwritefasttogglepulse acsmwckwritefasttogglepulse_p0;
	union reg_acsmwckreadstaticlopulse acsmwckreadstaticlopulse_p0;
	union reg_acsmwckreadstatichipulse acsmwckreadstatichipulse_p0;
	union reg_acsmwckreadtogglepulse acsmwckreadtogglepulse_p0;
	union reg_acsmwckreadfasttogglepulse acsmwckreadfasttogglepulse_p0;
	union reg_acsmwckfreqswstaticlopulse acsmwckfreqswstaticlopulse_p0;
	union reg_acsmwckfreqswstatichipulse acsmwckfreqswstatichipulse_p0;
	union reg_acsmwckfreqswtogglepulse acsmwckfreqswtogglepulse_p0;
	union reg_acsmwckfreqswfasttogglepulse acsmwckfreqswfasttogglepulse_p0;
	union reg_acsmwckfreerunmode acsmwckfreerunmode_p0;
	union reg_acsmlowspeedclockenable acsmlowspeedclockenable;
	union reg_masterreserved masterreserved_p0;
	union reg_acsmlowspeedclockdelay acsmlowspeedclockdelay;
	union reg_acsmrptcntoverride acsmrptcntoverride_p0;
	union reg_acsmrptcntdbl acsmrptcntdbl_p0;
	union reg_acsmparitystatus acsmparitystatus;
	volatile uint16_t reservred5;
	union reg_pllctrl3 pllctrl3;
	union reg_pllctrl1 pllctrl1_p0;
	union reg_pllctrl4 pllctrl4_p0;
	union reg_pllctrl5 pllctrl5_p0;
	union reg_pllctrl6 pllctrl6_p0;
	union reg_plldacvalin plldacvalin_p0;
	volatile uint16_t reservred6;
	union reg_atestmode atestmode;
	union reg_dfimode dfimode;
	union reg_mtestpgminfo mtestpgminfo;
	volatile uint16_t reservred7;
	union reg_pmienable pmienable;
	union reg_phytid phytid;
	volatile uint16_t reservred8;
	union reg_wrlevbits wrlevbits;
	volatile uint16_t reservred9;
	union reg_dbyterxentrain dbyterxentrain;
	union reg_dfi0status dfi0status;
	union reg_dfi1status dfi1status;
	volatile uint16_t reservred10[4];
	union reg_memresetl memresetl;
	union reg_clrpormemreset clrpormemreset;
	volatile uint16_t reservred11[12];
	union reg_pubmode pubmode;
	volatile uint16_t reservred12[2];
	union reg_dlltrainparam dlltrainparam;
	union reg_hwtlpcsena hwtlpcsena;
	union reg_hwtlpcsenb hwtlpcsenb;
	union reg_hwtlpcsenbypass hwtlpcsenbypass;
	volatile uint16_t reservred13[2];
	union reg_hwtctrl hwtctrl;
	union reg_dllcontrol dllcontrol;
	union reg_pulsedllupdatephase pulsedllupdatephase;
	union reg_hwtcontrolovr hwtcontrolovr;
	volatile uint16_t reservred14[3];
	union reg_hwtcontrolval hwtcontrolval;
	volatile uint16_t reservred15[5];
	union reg_lcdlcalphase lcdlcalphase;
	union reg_lcdlcalctrl lcdlcalctrl;
	volatile uint16_t reservred16[2];
	union reg_pllupllprogx pllupllprog0;
	union reg_pllupllprogx pllupllprog1;
	union reg_pllupllprogx pllupllprog2;
	union reg_pstate pstate;
	union reg_pllupllprogx pllupllprog3;
	volatile uint16_t reservred17[3];
	union reg_porcontrol porcontrol;
	union reg_pormemreset pormemreset;
	volatile uint16_t reservred18[14];
	union reg_rxfifoinit rxfifoinit;
	union reg_forceclkdisable forceclkdisable;
	union reg_clockingctrl clockingctrl;
	union reg_forceinternalupdate forceinternalupdate;
	union reg_phyconfig phyconfig;
	union reg_lp5mode lp5mode;
	union reg_forceclkgaterenables forceclkgaterenables;
	union reg_snoopcntrl snoopcntrl;
	union reg_acsmparityinvert acsmparityinvert;
	volatile uint16_t reservred19;
	union reg_asyncdtotxmode asyncdtotxmode;
	union reg_asyncdtotxen asyncdtotxen;
	union reg_asyncdtotxdata asyncdtotxdata;
	volatile uint16_t reservred20[8];
	union reg_masupdgoodctr masupdgoodctr;
	union reg_phyupd0goodctr phyupd0goodctr;
	union reg_phyupd1goodctr phyupd1goodctr;
	union reg_ctlupd0goodctr ctlupd0goodctr;
	union reg_ctlupd1goodctr ctlupd1goodctr;
	union reg_masupdfailctr masupdfailctr;
	union reg_phyupd0failctr phyupd0failctr;
	union reg_phyupd1failctr phyupd1failctr;
	union reg_phyperfctrenable phyperfctrenable;
	volatile uint16_t reservred21[2];
	union reg_ppgcfltcfgx ppgcfltcfg0;
	union reg_ppgcfltcfgx ppgcfltcfg1;
	union reg_ppgcfltcfgx ppgcfltcfg2;
	union reg_pllpwrdn pllpwrdn;
	volatile uint16_t reservred22[2];
	union reg_pllctrl0 pllctrl0;
	volatile uint16_t reservred23;
	union reg_plltst plltst;
	union reg_plllockstatus plllockstatus;
	volatile uint16_t reservred24[3];
	union reg_pllendofcal pllendofcal;
	union reg_pllstandbyeff pllstandbyeff;
	union reg_plldacvalout plldacvalout;
	union reg_dlytestseq dlytestseq;
	union reg_dlytestringselx dlytestringsel1;
	union reg_dlytestringselx dlytestringsel2;
	union reg_dlytestcntdficlkiv dlytestcntdficlkiv;
	union reg_dlytestcntdficlk dlytestcntdficlk;
	union reg_plllockedstatus plllockedstatus;
	union reg_plllockedcontrol plllockedcontrol;
	union reg_plllockedhictr plllockedhictr;
	union reg_plllockedtransctr plllockedtransctr;
	volatile uint16_t reservred25[7];
	union reg_pllstandby pllstandby;
	union reg_pllbypassmode pllbypassmode;
	union reg_pllstartlock pllstartlock;
	union reg_lcdldbgcntl lcdldbgcntl;
	volatile uint16_t reservred26;
	union reg_lcdldbgcntl2 lcdldbgcntl2;
	volatile uint16_t reservred27[7];
	union reg_custphyrev custphyrev;
	union reg_phyrev phyrev;
	union reg_fspstate fspstate;
	union reg_fspskiplist fspskiplist;
	union reg_fspskiplist fspskiplist1;
	union reg_fspskiplist fspskiplist2;
	volatile uint16_t reservred28[5];
	union reg_txrdptrinit txrdptrinit;
	union reg_dfiinitcomplete dfiinitcomplete;
	volatile uint16_t reservred29;
	union reg_rxfifochecks rxfifochecks;
	volatile uint16_t reservred30[31];
	union reg_phyinterruptenable phyinterruptenable;
	union reg_phyinterruptfwcontrol phyinterruptfwcontrol;
	union reg_phyinterruptmask phyinterruptmask;
	union reg_phyinterruptclear phyinterruptclear;
	union reg_phyinterruptstatus phyinterruptstatus;
	volatile uint16_t reservred31[2];
	union reg_phyinterruptoverride phyinterruptoverride;
	volatile uint16_t reservred32;
	union reg_acsmptrxlatx acsmptrxlat0;
	union reg_acsmptrxlatx acsmptrxlat1;
	union reg_acsmptrxlatx acsmptrxlat2;
	union reg_acsmptrxlatx acsmptrxlat3;
	union reg_acsmptrxlatx acsmptrxlat4;
	union reg_acsmptrxlatx acsmptrxlat5;
	union reg_acsmptrxlatx acsmptrxlat6;
	union reg_acsmptrxlatx acsmptrxlat7;
	union reg_acsmptrxlatx acsmptrxlat8;
	union reg_acsmptrxlatx acsmptrxlat9;
	union reg_acsmptrxlatx acsmptrxlat10;
	union reg_acsmptrxlatx acsmptrxlat11;
	union reg_acsmptrxlatx acsmptrxlat12;
	union reg_acsmptrxlatx acsmptrxlat13;
	union reg_acsmptrxlatx acsmptrxlat14;
	union reg_acsmptrxlatx acsmptrxlat15;
	union reg_acsmptrxlatx acsmptrxlat16;
	union reg_acsmptrxlatx acsmptrxlat17;
	union reg_acsmptrxlatx acsmptrxlat18;
	union reg_acsmptrxlatx acsmptrxlat19;
	union reg_acsmptrxlatx acsmptrxlat20;
	union reg_acsmptrxlatx acsmptrxlat21;
	union reg_acsmptrxlatx acsmptrxlat22;
	union reg_acsmptrxlatx acsmptrxlat23;
	union reg_acsmptrxlatx acsmptrxlat24;
	union reg_acsmptrxlatx acsmptrxlat25;
	union reg_acsmptrxlatx acsmptrxlat26;
	union reg_acsmptrxlatx acsmptrxlat27;
	union reg_acsmptrxlatx acsmptrxlat28;
	union reg_acsmptrxlatx acsmptrxlat29;
	union reg_acsmptrxlatx acsmptrxlat30;
	union reg_acsmptrxlatx acsmptrxlat31;
	union reg_acsmptrxlatx acsmptrxlat32;
	union reg_acsmptrxlatx acsmptrxlat33;
	union reg_acsmptrxlatx acsmptrxlat34;
	union reg_acsmptrxlatx acsmptrxlat35;
	union reg_acsmptrxlatx acsmptrxlat36;
	union reg_acsmptrxlatx acsmptrxlat37;
	union reg_acsmptrxlatx acsmptrxlat38;
	union reg_acsmptrxlatx acsmptrxlat39;
	union reg_acsmptrxlatx acsmptrxlat40;
	union reg_acsmptrxlatx acsmptrxlat41;
	union reg_acsmptrxlatx acsmptrxlat42;
	union reg_acsmptrxlatx acsmptrxlat43;
	union reg_acsmptrxlatx acsmptrxlat44;
	union reg_acsmptrxlatx acsmptrxlat45;
	union reg_acsmptrxlatx acsmptrxlat46;
	union reg_acsmptrxlatx acsmptrxlat47;
	union reg_acsmptrxlatx acsmptrxlat48;
	union reg_acsmptrxlatx acsmptrxlat49;
	union reg_acsmptrxlatx acsmptrxlat50;
	union reg_acsmptrxlatx acsmptrxlat51;
	union reg_acsmptrxlatx acsmptrxlat52;
	union reg_acsmptrxlatx acsmptrxlat53;
	volatile uint16_t reservred33[23];
	union reg_rxreplicalcdldbgcntl rxreplicalcdldbgcntl;
	union reg_rxreplicalcdldbgcntl2 rxreplicalcdldbgcntl2;
	volatile uint16_t reservred34[2];
	union reg_rxreplicadllgainctl rxreplicadllgainctl_p0;
	volatile uint16_t reservred35;
	union reg_rxreplicadlllockparam rxreplicadlllockparam_p0;
	union reg_rxreplicalcdlcalphase rxreplicalcdlcalphase;
	union reg_rxreplicalcdlcalctrl rxreplicalcdlcalctrl;
	union reg_acsmnopaddr acsmnopaddr;
	volatile uint16_t reservred36[133];
	union reg_pclkgatecontrol pclkgatecontrol;
	volatile uint16_t reservred37[255];
	union reg_zcalrzn zcalrzn;
	union reg_zcalbasectrl zcalbasectrl;
	union reg_zcalcompvref zcalcompvref;
	union reg_zcalrate zcalrate;
	volatile uint16_t reservred38;
	union reg_zcalctrl zcalctrl;
	union reg_zcalcompinvert zcalcompinvert;
	union reg_zcalcompoffset zcalcompoffset;
	union reg_zcalpuoffset zcalpuoffset;
	union reg_zcalcompovr zcalcompovr;
	union reg_zcalpuovr zcalpuovr;
	union reg_zcalcompctrl zcalcompctrl;
	union reg_zcalslewratectrl zcalslewratectrl;
	union reg_zcalclrfirstrundone zcalclrfirstrundone;
	union reg_zcalpdsearchgaintv zcalpdsearchgaintv;
	union reg_zcalanasettlingtime zcalanasettlingtime;
	union reg_zcalreset zcalreset;
	union reg_zcalrun zcalrun;
	union reg_zcalbusy zcalbusy;
	union reg_zcalcompresult zcalcompresult;
	union reg_zcalpuresult zcalpuresult;
	union reg_zcalpdresult zcalpdresult;
	union reg_zcalcodepu zcalcodepu;
	union reg_zcalcodepd zcalcodepd;
	union reg_zcalcompsearchseed zcalcompsearchseed;
	union reg_zcalpusearchseed zcalpusearchseed;
	union reg_zcalpdsearchseed zcalpdsearchseed;
	union reg_zcalcompsearchgainiv zcalcompsearchgainiv;
	union reg_zcalcompsearchgaintv zcalcompsearchgaintv;
	union reg_zcalpusearchgainiv zcalpusearchgainiv;
	union reg_zcalpusearchgaintv zcalpusearchgaintv;
	union reg_zcalpdsearchgainiv zcalpdsearchgainiv;
	union reg_zqupdate zqupdate;
	union reg_zqcalcodepu zqcalcodepu;
	union reg_zqcalcodepd zqcalcodepd;
	union reg_zqcalbasectrl zqcalbasectrl;
	union reg_zqcalcodeoffsetpu zqcalcodeoffsetpu;
	union reg_zqcalcodeoffsetpd zqcalcodeoffsetpd;
	union reg_zqcalcodeovrpu zqcalcodeovrpu;
	union reg_zqcalcodeovrpd zqcalcodeovrpd;
	union reg_vrefdacrefctl vrefdacrefctl;
	volatile uint16_t reservred39[7];
	union reg_tximpedancecmos0 tximpedancecmos0_p0;
	union reg_tximpedancecmos1 tximpedancecmos1_p0;
	volatile uint16_t reservred40[1047758];
	union reg_dfifreqratio dfifreqratio_p1;
	union reg_pclkdivratio pclkdivratio_p1;
	union reg_pclkptrinitval pclkptrinitval_p1;
	union reg_cmdfifowrmodemaster cmdfifowrmodemaster_p1;
	union reg_zcalclkinfo zcalclkinfo_p1;
	volatile uint16_t reservred41;
	union reg_lcdldbgcntl3 lcdldbgcntl3_p1;
	union reg_dqspreamblecontrol dqspreamblecontrol_p1;
	union reg_dmipinpresent dmipinpresent_p1;
	union reg_ckdisval ckdisval_p1;
	union reg_acdlllockparam acdlllockparam_p1;
	volatile uint16_t reservred42;
	union reg_acpipeen acpipeen_p1;
	union reg_hwtmrl hwtmrl_p1;
	volatile uint16_t reservred43[2];
	union reg_ppttrainsetup ppttrainsetup_p1;
	union reg_ppttrainsetup2 ppttrainsetup2_p1;
	union reg_dllgainctl dllgainctl_p1;
	union reg_dbyterxdqsmodecntrl dbyterxdqsmodecntrl_p1;
	union reg_trackingmodecntrl trackingmodecntrl_p1;
	union reg_singleendedmode singleendedmode_p1;
	union reg_rxstandbyextnd rxstandbyextnd_p1;
	union reg_dxdlllockparam dxdlllockparam_p1;
	volatile uint16_t reservred44[10];
	union reg_acsmstartaddr acsmstartaddr_p1;
	union reg_acsmstopaddr acsmstopaddr_p1;
	volatile uint16_t reservred45[8];
	union reg_acsmrxenpulse acsmrxenpulse_p1;
	union reg_acsmrxvalpulse acsmrxvalpulse_p1;
	union reg_acsmtxenpulse acsmtxenpulse_p1;
	union reg_acsmwrcspulse acsmwrcspulse_p1;
	union reg_acsmrdcspulse acsmrdcspulse_p1;
	volatile uint16_t reservred46[4];
	union reg_acsmwckwritestaticlopulse acsmwckwritestaticlopulse_p1;
	union reg_acsmwckwritestatichipulse acsmwckwritestatichipulse_p1;
	union reg_acsmwckwritetogglepulse acsmwckwritetogglepulse_p1;
	union reg_acsmwckwritefasttogglepulse acsmwckwritefasttogglepulse_p1;
	union reg_acsmwckreadstaticlopulse acsmwckreadstaticlopulse_p1;
	union reg_acsmwckreadstatichipulse acsmwckreadstatichipulse_p1;
	union reg_acsmwckreadtogglepulse acsmwckreadtogglepulse_p1;
	union reg_acsmwckreadfasttogglepulse acsmwckreadfasttogglepulse_p1;
	union reg_acsmwckfreqswstaticlopulse acsmwckfreqswstaticlopulse_p1;
	union reg_acsmwckfreqswstatichipulse acsmwckfreqswstatichipulse_p1;
	union reg_acsmwckfreqswtogglepulse acsmwckfreqswtogglepulse_p1;
	union reg_acsmwckfreqswfasttogglepulse acsmwckfreqswfasttogglepulse_p1;
	union reg_acsmwckfreerunmode acsmwckfreerunmode_p1;
	volatile uint16_t reservred47;
	union reg_masterreserved masterreserved_p1;
	volatile uint16_t reservred48;
	union reg_acsmrptcntoverride acsmrptcntoverride_p1;
	union reg_acsmrptcntdbl acsmrptcntdbl_p1;
	volatile uint16_t reservred49[3];
	union reg_pllctrl1 pllctrl1_p1;
	union reg_pllctrl4 pllctrl4_p1;
	union reg_pllctrl5 pllctrl5_p1;
	union reg_pllctrl6 pllctrl6_p1;
	union reg_plldacvalin plldacvalin_p1;
	volatile uint16_t reservred50[294];
	union reg_rxreplicadllgainctl rxreplicadllgainctl_p1;
	volatile uint16_t reservred51;
	union reg_rxreplicadlllockparam rxreplicadlllockparam_p1;
	volatile uint16_t reservred52[440];
	union reg_tximpedancecmos0 tximpedancecmos0_p1;
	union reg_tximpedancecmos1 tximpedancecmos1_p1;
};

/**
 * DWC_DDRPHYA_ACj_Pk Registers struct, direct mapping to hardware address.
 * so can operate AC register by struct pointer
 */
struct reg_ac_top  {
	union reg_dfimrl ac0_dfimrl_p0;
	union reg_actxdly ac0_actxdly_r0_p0;
	union reg_cktxdly ac0_cktxdly_p0;
	union reg_acreserved0 ac0_acreserved0_p0;
	union reg_acreserved1 ac0_acreserved1_p0;
	union reg_txckdcactrlckt ac0_txckdcactrlckt_p0;
	union reg_txckdcactrlckc ac0_txckdcactrlckc_p0;
	union reg_txdcamode ac0_txdcamode_p0;
	union reg_txacdcactrl ac0_txacdcactrl_p0;
	volatile uint16_t reservred0[17];
	union reg_mtestmuxsel ac0_mtestmuxsel;
	volatile uint16_t reservred1[19];
	union reg_txslewdiff0 ac0_txslewdiff0_p0;
	volatile uint16_t reservred2;
	union reg_txmodectlse0 ac0_txmodectlse0_p0;
	union reg_txmodectlse1 ac0_txmodectlse1_p0;
	volatile uint16_t reservred3;
	union reg_txslewse0 ac0_txslewse0_p0;
	union reg_txslewse1 ac0_txslewse1_p0;
	union reg_txmodectldiff0 ac0_txmodectldiff0_p0;
	volatile uint16_t reservred4;
	union reg_rxvrefctl ac0_rxvrefctl_p0;
	union reg_rxmodectlse0 ac0_rxmodectlse0_p0;
	union reg_rxmodectlse1 ac0_rxmodectlse1_p0;
	union reg_rxmodectldiff0 ac0_rxmodectldiff0_p0;
	volatile uint16_t reservred5;
	union reg_rxgaincurradjdiff0 ac0_rxgaincurradjdiff0_p0;
	volatile uint16_t reservred6[3];
	union reg_tximpedancese0 ac0_tximpedancese0_p0;
	union reg_tximpedancese1 ac0_tximpedancese1_p0;
	union reg_tximpedancediff0t ac0_tximpedancediff0t_p0;
	union reg_tximpedancediff0c ac0_tximpedancediff0c_p0;
	volatile uint16_t reservred7[4];
	union reg_odtimpedancese0 ac0_odtimpedancese0_p0;
	union reg_odtimpedancese1 ac0_odtimpedancese1_p0;
	union reg_odtimpedancediff0t ac0_odtimpedancediff0t_p0;
	union reg_odtimpedancediff0c ac0_odtimpedancediff0c_p0;
	volatile uint16_t reservred8[4];
	union reg_acvrefdac0 ac0_acvrefdac0_p0;
	union reg_acvrefdac1 ac0_acvrefdac1_p0;
	union reg_acvrefdac2 ac0_acvrefdac2_p0;
	union reg_acvrefdac3 ac0_acvrefdac3_p0;
	volatile uint16_t reservred9[12];
	union reg_acdiffctl ac0_acdiffctl;
	volatile uint16_t reservred10[31];
	union reg_accoreloopbackmode ac0_accoreloopbackmode;
	union reg_acloopbacken ac0_acloopbacken;
	union reg_acrxpowerdown ac0_acrxpowerdown;
	volatile uint16_t reservred11;
	union reg_acrxstandbyen ac0_acrxstandbyen;
	union reg_acdigstrobemode ac0_acdigstrobemode;
	union reg_acdigstrobegensel ac0_acdigstrobegensel;
	union reg_acdigstrobepat ac0_acdigstrobepat;
	union reg_acodten ac0_acodten;
	union reg_acrxstrobeenpat ac0_acrxstrobeenpat;
	volatile uint16_t reservred12[6];
	union reg_mapca0todfi ac0_mapca0todfi;
	union reg_mapca1todfi ac0_mapca1todfi;
	union reg_mapca2todfi ac0_mapca2todfi;
	union reg_mapca3todfi ac0_mapca3todfi;
	union reg_mapca4todfi ac0_mapca4todfi;
	union reg_mapca5todfi ac0_mapca5todfi;
	union reg_mapca6todfi ac0_mapca6todfi;
	volatile uint16_t reservred13[9];
	union reg_asyncactxmode ac0_asyncactxmode;
	union reg_asyncacrxmode ac0_asyncacrxmode;
	union reg_asyncactxen ac0_asyncactxen;
	union reg_asyncactxdata ac0_asyncactxdata;
	volatile uint16_t reservred14;
	union reg_asyncacrxdata ac0_asyncacrxdata;
	union reg_dfihandshakedelays ac0_dfihandshakedelays;
	union reg_dfiphyupd ac0_dfiphyupd;
	union reg_dfilpctrlen ac0_dfilpctrlen;
	union reg_dfilpdataen ac0_dfilpdataen;
	union reg_dynodtencntrl ac0_dynodtencntrl;
	union reg_cabustrien ac0_cabustrien;
	union reg_aclndisable ac0_aclndisable;
	union reg_dficlkaclndis ac0_dficlkaclndis;
	union reg_pclkaclndis ac0_pclkaclndis;
	union reg_aclcdlcalphdetout ac0_aclcdlcalphdetout;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse0;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse1;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse2;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse3;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse4;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse5;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse6;
	union reg_atestprbserrcntsex ac0_atestprbserrcntse7;
	union reg_acpdsamplesecx ac0_acpdsamplesec0;
	union reg_acpdsamplesecx ac0_acpdsamplesec1;
	union reg_acpdsamplediff ac0_acpdsamplediff;
	volatile uint16_t reservred15[3];
	union reg_acphase1ui ac0_acphase1ui;
	union reg_aclcdlstatus ac0_aclcdlstatus;
	union reg_aclcdlstatusx ac0_aclcdlstatus2;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl0;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl1;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl2;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl3;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl4;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl5;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl6;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl7;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl8;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl9;
	union reg_dlytestcntringoscaclcdlx ac0_dlytestcntringoscaclcdl10;
	volatile uint16_t reservred16[28];
	union reg_rxdiffsediff0 ac0_rxdiffsediff0_p0;
	union reg_rxdiffsevrefdacdiff0 ac0_rxdiffsevrefdacdiff0_p0;
	volatile uint16_t reservred17[23];
	union reg_actxdly ac0_actxdly_r1_p0;
	volatile uint16_t reservred18[255];
	union reg_actxdly ac0_actxdly_r2_p0;
	volatile uint16_t reservred19[255];
	union reg_actxdly ac0_actxdly_r3_p0;
	volatile uint16_t reservred20[46];
	union reg_tximpedancecmos0 ac0_tximpedancecmos0_p0;
	volatile uint16_t reservred21[208];
	union reg_actxdly ac0_actxdly_r4_p0;
	volatile uint16_t reservred22[255];
	union reg_actxdly ac0_actxdly_r5_p0;
	volatile uint16_t reservred23[255];
	union reg_actxdly ac0_actxdly_r6_p0;
	volatile uint16_t reservred24[255];
	union reg_actxdly ac0_actxdly_r7_p0;
	volatile uint16_t reservred25[255];
	union reg_actxdly ac0_actxdly_r8_p0;
	volatile uint16_t reservred26[255];
	union reg_actxdly ac0_actxdly_r9_p0;
	volatile uint16_t reservred27[1790];
	union reg_dfimrl ac1_dfimrl_p0;
	union reg_actxdly ac1_actxdly_r0_p0;
	union reg_cktxdly ac1_cktxdly_p0;
	union reg_acreserved0 ac1_acreserved0_p0;
	union reg_acreserved1 ac1_acreserved1_p0;
	union reg_txckdcactrlckt ac1_txckdcactrlckt_p0;
	union reg_txckdcactrlckc ac1_txckdcactrlckc_p0;
	union reg_txdcamode ac1_txdcamode_p0;
	union reg_txacdcactrl ac1_txacdcactrl_p0;
	volatile uint16_t reservred28[17];
	union reg_mtestmuxsel ac1_mtestmuxsel;
	volatile uint16_t reservred29[19];
	union reg_txslewdiff0 ac1_txslewdiff0_p0;
	volatile uint16_t reservred30;
	union reg_txmodectlse0 ac1_txmodectlse0_p0;
	union reg_txmodectlse1 ac1_txmodectlse1_p0;
	volatile uint16_t reservred31;
	union reg_txslewse0 ac1_txslewse0_p0;
	union reg_txslewse1 ac1_txslewse1_p0;
	union reg_txmodectldiff0 ac1_txmodectldiff0_p0;
	volatile uint16_t reservred32;
	union reg_rxvrefctl ac1_rxvrefctl_p0;
	union reg_rxmodectlse0 ac1_rxmodectlse0_p0;
	union reg_rxmodectlse1 ac1_rxmodectlse1_p0;
	union reg_rxmodectldiff0 ac1_rxmodectldiff0_p0;
	volatile uint16_t reservred33;
	union reg_rxgaincurradjdiff0 ac1_rxgaincurradjdiff0_p0;
	volatile uint16_t reservred34[3];
	union reg_tximpedancese0 ac1_tximpedancese0_p0;
	union reg_tximpedancese1 ac1_tximpedancese1_p0;
	union reg_tximpedancediff0t ac1_tximpedancediff0t_p0;
	union reg_tximpedancediff0c ac1_tximpedancediff0c_p0;
	volatile uint16_t reservred35[4];
	union reg_odtimpedancese0 ac1_odtimpedancese0_p0;
	union reg_odtimpedancese1 ac1_odtimpedancese1_p0;
	union reg_odtimpedancediff0t ac1_odtimpedancediff0t_p0;
	union reg_odtimpedancediff0c ac1_odtimpedancediff0c_p0;
	volatile uint16_t reservred36[4];
	union reg_acvrefdac0 ac1_acvrefdac0_p0;
	union reg_acvrefdac1 ac1_acvrefdac1_p0;
	union reg_acvrefdac2 ac1_acvrefdac2_p0;
	union reg_acvrefdac3 ac1_acvrefdac3_p0;
	volatile uint16_t reservred37[12];
	union reg_acdiffctl ac1_acdiffctl;
	volatile uint16_t reservred38[31];
	union reg_accoreloopbackmode ac1_accoreloopbackmode;
	union reg_acloopbacken ac1_acloopbacken;
	union reg_acrxpowerdown ac1_acrxpowerdown;
	volatile uint16_t reservred39;
	union reg_acrxstandbyen ac1_acrxstandbyen;
	union reg_acdigstrobemode ac1_acdigstrobemode;
	union reg_acdigstrobegensel ac1_acdigstrobegensel;
	union reg_acdigstrobepat ac1_acdigstrobepat;
	union reg_acodten ac1_acodten;
	union reg_acrxstrobeenpat ac1_acrxstrobeenpat;
	volatile uint16_t reservred40[6];
	union reg_mapca0todfi ac1_mapca0todfi;
	union reg_mapca1todfi ac1_mapca1todfi;
	union reg_mapca2todfi ac1_mapca2todfi;
	union reg_mapca3todfi ac1_mapca3todfi;
	union reg_mapca4todfi ac1_mapca4todfi;
	union reg_mapca5todfi ac1_mapca5todfi;
	union reg_mapca6todfi ac1_mapca6todfi;
	volatile uint16_t reservred41[9];
	union reg_asyncactxmode ac1_asyncactxmode;
	union reg_asyncacrxmode ac1_asyncacrxmode;
	union reg_asyncactxen ac1_asyncactxen;
	union reg_asyncactxdata ac1_asyncactxdata;
	volatile uint16_t reservred42;
	union reg_asyncacrxdata ac1_asyncacrxdata;
	union reg_dfihandshakedelays ac1_dfihandshakedelays;
	union reg_dfiphyupd ac1_dfiphyupd;
	union reg_dfilpctrlen ac1_dfilpctrlen;
	union reg_dfilpdataen ac1_dfilpdataen;
	union reg_dynodtencntrl ac1_dynodtencntrl;
	union reg_cabustrien ac1_cabustrien;
	union reg_aclndisable ac1_aclndisable;
	union reg_dficlkaclndis ac1_dficlkaclndis;
	union reg_pclkaclndis ac1_pclkaclndis;
	union reg_aclcdlcalphdetout ac1_aclcdlcalphdetout;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse0;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse1;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse2;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse3;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse4;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse5;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse6;
	union reg_atestprbserrcntsex ac1_atestprbserrcntse7;
	union reg_acpdsamplesecx ac1_acpdsamplesec0;
	union reg_acpdsamplesecx ac1_acpdsamplesec1;
	union reg_acpdsamplediff ac1_acpdsamplediff;
	volatile uint16_t reservred43[3];
	union reg_acphase1ui ac1_acphase1ui;
	union reg_aclcdlstatus ac1_aclcdlstatus;
	union reg_aclcdlstatusx ac1_aclcdlstatus2;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl0;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl1;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl2;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl3;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl4;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl5;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl6;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl7;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl8;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl9;
	union reg_dlytestcntringoscaclcdlx ac1_dlytestcntringoscaclcdl10;
	volatile uint16_t reservred44[28];
	union reg_rxdiffsediff0 ac1_rxdiffsediff0_p0;
	union reg_rxdiffsevrefdacdiff0 ac1_rxdiffsevrefdacdiff0_p0;
	volatile uint16_t reservred45[23];
	union reg_actxdly ac1_actxdly_r1_p0;
	volatile uint16_t reservred46[255];
	union reg_actxdly ac1_actxdly_r2_p0;
	volatile uint16_t reservred47[255];
	union reg_actxdly ac1_actxdly_r3_p0;
	volatile uint16_t reservred48[46];
	union reg_tximpedancecmos0 ac1_tximpedancecmos0_p0;
	volatile uint16_t reservred49[208];
	union reg_actxdly ac1_actxdly_r4_p0;
	volatile uint16_t reservred50[255];
	union reg_actxdly ac1_actxdly_r5_p0;
	volatile uint16_t reservred51[255];
	union reg_actxdly ac1_actxdly_r6_p0;
	volatile uint16_t reservred52[255];
	union reg_actxdly ac1_actxdly_r7_p0;
	volatile uint16_t reservred53[255];
	union reg_actxdly ac1_actxdly_r8_p0;
	volatile uint16_t reservred54[255];
	union reg_actxdly ac1_actxdly_r9_p0;
	volatile uint16_t reservred055[55104];
	union reg_tximpedancediff0t acall_tximpedancediff0t_p0;
	union reg_tximpedancediff0c acall_tximpedancediff0c_p0;
	volatile uint16_t reservred056[94];
	union reg_asyncactxen acall_asyncactxen;
	volatile uint16_t reservred55[986973];
	union reg_dfimrl ac0_dfimrl_p1;
	union reg_actxdly ac0_actxdly_r0_p1;
	union reg_cktxdly ac0_cktxdly_p1;
	union reg_acreserved0 ac0_acreserved0_p1;
	union reg_acreserved1 ac0_acreserved1_p1;
	union reg_txckdcactrlckt ac0_txckdcactrlckt_p1;
	union reg_txckdcactrlckc ac0_txckdcactrlckc_p1;
	union reg_txdcamode ac0_txdcamode_p1;
	union reg_txacdcactrl ac0_txacdcactrl_p1;
	volatile uint16_t reservred56[37];
	union reg_txslewdiff0 ac0_txslewdiff0_p1;
	volatile uint16_t reservred57;
	union reg_txmodectlse0 ac0_txmodectlse0_p1;
	union reg_txmodectlse1 ac0_txmodectlse1_p1;
	volatile uint16_t reservred58;
	union reg_txslewse0 ac0_txslewse0_p1;
	union reg_txslewse1 ac0_txslewse1_p1;
	union reg_txmodectldiff0 ac0_txmodectldiff0_p1;
	volatile uint16_t reservred59;
	union reg_rxvrefctl ac0_rxvrefctl_p1;
	union reg_rxmodectlse0 ac0_rxmodectlse0_p1;
	union reg_rxmodectlse1 ac0_rxmodectlse1_p1;
	union reg_rxmodectldiff0 ac0_rxmodectldiff0_p1;
	volatile uint16_t reservred60;
	union reg_rxgaincurradjdiff0 ac0_rxgaincurradjdiff0_p1;
	volatile uint16_t reservred61[3];
	union reg_tximpedancese0 ac0_tximpedancese0_p1;
	union reg_tximpedancese1 ac0_tximpedancese1_p1;
	union reg_tximpedancediff0t ac0_tximpedancediff0t_p1;
	union reg_tximpedancediff0c ac0_tximpedancediff0c_p1;
	volatile uint16_t reservred62[4];
	union reg_odtimpedancese0 ac0_odtimpedancese0_p1;
	union reg_odtimpedancese1 ac0_odtimpedancese1_p1;
	union reg_odtimpedancediff0t ac0_odtimpedancediff0t_p1;
	union reg_odtimpedancediff0c ac0_odtimpedancediff0c_p1;
	volatile uint16_t reservred63[4];
	union reg_acvrefdac0 ac0_acvrefdac0_p1;
	union reg_acvrefdac1 ac0_acvrefdac1_p1;
	union reg_acvrefdac2 ac0_acvrefdac2_p1;
	union reg_acvrefdac3 ac0_acvrefdac3_p1;
	volatile uint16_t reservred64[148];
	union reg_rxdiffsediff0 ac0_rxdiffsediff0_p1;
	union reg_rxdiffsevrefdacdiff0 ac0_rxdiffsevrefdacdiff0_p1;
	volatile uint16_t reservred65[23];
	union reg_actxdly ac0_actxdly_r1_p1;
	volatile uint16_t reservred66[255];
	union reg_actxdly ac0_actxdly_r2_p1;
	volatile uint16_t reservred67[255];
	union reg_actxdly ac0_actxdly_r3_p1;
	volatile uint16_t reservred68[46];
	union reg_tximpedancecmos0 ac0_tximpedancecmos0_p1;
	volatile uint16_t reservred69[208];
	union reg_actxdly ac0_actxdly_r4_p1;
	volatile uint16_t reservred70[255];
	union reg_actxdly ac0_actxdly_r5_p1;
	volatile uint16_t reservred71[255];
	union reg_actxdly ac0_actxdly_r6_p1;
	volatile uint16_t reservred72[255];
	union reg_actxdly ac0_actxdly_r7_p1;
	volatile uint16_t reservred73[255];
	union reg_actxdly ac0_actxdly_r8_p1;
	volatile uint16_t reservred74[255];
	union reg_actxdly ac0_actxdly_r9_p1;
	volatile uint16_t reservred75[1790];
	union reg_dfimrl ac1_dfimrl_p1;
	union reg_actxdly ac1_actxdly_r0_p1;
	union reg_cktxdly ac1_cktxdly_p1;
	union reg_acreserved0 ac1_acreserved0_p1;
	union reg_acreserved1 ac1_acreserved1_p1;
	union reg_txckdcactrlckt ac1_txckdcactrlckt_p1;
	union reg_txckdcactrlckc ac1_txckdcactrlckc_p1;
	union reg_txdcamode ac1_txdcamode_p1;
	union reg_txacdcactrl ac1_txacdcactrl_p1;
	volatile uint16_t reservred76[37];
	union reg_txslewdiff0 ac1_txslewdiff0_p1;
	volatile uint16_t reservred77;
	union reg_txmodectlse0 ac1_txmodectlse0_p1;
	union reg_txmodectlse1 ac1_txmodectlse1_p1;
	volatile uint16_t reservred78;
	union reg_txslewse0 ac1_txslewse0_p1;
	union reg_txslewse1 ac1_txslewse1_p1;
	union reg_txmodectldiff0 ac1_txmodectldiff0_p1;
	volatile uint16_t reservred79;
	union reg_rxvrefctl ac1_rxvrefctl_p1;
	union reg_rxmodectlse0 ac1_rxmodectlse0_p1;
	union reg_rxmodectlse1 ac1_rxmodectlse1_p1;
	union reg_rxmodectldiff0 ac1_rxmodectldiff0_p1;
	volatile uint16_t reservred80;
	union reg_rxgaincurradjdiff0 ac1_rxgaincurradjdiff0_p1;
	volatile uint16_t reservred81[3];
	union reg_tximpedancese0 ac1_tximpedancese0_p1;
	union reg_tximpedancese1 ac1_tximpedancese1_p1;
	union reg_tximpedancediff0t ac1_tximpedancediff0t_p1;
	union reg_tximpedancediff0c ac1_tximpedancediff0c_p1;
	volatile uint16_t reservred82[4];
	union reg_odtimpedancese0 ac1_odtimpedancese0_p1;
	union reg_odtimpedancese1 ac1_odtimpedancese1_p1;
	union reg_odtimpedancediff0t ac1_odtimpedancediff0t_p1;
	union reg_odtimpedancediff0c ac1_odtimpedancediff0c_p1;
	volatile uint16_t reservred83[4];
	union reg_acvrefdac0 ac1_acvrefdac0_p1;
	union reg_acvrefdac1 ac1_acvrefdac1_p1;
	union reg_acvrefdac2 ac1_acvrefdac2_p1;
	union reg_acvrefdac3 ac1_acvrefdac3_p1;
	volatile uint16_t reservred84[148];
	union reg_rxdiffsediff0 ac1_rxdiffsediff0_p1;
	union reg_rxdiffsevrefdacdiff0 ac1_rxdiffsevrefdacdiff0_p1;
	volatile uint16_t reservred85[23];
	union reg_actxdly ac1_actxdly_r1_p1;
	volatile uint16_t reservred86[255];
	union reg_actxdly ac1_actxdly_r2_p1;
	volatile uint16_t reservred87[255];
	union reg_actxdly ac1_actxdly_r3_p1;
	volatile uint16_t reservred88[46];
	union reg_tximpedancecmos0 ac1_tximpedancecmos0_p1;
	volatile uint16_t reservred89[208];
	union reg_actxdly ac1_actxdly_r4_p1;
	volatile uint16_t reservred90[255];
	union reg_actxdly ac1_actxdly_r5_p1;
	volatile uint16_t reservred91[255];
	union reg_actxdly ac1_actxdly_r6_p1;
	volatile uint16_t reservred92[255];
	union reg_actxdly ac1_actxdly_r7_p1;
	volatile uint16_t reservred93[255];
	union reg_actxdly ac1_actxdly_r8_p1;
	volatile uint16_t reservred94[255];
	union reg_actxdly ac1_actxdly_r9_p1;
};

/**
 * DWC_DDRPHYA_PPGCj Registers struct, direct mapping to hardware address.
 * so can operate PPGC register by struct pointer
 */
struct reg_ppgc_top {
	volatile uint16_t reservred0[16];
	union reg_ppgcctrlx ppgcctrl1;
	volatile uint16_t reservred1[18];
	union reg_prbstapdly0 prbstapdly0_i0;
	union reg_prbstapdly1 prbstapdly1_i0;
	union reg_prbstapdly2 prbstapdly2_i0;
	union reg_prbstapdly3 prbstapdly3_i0;
	union reg_prbstapdly4 prbstapdly4_i0;
	union reg_prbstapdly5 prbstapdly5_i0;
	union reg_prbstapdly6 prbstapdly6_i0;
	union reg_prbstapdly7 prbstapdly7_i0;
	volatile uint16_t reservred2[4];
	union reg_genprbsbytex genprbsbyte0;
	union reg_genprbsbytex genprbsbyte1;
	union reg_genprbsbytex genprbsbyte2;
	union reg_genprbsbytex genprbsbyte3;
	union reg_genprbsbytex genprbsbyte4;
	union reg_genprbsbytex genprbsbyte5;
	union reg_genprbsbytex genprbsbyte6;
	union reg_genprbsbytex genprbsbyte7;
	union reg_genprbsbytex genprbsbyte8;
	union reg_genprbsbytex genprbsbyte9;
	union reg_genprbsbytex genprbsbyte10;
	union reg_genprbsbytex genprbsbyte11;
	union reg_genprbsbytex genprbsbyte12;
	union reg_genprbsbytex genprbsbyte13;
	union reg_genprbsbytex genprbsbyte14;
	union reg_genprbsbytex genprbsbyte15;
	volatile uint16_t reservred3[32];
	union reg_prbsgenctl prbsgenctl;
	union reg_prbsgenstatelo prbsgenstatelo;
	union reg_prbsgenstatehi prbsgenstatehi;
	union reg_prbschkstatelo prbschkstatelo;
	union reg_prbschkstatehi prbschkstatehi;
	union reg_prbsgenctl1 prbsgenctl1;
	volatile uint16_t reservred4[108];
	union reg_ppgcmskpatx ppgcmskpat0;
	union reg_ppgcmskpatx ppgcmskpat1;
	union reg_ppgcmskpatx ppgcmskpat2;
	union reg_ppgcmskpatx ppgcmskpat3;
	union reg_ppgcgenoutputinvertmode ppgcgenoutputinvertmode;
	union reg_ppgcchkoutputinvertmode ppgcchkoutputinvertmode;
	volatile uint16_t reservred5[76];
	union reg_prbstapdly0 prbstapdly0_i1;
	union reg_prbstapdly1 prbstapdly1_i1;
	union reg_prbstapdly2 prbstapdly2_i1;
	union reg_prbstapdly3 prbstapdly3_i1;
	union reg_prbstapdly4 prbstapdly4_i1;
	union reg_prbstapdly5 prbstapdly5_i1;
	union reg_prbstapdly6 prbstapdly6_i1;
	union reg_prbstapdly7 prbstapdly7_i1;
	volatile uint16_t reservred6[248];
	union reg_prbstapdly0 prbstapdly0_i2;
	union reg_prbstapdly1 prbstapdly1_i2;
	union reg_prbstapdly2 prbstapdly2_i2;
	union reg_prbstapdly3 prbstapdly3_i2;
	union reg_prbstapdly4 prbstapdly4_i2;
	union reg_prbstapdly5 prbstapdly5_i2;
	union reg_prbstapdly6 prbstapdly6_i2;
	union reg_prbstapdly7 prbstapdly7_i2;
	volatile uint16_t reservred7[248];
	union reg_prbstapdly0 prbstapdly0_i3;
	union reg_prbstapdly1 prbstapdly1_i3;
	union reg_prbstapdly2 prbstapdly2_i3;
	union reg_prbstapdly3 prbstapdly3_i3;
	union reg_prbstapdly4 prbstapdly4_i3;
	union reg_prbstapdly5 prbstapdly5_i3;
	union reg_prbstapdly6 prbstapdly6_i3;
	union reg_prbstapdly7 prbstapdly7_i3;
	volatile uint16_t reservred8[248];
	union reg_prbstapdly0 prbstapdly0_i4;
	union reg_prbstapdly1 prbstapdly1_i4;
	union reg_prbstapdly2 prbstapdly2_i4;
	union reg_prbstapdly3 prbstapdly3_i4;
	union reg_prbstapdly4 prbstapdly4_i4;
	union reg_prbstapdly5 prbstapdly5_i4;
	union reg_prbstapdly6 prbstapdly6_i4;
	union reg_prbstapdly7 prbstapdly7_i4;
	volatile uint16_t reservred9[248];
	union reg_prbstapdly0 prbstapdly0_i5;
	union reg_prbstapdly1 prbstapdly1_i5;
	union reg_prbstapdly2 prbstapdly2_i5;
	union reg_prbstapdly3 prbstapdly3_i5;
	union reg_prbstapdly4 prbstapdly4_i5;
	union reg_prbstapdly5 prbstapdly5_i5;
	union reg_prbstapdly6 prbstapdly6_i5;
	union reg_prbstapdly7 prbstapdly7_i5;
	volatile uint16_t reservred10[248];
	union reg_prbstapdly0 prbstapdly0_i6;
	union reg_prbstapdly1 prbstapdly1_i6;
	union reg_prbstapdly2 prbstapdly2_i6;
	union reg_prbstapdly3 prbstapdly3_i6;
	union reg_prbstapdly4 prbstapdly4_i6;
	union reg_prbstapdly5 prbstapdly5_i6;
	union reg_prbstapdly6 prbstapdly6_i6;
	union reg_prbstapdly7 prbstapdly7_i6;
	volatile uint16_t reservred11[248];
	union reg_prbstapdly0 prbstapdly0_i7;
	union reg_prbstapdly1 prbstapdly1_i7;
	union reg_prbstapdly2 prbstapdly2_i7;
	union reg_prbstapdly3 prbstapdly3_i7;
	union reg_prbstapdly4 prbstapdly4_i7;
	union reg_prbstapdly5 prbstapdly5_i7;
	union reg_prbstapdly6 prbstapdly6_i7;
	union reg_prbstapdly7 prbstapdly7_i7;
	volatile uint16_t reservred12[248];
	union reg_prbstapdly0 prbstapdly0_i8;
	union reg_prbstapdly1 prbstapdly1_i8;
	union reg_prbstapdly2 prbstapdly2_i8;
	union reg_prbstapdly3 prbstapdly3_i8;
	union reg_prbstapdly4 prbstapdly4_i8;
	union reg_prbstapdly5 prbstapdly5_i8;
	union reg_prbstapdly6 prbstapdly6_i8;
	union reg_prbstapdly7 prbstapdly7_i8;
};

/**
 * DWC_DDRPHYA_INITENGj_Pk Registers struct, direct mapping to hardware address.
 * so can operate INITENG register by struct pointer
 */
struct reg_initeng_top {
	union reg_presequencereg0b0sx presequencereg0b0s0;
	union reg_presequencereg0b0sx presequencereg0b0s1;
	union reg_presequencereg0b0sx presequencereg0b0s2;
	union reg_presequencereg0b1sx presequencereg0b1s0;
	union reg_presequencereg0b1sx presequencereg0b1s1;
	union reg_presequencereg0b1sx presequencereg0b1s2;
	union reg_postsequencereg0b0sx postsequencereg0b0s0;
	union reg_postsequencereg0b0sx postsequencereg0b0s1;
	union reg_postsequencereg0b0sx postsequencereg0b0s2;
	union reg_postsequencereg0b1sx postsequencereg0b1s0;
	union reg_postsequencereg0b1sx postsequencereg0b1s1;
	union reg_postsequencereg0b1sx postsequencereg0b1s2;
	union reg_seq0bdisableflagx seq0bdisableflag0;
	union reg_seq0bdisableflagx seq0bdisableflag1;
	union reg_seq0bdisableflagx seq0bdisableflag2;
	union reg_seq0bdisableflagx seq0bdisableflag3;
	union reg_seq0bdisableflagx seq0bdisableflag4;
	union reg_seq0bdisableflagx seq0bdisableflag5;
	union reg_seq0bdisableflagx seq0bdisableflag6;
	union reg_seq0bdisableflagx seq0bdisableflag7;
	union reg_seq0bdisableflagx seq0bdisableflag8;
	union reg_seq0bdisableflagx seq0bdisableflag9;
	union reg_seq0bdisableflagx seq0bdisableflag10;
	union reg_seq0bdisableflagx seq0bdisableflag11;
	union reg_seq0bdisableflagx seq0bdisableflag12;
	union reg_seq0bdisableflagx seq0bdisableflag13;
	union reg_seq0bdisableflagx seq0bdisableflag14;
	union reg_seq0bdisableflagx seq0bdisableflag15;
	union reg_startvector0bx startvector0b0;
	union reg_startvector0bx startvector0b1;
	union reg_startvector0bx startvector0b2;
	union reg_startvector0bx startvector0b3;
	union reg_startvector0bx startvector0b4;
	union reg_startvector0bx startvector0b5;
	union reg_startvector0bx startvector0b6;
	union reg_startvector0bx startvector0b7;
	union reg_startvector0bx startvector0b8;
	union reg_startvector0bx startvector0b9;
	union reg_startvector0bx startvector0b10;
	union reg_startvector0bx startvector0b11;
	union reg_startvector0bx startvector0b12;
	union reg_startvector0bx startvector0b13;
	union reg_startvector0bx startvector0b14;
	union reg_startvector0bx startvector0b15;
	union reg_seq0bwaitcondsel seq0bwaitcondsel;
	union reg_phyinlpx phyinlp3;
	union reg_sequencereg0b0sx sequencereg0b0s0;
	union reg_sequencereg0b0sx sequencereg0b0s1;
	union reg_sequencereg0b0sx sequencereg0b0s2;
	union reg_sequencereg0b1sx sequencereg0b1s0;
	union reg_sequencereg0b1sx sequencereg0b1s1;
	union reg_sequencereg0b1sx sequencereg0b1s2;
	union reg_sequencereg0b2sx sequencereg0b2s0;
	union reg_sequencereg0b2sx sequencereg0b2s1;
	union reg_sequencereg0b2sx sequencereg0b2s2;
	union reg_sequencereg0b3sx sequencereg0b3s0;
	union reg_sequencereg0b3sx sequencereg0b3s1;
	union reg_sequencereg0b3sx sequencereg0b3s2;
	union reg_sequencereg0b4sx sequencereg0b4s0;
	union reg_sequencereg0b4sx sequencereg0b4s1;
	union reg_sequencereg0b4sx sequencereg0b4s2;
	union reg_sequencereg0b5sx sequencereg0b5s0;
	union reg_sequencereg0b5sx sequencereg0b5s1;
	union reg_sequencereg0b5sx sequencereg0b5s2;
	union reg_sequencereg0b6sx sequencereg0b6s0;
	union reg_sequencereg0b6sx sequencereg0b6s1;
	union reg_sequencereg0b6sx sequencereg0b6s2;
	union reg_sequencereg0b7sx sequencereg0b7s0;
	union reg_sequencereg0b7sx sequencereg0b7s1;
	union reg_sequencereg0b7sx sequencereg0b7s2;
	union reg_sequencereg0b8sx sequencereg0b8s0;
	union reg_sequencereg0b8sx sequencereg0b8s1;
	union reg_sequencereg0b8sx sequencereg0b8s2;
	union reg_sequencereg0b9sx sequencereg0b9s0;
	union reg_sequencereg0b9sx sequencereg0b9s1;
	union reg_sequencereg0b9sx sequencereg0b9s2;
	union reg_sequencereg0b10sx sequencereg0b10s0;
	union reg_sequencereg0b10sx sequencereg0b10s1;
	union reg_sequencereg0b10sx sequencereg0b10s2;
	union reg_sequencereg0b11sx sequencereg0b11s0;
	union reg_sequencereg0b11sx sequencereg0b11s1;
	union reg_sequencereg0b11sx sequencereg0b11s2;
	union reg_sequencereg0b12sx sequencereg0b12s0;
	union reg_sequencereg0b12sx sequencereg0b12s1;
	union reg_sequencereg0b12sx sequencereg0b12s2;
	union reg_sequencereg0b13sx sequencereg0b13s0;
	union reg_sequencereg0b13sx sequencereg0b13s1;
	union reg_sequencereg0b13sx sequencereg0b13s2;
	union reg_sequencereg0b14sx sequencereg0b14s0;
	union reg_sequencereg0b14sx sequencereg0b14s1;
	union reg_sequencereg0b14sx sequencereg0b14s2;
	union reg_sequencereg0b15sx sequencereg0b15s0;
	union reg_sequencereg0b15sx sequencereg0b15s1;
	union reg_sequencereg0b15sx sequencereg0b15s2;
	union reg_sequencereg0b16sx sequencereg0b16s0;
	union reg_sequencereg0b16sx sequencereg0b16s1;
	union reg_sequencereg0b16sx sequencereg0b16s2;
	union reg_sequencereg0b17sx sequencereg0b17s0;
	union reg_sequencereg0b17sx sequencereg0b17s1;
	union reg_sequencereg0b17sx sequencereg0b17s2;
	union reg_sequencereg0b18sx sequencereg0b18s0;
	union reg_sequencereg0b18sx sequencereg0b18s1;
	union reg_sequencereg0b18sx sequencereg0b18s2;
	union reg_sequencereg0b19sx sequencereg0b19s0;
	union reg_sequencereg0b19sx sequencereg0b19s1;
	union reg_sequencereg0b19sx sequencereg0b19s2;
	union reg_sequencereg0b20sx sequencereg0b20s0;
	union reg_sequencereg0b20sx sequencereg0b20s1;
	union reg_sequencereg0b20sx sequencereg0b20s2;
	union reg_sequencereg0b21sx sequencereg0b21s0;
	union reg_sequencereg0b21sx sequencereg0b21s1;
	union reg_sequencereg0b21sx sequencereg0b21s2;
	union reg_sequencereg0b22sx sequencereg0b22s0;
	union reg_sequencereg0b22sx sequencereg0b22s1;
	union reg_sequencereg0b22sx sequencereg0b22s2;
	union reg_sequencereg0b23sx sequencereg0b23s0;
	union reg_sequencereg0b23sx sequencereg0b23s1;
	union reg_sequencereg0b23sx sequencereg0b23s2;
	union reg_sequencereg0b24sx sequencereg0b24s0;
	union reg_sequencereg0b24sx sequencereg0b24s1;
	union reg_sequencereg0b24sx sequencereg0b24s2;
	union reg_sequencereg0b25sx sequencereg0b25s0;
	union reg_sequencereg0b25sx sequencereg0b25s1;
	union reg_sequencereg0b25sx sequencereg0b25s2;
	union reg_sequencereg0b26sx sequencereg0b26s0;
	union reg_sequencereg0b26sx sequencereg0b26s1;
	union reg_sequencereg0b26sx sequencereg0b26s2;
	union reg_sequencereg0b27sx sequencereg0b27s0;
	union reg_sequencereg0b27sx sequencereg0b27s1;
	union reg_sequencereg0b27sx sequencereg0b27s2;
	union reg_sequencereg0b28sx sequencereg0b28s0;
	union reg_sequencereg0b28sx sequencereg0b28s1;
	union reg_sequencereg0b28sx sequencereg0b28s2;
	union reg_sequencereg0b29sx sequencereg0b29s0;
	union reg_sequencereg0b29sx sequencereg0b29s1;
	union reg_sequencereg0b29sx sequencereg0b29s2;
	union reg_sequencereg0b30sx sequencereg0b30s0;
	union reg_sequencereg0b30sx sequencereg0b30s1;
	union reg_sequencereg0b30sx sequencereg0b30s2;
	union reg_sequencereg0b31sx sequencereg0b31s0;
	union reg_sequencereg0b31sx sequencereg0b31s1;
	union reg_sequencereg0b31sx sequencereg0b31s2;
	union reg_sequencereg0b32sx sequencereg0b32s0;
	union reg_sequencereg0b32sx sequencereg0b32s1;
	union reg_sequencereg0b32sx sequencereg0b32s2;
	union reg_sequencereg0b33sx sequencereg0b33s0;
	union reg_sequencereg0b33sx sequencereg0b33s1;
	union reg_sequencereg0b33sx sequencereg0b33s2;
	union reg_sequencereg0b34sx sequencereg0b34s0;
	union reg_sequencereg0b34sx sequencereg0b34s1;
	union reg_sequencereg0b34sx sequencereg0b34s2;
	union reg_sequencereg0b35sx sequencereg0b35s0;
	union reg_sequencereg0b35sx sequencereg0b35s1;
	union reg_sequencereg0b35sx sequencereg0b35s2;
	union reg_sequencereg0b36sx sequencereg0b36s0;
	union reg_sequencereg0b36sx sequencereg0b36s1;
	union reg_sequencereg0b36sx sequencereg0b36s2;
	union reg_sequencereg0b37sx sequencereg0b37s0;
	union reg_sequencereg0b37sx sequencereg0b37s1;
	union reg_sequencereg0b37sx sequencereg0b37s2;
	union reg_sequencereg0b38sx sequencereg0b38s0;
	union reg_sequencereg0b38sx sequencereg0b38s1;
	union reg_sequencereg0b38sx sequencereg0b38s2;
	union reg_sequencereg0b39sx sequencereg0b39s0;
	union reg_sequencereg0b39sx sequencereg0b39s1;
	union reg_sequencereg0b39sx sequencereg0b39s2;
	union reg_sequencereg0b40sx sequencereg0b40s0;
	union reg_sequencereg0b40sx sequencereg0b40s1;
	union reg_sequencereg0b40sx sequencereg0b40s2;
	union reg_sequencereg0b41sx sequencereg0b41s0;
	union reg_sequencereg0b41sx sequencereg0b41s1;
	union reg_sequencereg0b41sx sequencereg0b41s2;
	union reg_sequencereg0b42sx sequencereg0b42s0;
	union reg_sequencereg0b42sx sequencereg0b42s1;
	union reg_sequencereg0b42sx sequencereg0b42s2;
	union reg_sequencereg0b43sx sequencereg0b43s0;
	union reg_sequencereg0b43sx sequencereg0b43s1;
	union reg_sequencereg0b43sx sequencereg0b43s2;
	union reg_sequencereg0b44sx sequencereg0b44s0;
	union reg_sequencereg0b44sx sequencereg0b44s1;
	union reg_sequencereg0b44sx sequencereg0b44s2;
	union reg_sequencereg0b45sx sequencereg0b45s0;
	union reg_sequencereg0b45sx sequencereg0b45s1;
	union reg_sequencereg0b45sx sequencereg0b45s2;
	union reg_sequencereg0b46sx sequencereg0b46s0;
	union reg_sequencereg0b46sx sequencereg0b46s1;
	union reg_sequencereg0b46sx sequencereg0b46s2;
	union reg_sequencereg0b47sx sequencereg0b47s0;
	union reg_sequencereg0b47sx sequencereg0b47s1;
	union reg_sequencereg0b47sx sequencereg0b47s2;
	union reg_sequencereg0b48sx sequencereg0b48s0;
	union reg_sequencereg0b48sx sequencereg0b48s1;
	union reg_sequencereg0b48sx sequencereg0b48s2;
	union reg_sequencereg0b49sx sequencereg0b49s0;
	union reg_sequencereg0b49sx sequencereg0b49s1;
	union reg_sequencereg0b49sx sequencereg0b49s2;
	union reg_sequencereg0b50sx sequencereg0b50s0;
	union reg_sequencereg0b50sx sequencereg0b50s1;
	union reg_sequencereg0b50sx sequencereg0b50s2;
	union reg_sequencereg0b51sx sequencereg0b51s0;
	union reg_sequencereg0b51sx sequencereg0b51s1;
	union reg_sequencereg0b51sx sequencereg0b51s2;
	union reg_sequencereg0b52sx sequencereg0b52s0;
	union reg_sequencereg0b52sx sequencereg0b52s1;
	union reg_sequencereg0b52sx sequencereg0b52s2;
	union reg_sequencereg0b53sx sequencereg0b53s0;
	union reg_sequencereg0b53sx sequencereg0b53s1;
	union reg_sequencereg0b53sx sequencereg0b53s2;
	union reg_sequencereg0b54sx sequencereg0b54s0;
	union reg_sequencereg0b54sx sequencereg0b54s1;
	union reg_sequencereg0b54sx sequencereg0b54s2;
	union reg_sequencereg0b55sx sequencereg0b55s0;
	union reg_sequencereg0b55sx sequencereg0b55s1;
	union reg_sequencereg0b55sx sequencereg0b55s2;
	union reg_sequencereg0b56sx sequencereg0b56s0;
	union reg_sequencereg0b56sx sequencereg0b56s1;
	union reg_sequencereg0b56sx sequencereg0b56s2;
	union reg_sequencereg0b57sx sequencereg0b57s0;
	union reg_sequencereg0b57sx sequencereg0b57s1;
	union reg_sequencereg0b57sx sequencereg0b57s2;
	union reg_sequencereg0b58sx sequencereg0b58s0;
	union reg_sequencereg0b58sx sequencereg0b58s1;
	union reg_sequencereg0b58sx sequencereg0b58s2;
	union reg_sequencereg0b59sx sequencereg0b59s0;
	union reg_sequencereg0b59sx sequencereg0b59s1;
	union reg_sequencereg0b59sx sequencereg0b59s2;
	union reg_sequencereg0b60sx sequencereg0b60s0;
	union reg_sequencereg0b60sx sequencereg0b60s1;
	union reg_sequencereg0b60sx sequencereg0b60s2;
	union reg_sequencereg0b61sx sequencereg0b61s0;
	union reg_sequencereg0b61sx sequencereg0b61s1;
	union reg_sequencereg0b61sx sequencereg0b61s2;
	union reg_sequencereg0b62sx sequencereg0b62s0;
	union reg_sequencereg0b62sx sequencereg0b62s1;
	union reg_sequencereg0b62sx sequencereg0b62s2;
	union reg_sequencereg0b63sx sequencereg0b63s0;
	union reg_sequencereg0b63sx sequencereg0b63s1;
	union reg_sequencereg0b63sx sequencereg0b63s2;
	union reg_sequencereg0b64sx sequencereg0b64s0;
	union reg_sequencereg0b64sx sequencereg0b64s1;
	union reg_sequencereg0b64sx sequencereg0b64s2;
	union reg_sequencereg0b65sx sequencereg0b65s0;
	union reg_sequencereg0b65sx sequencereg0b65s1;
	union reg_sequencereg0b65sx sequencereg0b65s2;
	union reg_sequencereg0b66sx sequencereg0b66s0;
	union reg_sequencereg0b66sx sequencereg0b66s1;
	union reg_sequencereg0b66sx sequencereg0b66s2;
	union reg_sequencereg0b67sx sequencereg0b67s0;
	union reg_sequencereg0b67sx sequencereg0b67s1;
	union reg_sequencereg0b67sx sequencereg0b67s2;
	union reg_sequencereg0b68sx sequencereg0b68s0;
	union reg_sequencereg0b68sx sequencereg0b68s1;
	union reg_sequencereg0b68sx sequencereg0b68s2;
	union reg_sequencereg0b69sx sequencereg0b69s0;
	union reg_sequencereg0b69sx sequencereg0b69s1;
	union reg_sequencereg0b69sx sequencereg0b69s2;
	union reg_sequencereg0b70sx sequencereg0b70s0;
	union reg_sequencereg0b70sx sequencereg0b70s1;
	union reg_sequencereg0b70sx sequencereg0b70s2;
	union reg_sequencereg0b71sx sequencereg0b71s0;
	union reg_sequencereg0b71sx sequencereg0b71s1;
	union reg_sequencereg0b71sx sequencereg0b71s2;
	union reg_sequencereg0b72sx sequencereg0b72s0;
	union reg_sequencereg0b72sx sequencereg0b72s1;
	union reg_sequencereg0b72sx sequencereg0b72s2;
	union reg_sequencereg0b73sx sequencereg0b73s0;
	union reg_sequencereg0b73sx sequencereg0b73s1;
	union reg_sequencereg0b73sx sequencereg0b73s2;
	union reg_sequencereg0b74sx sequencereg0b74s0;
	union reg_sequencereg0b74sx sequencereg0b74s1;
	union reg_sequencereg0b74sx sequencereg0b74s2;
	union reg_sequencereg0b75sx sequencereg0b75s0;
	union reg_sequencereg0b75sx sequencereg0b75s1;
	union reg_sequencereg0b75sx sequencereg0b75s2;
	union reg_sequencereg0b76sx sequencereg0b76s0;
	union reg_sequencereg0b76sx sequencereg0b76s1;
	union reg_sequencereg0b76sx sequencereg0b76s2;
	union reg_sequencereg0b77sx sequencereg0b77s0;
	union reg_sequencereg0b77sx sequencereg0b77s1;
	union reg_sequencereg0b77sx sequencereg0b77s2;
	union reg_sequencereg0b78sx sequencereg0b78s0;
	union reg_sequencereg0b78sx sequencereg0b78s1;
	union reg_sequencereg0b78sx sequencereg0b78s2;
	union reg_sequencereg0b79sx sequencereg0b79s0;
	union reg_sequencereg0b79sx sequencereg0b79s1;
	union reg_sequencereg0b79sx sequencereg0b79s2;
	union reg_sequencereg0b80sx sequencereg0b80s0;
	union reg_sequencereg0b80sx sequencereg0b80s1;
	union reg_sequencereg0b80sx sequencereg0b80s2;
	union reg_sequencereg0b81sx sequencereg0b81s0;
	union reg_sequencereg0b81sx sequencereg0b81s1;
	union reg_sequencereg0b81sx sequencereg0b81s2;
	union reg_sequencereg0b82sx sequencereg0b82s0;
	union reg_sequencereg0b82sx sequencereg0b82s1;
	union reg_sequencereg0b82sx sequencereg0b82s2;
	union reg_sequencereg0b83sx sequencereg0b83s0;
	union reg_sequencereg0b83sx sequencereg0b83s1;
	union reg_sequencereg0b83sx sequencereg0b83s2;
	union reg_sequencereg0b84sx sequencereg0b84s0;
	union reg_sequencereg0b84sx sequencereg0b84s1;
	union reg_sequencereg0b84sx sequencereg0b84s2;
	union reg_sequencereg0b85sx sequencereg0b85s0;
	union reg_sequencereg0b85sx sequencereg0b85s1;
	union reg_sequencereg0b85sx sequencereg0b85s2;
	union reg_sequencereg0b86sx sequencereg0b86s0;
	union reg_sequencereg0b86sx sequencereg0b86s1;
	union reg_sequencereg0b86sx sequencereg0b86s2;
	union reg_sequencereg0b87sx sequencereg0b87s0;
	union reg_sequencereg0b87sx sequencereg0b87s1;
	union reg_sequencereg0b87sx sequencereg0b87s2;
	union reg_sequencereg0b88sx sequencereg0b88s0;
	union reg_sequencereg0b88sx sequencereg0b88s1;
	union reg_sequencereg0b88sx sequencereg0b88s2;
	union reg_sequencereg0b89sx sequencereg0b89s0;
	union reg_sequencereg0b89sx sequencereg0b89s1;
	union reg_sequencereg0b89sx sequencereg0b89s2;
	union reg_sequencereg0b90sx sequencereg0b90s0;
	union reg_sequencereg0b90sx sequencereg0b90s1;
	union reg_sequencereg0b90sx sequencereg0b90s2;
	union reg_sequencereg0b91sx sequencereg0b91s0;
	union reg_sequencereg0b91sx sequencereg0b91s1;
	union reg_sequencereg0b91sx sequencereg0b91s2;
	union reg_sequencereg0b92sx sequencereg0b92s0;
	union reg_sequencereg0b92sx sequencereg0b92s1;
	union reg_sequencereg0b92sx sequencereg0b92s2;
	union reg_sequencereg0b93sx sequencereg0b93s0;
	union reg_sequencereg0b93sx sequencereg0b93s1;
	union reg_sequencereg0b93sx sequencereg0b93s2;
	union reg_sequencereg0b94sx sequencereg0b94s0;
	union reg_sequencereg0b94sx sequencereg0b94s1;
	union reg_sequencereg0b94sx sequencereg0b94s2;
	union reg_sequencereg0b95sx sequencereg0b95s0;
	union reg_sequencereg0b95sx sequencereg0b95s1;
	union reg_sequencereg0b95sx sequencereg0b95s2;
	union reg_sequencereg0b96sx sequencereg0b96s0;
	union reg_sequencereg0b96sx sequencereg0b96s1;
	union reg_sequencereg0b96sx sequencereg0b96s2;
	union reg_sequencereg0b97sx sequencereg0b97s0;
	union reg_sequencereg0b97sx sequencereg0b97s1;
	union reg_sequencereg0b97sx sequencereg0b97s2;
	union reg_sequencereg0b98sx sequencereg0b98s0;
	union reg_sequencereg0b98sx sequencereg0b98s1;
	union reg_sequencereg0b98sx sequencereg0b98s2;
	union reg_sequencereg0b99sx sequencereg0b99s0;
	union reg_sequencereg0b99sx sequencereg0b99s1;
	union reg_sequencereg0b99sx sequencereg0b99s2;
	union reg_sequencereg0b100sx sequencereg0b100s0;
	union reg_sequencereg0b100sx sequencereg0b100s1;
	union reg_sequencereg0b100sx sequencereg0b100s2;
	union reg_sequencereg0b101sx sequencereg0b101s0;
	union reg_sequencereg0b101sx sequencereg0b101s1;
	union reg_sequencereg0b101sx sequencereg0b101s2;
	union reg_sequencereg0b102sx sequencereg0b102s0;
	union reg_sequencereg0b102sx sequencereg0b102s1;
	union reg_sequencereg0b102sx sequencereg0b102s2;
	union reg_sequencereg0b103sx sequencereg0b103s0;
	union reg_sequencereg0b103sx sequencereg0b103s1;
	union reg_sequencereg0b103sx sequencereg0b103s2;
	union reg_sequencereg0b104sx sequencereg0b104s0;
	union reg_sequencereg0b104sx sequencereg0b104s1;
	union reg_sequencereg0b104sx sequencereg0b104s2;
	union reg_sequencereg0b105sx sequencereg0b105s0;
	union reg_sequencereg0b105sx sequencereg0b105s1;
	union reg_sequencereg0b105sx sequencereg0b105s2;
	union reg_sequencereg0b106sx sequencereg0b106s0;
	union reg_sequencereg0b106sx sequencereg0b106s1;
	union reg_sequencereg0b106sx sequencereg0b106s2;
	union reg_sequencereg0b107sx sequencereg0b107s0;
	union reg_sequencereg0b107sx sequencereg0b107s1;
	union reg_sequencereg0b107sx sequencereg0b107s2;
	union reg_sequencereg0b108sx sequencereg0b108s0;
	union reg_sequencereg0b108sx sequencereg0b108s1;
	union reg_sequencereg0b108sx sequencereg0b108s2;
	union reg_sequencereg0b109sx sequencereg0b109s0;
	union reg_sequencereg0b109sx sequencereg0b109s1;
	union reg_sequencereg0b109sx sequencereg0b109s2;
	union reg_sequencereg0b110sx sequencereg0b110s0;
	union reg_sequencereg0b110sx sequencereg0b110s1;
	union reg_sequencereg0b110sx sequencereg0b110s2;
	union reg_sequencereg0b111sx sequencereg0b111s0;
	union reg_sequencereg0b111sx sequencereg0b111s1;
	union reg_sequencereg0b111sx sequencereg0b111s2;
	union reg_sequencereg0b112sx sequencereg0b112s0;
	union reg_sequencereg0b112sx sequencereg0b112s1;
	union reg_sequencereg0b112sx sequencereg0b112s2;
	union reg_sequencereg0b113sx sequencereg0b113s0;
	union reg_sequencereg0b113sx sequencereg0b113s1;
	union reg_sequencereg0b113sx sequencereg0b113s2;
	union reg_sequencereg0b114sx sequencereg0b114s0;
	union reg_sequencereg0b114sx sequencereg0b114s1;
	union reg_sequencereg0b114sx sequencereg0b114s2;
	union reg_sequencereg0b115sx sequencereg0b115s0;
	union reg_sequencereg0b115sx sequencereg0b115s1;
	union reg_sequencereg0b115sx sequencereg0b115s2;
	union reg_sequencereg0b116sx sequencereg0b116s0;
	union reg_sequencereg0b116sx sequencereg0b116s1;
	union reg_sequencereg0b116sx sequencereg0b116s2;
	union reg_sequencereg0b117sx sequencereg0b117s0;
	union reg_sequencereg0b117sx sequencereg0b117s1;
	union reg_sequencereg0b117sx sequencereg0b117s2;
	union reg_sequencereg0b118sx sequencereg0b118s0;
	union reg_sequencereg0b118sx sequencereg0b118s1;
	union reg_sequencereg0b118sx sequencereg0b118s2;
	union reg_sequencereg0b119sx sequencereg0b119s0;
	union reg_sequencereg0b119sx sequencereg0b119s1;
	union reg_sequencereg0b119sx sequencereg0b119s2;
	union reg_sequencereg0b120sx sequencereg0b120s0;
	union reg_sequencereg0b120sx sequencereg0b120s1;
	union reg_sequencereg0b120sx sequencereg0b120s2;
	union reg_sequencereg0b121sx sequencereg0b121s0;
	union reg_sequencereg0b121sx sequencereg0b121s1;
	union reg_sequencereg0b121sx sequencereg0b121s2;
	union reg_sequencereg0b122sx sequencereg0b122s0;
	union reg_sequencereg0b122sx sequencereg0b122s1;
	union reg_sequencereg0b122sx sequencereg0b122s2;
	union reg_sequencereg0b123sx sequencereg0b123s0;
	union reg_sequencereg0b123sx sequencereg0b123s1;
	union reg_sequencereg0b123sx sequencereg0b123s2;
	union reg_sequencereg0b124sx sequencereg0b124s0;
	union reg_sequencereg0b124sx sequencereg0b124s1;
	union reg_sequencereg0b124sx sequencereg0b124s2;
	union reg_sequencereg0b125sx sequencereg0b125s0;
	union reg_sequencereg0b125sx sequencereg0b125s1;
	union reg_sequencereg0b125sx sequencereg0b125s2;
	union reg_sequencereg0b126sx sequencereg0b126s0;
	union reg_sequencereg0b126sx sequencereg0b126s1;
	union reg_sequencereg0b126sx sequencereg0b126s2;
	union reg_sequencereg0b127sx sequencereg0b127s0;
	union reg_sequencereg0b127sx sequencereg0b127s1;
	union reg_sequencereg0b127sx sequencereg0b127s2;
	union reg_sequencereg0b128sx sequencereg0b128s0;
	union reg_sequencereg0b128sx sequencereg0b128s1;
	union reg_sequencereg0b128sx sequencereg0b128s2;
	union reg_sequencereg0b129sx sequencereg0b129s0;
	union reg_sequencereg0b129sx sequencereg0b129s1;
	union reg_sequencereg0b129sx sequencereg0b129s2;
	union reg_sequencereg0b130sx sequencereg0b130s0;
	union reg_sequencereg0b130sx sequencereg0b130s1;
	union reg_sequencereg0b130sx sequencereg0b130s2;
	union reg_sequencereg0b131sx sequencereg0b131s0;
	union reg_sequencereg0b131sx sequencereg0b131s1;
	union reg_sequencereg0b131sx sequencereg0b131s2;
	union reg_sequencereg0b132sx sequencereg0b132s0;
	union reg_sequencereg0b132sx sequencereg0b132s1;
	union reg_sequencereg0b132sx sequencereg0b132s2;
	union reg_sequencereg0b133sx sequencereg0b133s0;
	union reg_sequencereg0b133sx sequencereg0b133s1;
	union reg_sequencereg0b133sx sequencereg0b133s2;
	union reg_sequencereg0b134sx sequencereg0b134s0;
	union reg_sequencereg0b134sx sequencereg0b134s1;
	union reg_sequencereg0b134sx sequencereg0b134s2;
	union reg_sequencereg0b135sx sequencereg0b135s0;
	union reg_sequencereg0b135sx sequencereg0b135s1;
	union reg_sequencereg0b135sx sequencereg0b135s2;
	union reg_sequencereg0b136sx sequencereg0b136s0;
	union reg_sequencereg0b136sx sequencereg0b136s1;
	union reg_sequencereg0b136sx sequencereg0b136s2;
	union reg_sequencereg0b137sx sequencereg0b137s0;
	union reg_sequencereg0b137sx sequencereg0b137s1;
	union reg_sequencereg0b137sx sequencereg0b137s2;
	union reg_sequencereg0b138sx sequencereg0b138s0;
	union reg_sequencereg0b138sx sequencereg0b138s1;
	union reg_sequencereg0b138sx sequencereg0b138s2;
	union reg_sequencereg0b139sx sequencereg0b139s0;
	union reg_sequencereg0b139sx sequencereg0b139s1;
	union reg_sequencereg0b139sx sequencereg0b139s2;
	union reg_sequencereg0b140sx sequencereg0b140s0;
	union reg_sequencereg0b140sx sequencereg0b140s1;
	union reg_sequencereg0b140sx sequencereg0b140s2;
	union reg_sequencereg0b141sx sequencereg0b141s0;
	union reg_sequencereg0b141sx sequencereg0b141s1;
	union reg_sequencereg0b141sx sequencereg0b141s2;
	union reg_sequencereg0b142sx sequencereg0b142s0;
	union reg_sequencereg0b142sx sequencereg0b142s1;
	union reg_sequencereg0b142sx sequencereg0b142s2;
	union reg_sequencereg0b143sx sequencereg0b143s0;
	union reg_sequencereg0b143sx sequencereg0b143s1;
	union reg_sequencereg0b143sx sequencereg0b143s2;
	union reg_sequencereg0b144sx sequencereg0b144s0;
	union reg_sequencereg0b144sx sequencereg0b144s1;
	union reg_sequencereg0b144sx sequencereg0b144s2;
	union reg_sequencereg0b145sx sequencereg0b145s0;
	union reg_sequencereg0b145sx sequencereg0b145s1;
	union reg_sequencereg0b145sx sequencereg0b145s2;
	union reg_sequencereg0b146sx sequencereg0b146s0;
	union reg_sequencereg0b146sx sequencereg0b146s1;
	union reg_sequencereg0b146sx sequencereg0b146s2;
	union reg_sequencereg0b147sx sequencereg0b147s0;
	union reg_sequencereg0b147sx sequencereg0b147s1;
	union reg_sequencereg0b147sx sequencereg0b147s2;
	union reg_sequencereg0b148sx sequencereg0b148s0;
	union reg_sequencereg0b148sx sequencereg0b148s1;
	union reg_sequencereg0b148sx sequencereg0b148s2;
	union reg_sequencereg0b149sx sequencereg0b149s0;
	union reg_sequencereg0b149sx sequencereg0b149s1;
	union reg_sequencereg0b149sx sequencereg0b149s2;
	union reg_sequencereg0b150sx sequencereg0b150s0;
	union reg_sequencereg0b150sx sequencereg0b150s1;
	union reg_sequencereg0b150sx sequencereg0b150s2;
	union reg_sequencereg0b151sx sequencereg0b151s0;
	union reg_sequencereg0b151sx sequencereg0b151s1;
	union reg_sequencereg0b151sx sequencereg0b151s2;
	union reg_sequencereg0b152sx sequencereg0b152s0;
	union reg_sequencereg0b152sx sequencereg0b152s1;
	union reg_sequencereg0b152sx sequencereg0b152s2;
	union reg_sequencereg0b153sx sequencereg0b153s0;
	union reg_sequencereg0b153sx sequencereg0b153s1;
	union reg_sequencereg0b153sx sequencereg0b153s2;
	union reg_sequencereg0b154sx sequencereg0b154s0;
	union reg_sequencereg0b154sx sequencereg0b154s1;
	union reg_sequencereg0b154sx sequencereg0b154s2;
	union reg_sequencereg0b155sx sequencereg0b155s0;
	union reg_sequencereg0b155sx sequencereg0b155s1;
	union reg_sequencereg0b155sx sequencereg0b155s2;
	union reg_sequencereg0b156sx sequencereg0b156s0;
	union reg_sequencereg0b156sx sequencereg0b156s1;
	union reg_sequencereg0b156sx sequencereg0b156s2;
	union reg_sequencereg0b157sx sequencereg0b157s0;
	union reg_sequencereg0b157sx sequencereg0b157s1;
	union reg_sequencereg0b157sx sequencereg0b157s2;
	union reg_sequencereg0b158sx sequencereg0b158s0;
	union reg_sequencereg0b158sx sequencereg0b158s1;
	union reg_sequencereg0b158sx sequencereg0b158s2;
	union reg_sequencereg0b159sx sequencereg0b159s0;
	union reg_sequencereg0b159sx sequencereg0b159s1;
	union reg_sequencereg0b159sx sequencereg0b159s2;
	union reg_sequencereg0b160sx sequencereg0b160s0;
	union reg_sequencereg0b160sx sequencereg0b160s1;
	union reg_sequencereg0b160sx sequencereg0b160s2;
	union reg_sequencereg0b161sx sequencereg0b161s0;
	union reg_sequencereg0b161sx sequencereg0b161s1;
	union reg_sequencereg0b161sx sequencereg0b161s2;
	union reg_sequencereg0b162sx sequencereg0b162s0;
	union reg_sequencereg0b162sx sequencereg0b162s1;
	union reg_sequencereg0b162sx sequencereg0b162s2;
	union reg_sequencereg0b163sx sequencereg0b163s0;
	union reg_sequencereg0b163sx sequencereg0b163s1;
	union reg_sequencereg0b163sx sequencereg0b163s2;
	union reg_sequencereg0b164sx sequencereg0b164s0;
	union reg_sequencereg0b164sx sequencereg0b164s1;
	union reg_sequencereg0b164sx sequencereg0b164s2;
	union reg_sequencereg0b165sx sequencereg0b165s0;
	union reg_sequencereg0b165sx sequencereg0b165s1;
	union reg_sequencereg0b165sx sequencereg0b165s2;
	union reg_sequencereg0b166sx sequencereg0b166s0;
	union reg_sequencereg0b166sx sequencereg0b166s1;
	union reg_sequencereg0b166sx sequencereg0b166s2;
	union reg_sequencereg0b167sx sequencereg0b167s0;
	union reg_sequencereg0b167sx sequencereg0b167s1;
	union reg_sequencereg0b167sx sequencereg0b167s2;
	union reg_sequencereg0b168sx sequencereg0b168s0;
	union reg_sequencereg0b168sx sequencereg0b168s1;
	union reg_sequencereg0b168sx sequencereg0b168s2;
	union reg_sequencereg0b169sx sequencereg0b169s0;
	union reg_sequencereg0b169sx sequencereg0b169s1;
	union reg_sequencereg0b169sx sequencereg0b169s2;
	union reg_sequencereg0b170sx sequencereg0b170s0;
	union reg_sequencereg0b170sx sequencereg0b170s1;
	union reg_sequencereg0b170sx sequencereg0b170s2;
	union reg_sequencereg0b171sx sequencereg0b171s0;
	union reg_sequencereg0b171sx sequencereg0b171s1;
	union reg_sequencereg0b171sx sequencereg0b171s2;
	union reg_sequencereg0b172sx sequencereg0b172s0;
	union reg_sequencereg0b172sx sequencereg0b172s1;
	union reg_sequencereg0b172sx sequencereg0b172s2;
	union reg_sequencereg0b173sx sequencereg0b173s0;
	union reg_sequencereg0b173sx sequencereg0b173s1;
	union reg_sequencereg0b173sx sequencereg0b173s2;
	union reg_sequencereg0b174sx sequencereg0b174s0;
	union reg_sequencereg0b174sx sequencereg0b174s1;
	union reg_sequencereg0b174sx sequencereg0b174s2;
	union reg_sequencereg0b175sx sequencereg0b175s0;
	union reg_sequencereg0b175sx sequencereg0b175s1;
	union reg_sequencereg0b175sx sequencereg0b175s2;
	union reg_sequencereg0b176sx sequencereg0b176s0;
	union reg_sequencereg0b176sx sequencereg0b176s1;
	union reg_sequencereg0b176sx sequencereg0b176s2;
	union reg_sequencereg0b177sx sequencereg0b177s0;
	union reg_sequencereg0b177sx sequencereg0b177s1;
	union reg_sequencereg0b177sx sequencereg0b177s2;
	union reg_sequencereg0b178sx sequencereg0b178s0;
	union reg_sequencereg0b178sx sequencereg0b178s1;
	union reg_sequencereg0b178sx sequencereg0b178s2;
	union reg_sequencereg0b179sx sequencereg0b179s0;
	union reg_sequencereg0b179sx sequencereg0b179s1;
	union reg_sequencereg0b179sx sequencereg0b179s2;
	union reg_sequencereg0b180sx sequencereg0b180s0;
	union reg_sequencereg0b180sx sequencereg0b180s1;
	union reg_sequencereg0b180sx sequencereg0b180s2;
	union reg_sequencereg0b181sx sequencereg0b181s0;
	union reg_sequencereg0b181sx sequencereg0b181s1;
	union reg_sequencereg0b181sx sequencereg0b181s2;
	union reg_sequencereg0b182sx sequencereg0b182s0;
	union reg_sequencereg0b182sx sequencereg0b182s1;
	union reg_sequencereg0b182sx sequencereg0b182s2;
	union reg_sequencereg0b183sx sequencereg0b183s0;
	union reg_sequencereg0b183sx sequencereg0b183s1;
	union reg_sequencereg0b183sx sequencereg0b183s2;
	union reg_sequencereg0b184sx sequencereg0b184s0;
	union reg_sequencereg0b184sx sequencereg0b184s1;
	union reg_sequencereg0b184sx sequencereg0b184s2;
	union reg_sequencereg0b185sx sequencereg0b185s0;
	union reg_sequencereg0b185sx sequencereg0b185s1;
	union reg_sequencereg0b185sx sequencereg0b185s2;
	union reg_sequencereg0b186sx sequencereg0b186s0;
	union reg_sequencereg0b186sx sequencereg0b186s1;
	union reg_sequencereg0b186sx sequencereg0b186s2;
	union reg_sequencereg0b187sx sequencereg0b187s0;
	union reg_sequencereg0b187sx sequencereg0b187s1;
	union reg_sequencereg0b187sx sequencereg0b187s2;
	union reg_sequencereg0b188sx sequencereg0b188s0;
	union reg_sequencereg0b188sx sequencereg0b188s1;
	union reg_sequencereg0b188sx sequencereg0b188s2;
	union reg_sequencereg0b189sx sequencereg0b189s0;
	union reg_sequencereg0b189sx sequencereg0b189s1;
	union reg_sequencereg0b189sx sequencereg0b189s2;
	union reg_sequencereg0b190sx sequencereg0b190s0;
	union reg_sequencereg0b190sx sequencereg0b190s1;
	union reg_sequencereg0b190sx sequencereg0b190s2;
	union reg_sequencereg0b191sx sequencereg0b191s0;
	union reg_sequencereg0b191sx sequencereg0b191s1;
	union reg_sequencereg0b191sx sequencereg0b191s2;
	union reg_sequencereg0b192sx sequencereg0b192s0;
	union reg_sequencereg0b192sx sequencereg0b192s1;
	union reg_sequencereg0b192sx sequencereg0b192s2;
	union reg_sequencereg0b193sx sequencereg0b193s0;
	union reg_sequencereg0b193sx sequencereg0b193s1;
	union reg_sequencereg0b193sx sequencereg0b193s2;
	union reg_sequencereg0b194sx sequencereg0b194s0;
	union reg_sequencereg0b194sx sequencereg0b194s1;
	union reg_sequencereg0b194sx sequencereg0b194s2;
	union reg_sequencereg0b195sx sequencereg0b195s0;
	union reg_sequencereg0b195sx sequencereg0b195s1;
	union reg_sequencereg0b195sx sequencereg0b195s2;
	union reg_sequencereg0b196sx sequencereg0b196s0;
	union reg_sequencereg0b196sx sequencereg0b196s1;
	union reg_sequencereg0b196sx sequencereg0b196s2;
	union reg_sequencereg0b197sx sequencereg0b197s0;
	union reg_sequencereg0b197sx sequencereg0b197s1;
	union reg_sequencereg0b197sx sequencereg0b197s2;
	union reg_sequencereg0b198sx sequencereg0b198s0;
	union reg_sequencereg0b198sx sequencereg0b198s1;
	union reg_sequencereg0b198sx sequencereg0b198s2;
	union reg_sequencereg0b199sx sequencereg0b199s0;
	union reg_sequencereg0b199sx sequencereg0b199s1;
	union reg_sequencereg0b199sx sequencereg0b199s2;
	union reg_sequencereg0b200sx sequencereg0b200s0;
	union reg_sequencereg0b200sx sequencereg0b200s1;
	union reg_sequencereg0b200sx sequencereg0b200s2;
	union reg_sequencereg0b201sx sequencereg0b201s0;
	union reg_sequencereg0b201sx sequencereg0b201s1;
	union reg_sequencereg0b201sx sequencereg0b201s2;
	union reg_sequencereg0b202sx sequencereg0b202s0;
	union reg_sequencereg0b202sx sequencereg0b202s1;
	union reg_sequencereg0b202sx sequencereg0b202s2;
	union reg_sequencereg0b203sx sequencereg0b203s0;
	union reg_sequencereg0b203sx sequencereg0b203s1;
	union reg_sequencereg0b203sx sequencereg0b203s2;
	union reg_sequencereg0b204sx sequencereg0b204s0;
	union reg_sequencereg0b204sx sequencereg0b204s1;
	union reg_sequencereg0b204sx sequencereg0b204s2;
	union reg_sequencereg0b205sx sequencereg0b205s0;
	union reg_sequencereg0b205sx sequencereg0b205s1;
	union reg_sequencereg0b205sx sequencereg0b205s2;
	union reg_sequencereg0b206sx sequencereg0b206s0;
	union reg_sequencereg0b206sx sequencereg0b206s1;
	union reg_sequencereg0b206sx sequencereg0b206s2;
	union reg_sequencereg0b207sx sequencereg0b207s0;
	union reg_sequencereg0b207sx sequencereg0b207s1;
	union reg_sequencereg0b207sx sequencereg0b207s2;
	union reg_sequencereg0b208sx sequencereg0b208s0;
	union reg_sequencereg0b208sx sequencereg0b208s1;
	union reg_sequencereg0b208sx sequencereg0b208s2;
	union reg_sequencereg0b209sx sequencereg0b209s0;
	union reg_sequencereg0b209sx sequencereg0b209s1;
	union reg_sequencereg0b209sx sequencereg0b209s2;
	union reg_sequencereg0b210sx sequencereg0b210s0;
	union reg_sequencereg0b210sx sequencereg0b210s1;
	union reg_sequencereg0b210sx sequencereg0b210s2;
	union reg_sequencereg0b211sx sequencereg0b211s0;
	union reg_sequencereg0b211sx sequencereg0b211s1;
	union reg_sequencereg0b211sx sequencereg0b211s2;
	union reg_sequencereg0b212sx sequencereg0b212s0;
	union reg_sequencereg0b212sx sequencereg0b212s1;
	union reg_sequencereg0b212sx sequencereg0b212s2;
	union reg_sequencereg0b213sx sequencereg0b213s0;
	union reg_sequencereg0b213sx sequencereg0b213s1;
	union reg_sequencereg0b213sx sequencereg0b213s2;
	union reg_sequencereg0b214sx sequencereg0b214s0;
	union reg_sequencereg0b214sx sequencereg0b214s1;
	union reg_sequencereg0b214sx sequencereg0b214s2;
	union reg_sequencereg0b215sx sequencereg0b215s0;
	union reg_sequencereg0b215sx sequencereg0b215s1;
	union reg_sequencereg0b215sx sequencereg0b215s2;
	union reg_sequencereg0b216sx sequencereg0b216s0;
	union reg_sequencereg0b216sx sequencereg0b216s1;
	union reg_sequencereg0b216sx sequencereg0b216s2;
	union reg_sequencereg0b217sx sequencereg0b217s0;
	union reg_sequencereg0b217sx sequencereg0b217s1;
	union reg_sequencereg0b217sx sequencereg0b217s2;
	union reg_sequencereg0b218sx sequencereg0b218s0;
	union reg_sequencereg0b218sx sequencereg0b218s1;
	union reg_sequencereg0b218sx sequencereg0b218s2;
	union reg_sequencereg0b219sx sequencereg0b219s0;
	union reg_sequencereg0b219sx sequencereg0b219s1;
	union reg_sequencereg0b219sx sequencereg0b219s2;
	union reg_sequencereg0b220sx sequencereg0b220s0;
	union reg_sequencereg0b220sx sequencereg0b220s1;
	union reg_sequencereg0b220sx sequencereg0b220s2;
	union reg_sequencereg0b221sx sequencereg0b221s0;
	union reg_sequencereg0b221sx sequencereg0b221s1;
	union reg_sequencereg0b221sx sequencereg0b221s2;
	union reg_sequencereg0b222sx sequencereg0b222s0;
	union reg_sequencereg0b222sx sequencereg0b222s1;
	union reg_sequencereg0b222sx sequencereg0b222s2;
	union reg_sequencereg0b223sx sequencereg0b223s0;
	union reg_sequencereg0b223sx sequencereg0b223s1;
	union reg_sequencereg0b223sx sequencereg0b223s2;
	union reg_sequencereg0b224sx sequencereg0b224s0;
	union reg_sequencereg0b224sx sequencereg0b224s1;
	union reg_sequencereg0b224sx sequencereg0b224s2;
	union reg_sequencereg0b225sx sequencereg0b225s0;
	union reg_sequencereg0b225sx sequencereg0b225s1;
	union reg_sequencereg0b225sx sequencereg0b225s2;
	union reg_sequencereg0b226sx sequencereg0b226s0;
	union reg_sequencereg0b226sx sequencereg0b226s1;
	union reg_sequencereg0b226sx sequencereg0b226s2;
	union reg_sequencereg0b227sx sequencereg0b227s0;
	union reg_sequencereg0b227sx sequencereg0b227s1;
	union reg_sequencereg0b227sx sequencereg0b227s2;
	union reg_sequencereg0b228sx sequencereg0b228s0;
	union reg_sequencereg0b228sx sequencereg0b228s1;
	union reg_sequencereg0b228sx sequencereg0b228s2;
	union reg_sequencereg0b229sx sequencereg0b229s0;
	union reg_sequencereg0b229sx sequencereg0b229s1;
	union reg_sequencereg0b229sx sequencereg0b229s2;
	union reg_sequencereg0b230sx sequencereg0b230s0;
	union reg_sequencereg0b230sx sequencereg0b230s1;
	union reg_sequencereg0b230sx sequencereg0b230s2;
	union reg_sequencereg0b231sx sequencereg0b231s0;
	union reg_sequencereg0b231sx sequencereg0b231s1;
	union reg_sequencereg0b231sx sequencereg0b231s2;
	union reg_sequencereg0b232sx sequencereg0b232s0;
	union reg_sequencereg0b232sx sequencereg0b232s1;
	union reg_sequencereg0b232sx sequencereg0b232s2;
	union reg_sequencereg0b233sx sequencereg0b233s0;
	union reg_sequencereg0b233sx sequencereg0b233s1;
	union reg_sequencereg0b233sx sequencereg0b233s2;
	union reg_sequencereg0b234sx sequencereg0b234s0;
	union reg_sequencereg0b234sx sequencereg0b234s1;
	union reg_sequencereg0b234sx sequencereg0b234s2;
	union reg_sequencereg0b235sx sequencereg0b235s0;
	union reg_sequencereg0b235sx sequencereg0b235s1;
	union reg_sequencereg0b235sx sequencereg0b235s2;
	union reg_sequencereg0b236sx sequencereg0b236s0;
	union reg_sequencereg0b236sx sequencereg0b236s1;
	union reg_sequencereg0b236sx sequencereg0b236s2;
	union reg_sequencereg0b237sx sequencereg0b237s0;
	union reg_sequencereg0b237sx sequencereg0b237s1;
	union reg_sequencereg0b237sx sequencereg0b237s2;
	union reg_sequencereg0b238sx sequencereg0b238s0;
	union reg_sequencereg0b238sx sequencereg0b238s1;
	union reg_sequencereg0b238sx sequencereg0b238s2;
	union reg_sequencereg0b239sx sequencereg0b239s0;
	union reg_sequencereg0b239sx sequencereg0b239s1;
	union reg_sequencereg0b239sx sequencereg0b239s2;
	union reg_sequencereg0b240sx sequencereg0b240s0;
	union reg_sequencereg0b240sx sequencereg0b240s1;
	union reg_sequencereg0b240sx sequencereg0b240s2;
	union reg_sequencereg0b241sx sequencereg0b241s0;
	union reg_sequencereg0b241sx sequencereg0b241s1;
	union reg_sequencereg0b241sx sequencereg0b241s2;
	union reg_sequencereg0b242sx sequencereg0b242s0;
	union reg_sequencereg0b242sx sequencereg0b242s1;
	union reg_sequencereg0b242sx sequencereg0b242s2;
	union reg_sequencereg0b243sx sequencereg0b243s0;
	union reg_sequencereg0b243sx sequencereg0b243s1;
	union reg_sequencereg0b243sx sequencereg0b243s2;
	union reg_sequencereg0b244sx sequencereg0b244s0;
	union reg_sequencereg0b244sx sequencereg0b244s1;
	union reg_sequencereg0b244sx sequencereg0b244s2;
	union reg_sequencereg0b245sx sequencereg0b245s0;
	union reg_sequencereg0b245sx sequencereg0b245s1;
	union reg_sequencereg0b245sx sequencereg0b245s2;
	union reg_sequencereg0b246sx sequencereg0b246s0;
	union reg_sequencereg0b246sx sequencereg0b246s1;
	union reg_sequencereg0b246sx sequencereg0b246s2;
	union reg_sequencereg0b247sx sequencereg0b247s0;
	union reg_sequencereg0b247sx sequencereg0b247s1;
	union reg_sequencereg0b247sx sequencereg0b247s2;
	union reg_sequencereg0b248sx sequencereg0b248s0;
	union reg_sequencereg0b248sx sequencereg0b248s1;
	union reg_sequencereg0b248sx sequencereg0b248s2;
	union reg_sequencereg0b249sx sequencereg0b249s0;
	union reg_sequencereg0b249sx sequencereg0b249s1;
	union reg_sequencereg0b249sx sequencereg0b249s2;
	union reg_sequencereg0b250sx sequencereg0b250s0;
	union reg_sequencereg0b250sx sequencereg0b250s1;
	union reg_sequencereg0b250sx sequencereg0b250s2;
	union reg_sequencereg0b251sx sequencereg0b251s0;
	union reg_sequencereg0b251sx sequencereg0b251s1;
	union reg_sequencereg0b251sx sequencereg0b251s2;
	union reg_sequencereg0b252sx sequencereg0b252s0;
	union reg_sequencereg0b252sx sequencereg0b252s1;
	union reg_sequencereg0b252sx sequencereg0b252s2;
	union reg_sequencereg0b253sx sequencereg0b253s0;
	union reg_sequencereg0b253sx sequencereg0b253s1;
	union reg_sequencereg0b253sx sequencereg0b253s2;
	union reg_sequencereg0b254sx sequencereg0b254s0;
	union reg_sequencereg0b254sx sequencereg0b254s1;
	union reg_sequencereg0b254sx sequencereg0b254s2;
	union reg_sequencereg0b255sx sequencereg0b255s0;
	union reg_sequencereg0b255sx sequencereg0b255s1;
	union reg_sequencereg0b255sx sequencereg0b255s2;
	volatile uint16_t reservred0[1235];
	union reg_seq0bgpr1 seq0bgpr1_p0;
	union reg_seq0bgpr2 seq0bgpr2_p0;
	union reg_seq0bgpr3 seq0bgpr3_p0;
	union reg_seq0bgpr4 seq0bgpr4_p0;
	union reg_seq0bgpr5 seq0bgpr5_p0;
	union reg_seq0bgpr6 seq0bgpr6_p0;
	union reg_seq0bgpr7 seq0bgpr7_p0;
	union reg_seq0bgpr8 seq0bgpr8_p0;
	union reg_seq0bgpr9 seq0bgpr9_p0;
	union reg_seq0bgpr10 seq0bgpr10_p0;
	union reg_seq0bgpr11 seq0bgpr11_p0;
	union reg_seq0bgpr12 seq0bgpr12_p0;
	union reg_seq0bgpr13 seq0bgpr13_p0;
	union reg_seq0bgpr14 seq0bgpr14_p0;
	union reg_seq0bgpr15 seq0bgpr15_p0;
	volatile uint16_t reservred1[224];
	union reg_seq0bdly0 seq0bdly0_p0;
	union reg_seq0bdly1 seq0bdly1_p0;
	union reg_seq0bdly2 seq0bdly2_p0;
	union reg_seq0bdly3 seq0bdly3_p0;
	union reg_seq0bdly4 seq0bdly4_p0;
	union reg_seq0bdly5 seq0bdly5_p0;
	union reg_seq0bdly6 seq0bdly6_p0;
	union reg_seq0bdly7 seq0bdly7_p0;
	volatile uint16_t reservred2[7];
	union reg_seq0bfixedaddrbits seq0bfixedaddrbits;
	volatile uint16_t reservred3[1048321];
	union reg_seq0bgpr1 seq0bgpr1_p1;
	union reg_seq0bgpr2 seq0bgpr2_p1;
	union reg_seq0bgpr3 seq0bgpr3_p1;
	union reg_seq0bgpr4 seq0bgpr4_p1;
	union reg_seq0bgpr5 seq0bgpr5_p1;
	union reg_seq0bgpr6 seq0bgpr6_p1;
	union reg_seq0bgpr7 seq0bgpr7_p1;
	union reg_seq0bgpr8 seq0bgpr8_p1;
	union reg_seq0bgpr9 seq0bgpr9_p1;
	union reg_seq0bgpr10 seq0bgpr10_p1;
	union reg_seq0bgpr11 seq0bgpr11_p1;
	union reg_seq0bgpr12 seq0bgpr12_p1;
	union reg_seq0bgpr13 seq0bgpr13_p1;
	union reg_seq0bgpr14 seq0bgpr14_p1;
	union reg_seq0bgpr15 seq0bgpr15_p1;
	volatile uint16_t reservred4[224];
	union reg_seq0bdly0 seq0bdly0_p1;
	union reg_seq0bdly1 seq0bdly1_p1;
	union reg_seq0bdly2 seq0bdly2_p1;
	union reg_seq0bdly3 seq0bdly3_p1;
	union reg_seq0bdly4 seq0bdly4_p1;
	union reg_seq0bdly5 seq0bdly5_p1;
	union reg_seq0bdly6 seq0bdly6_p1;
	union reg_seq0bdly7 seq0bdly7_p1;
};

/**
 * DWC_DDRPHYA_DRTUBj Registers struct, direct mapping to hardware address.
 * so can operate DRTUB register by struct pointer
 */
struct reg_drtub_top {
	union reg_pieveccfg pieveccfg;
	union reg_pieinitvecsel pieinitvecsel;
	union reg_pieinitvecsel pieinitvecselb;
	union reg_pieinitvecsel pieinitvecselc;
	union reg_dctshadowregs dctshadowregs;
	volatile uint16_t reservred0;
	union reg_pieveccfg pieveccfg1;
	union reg_pieveccfg pieveccfg2;
	volatile uint16_t reservred1[40];
	union reg_dctwriteonlyshadow dctwriteonlyshadow;
	volatile uint16_t reservred2;
	union reg_uctwriteonly uctwriteonly;
	union reg_uctwriteprot uctwriteprot;
	union reg_uctdatwriteonly uctdatwriteonly;
	union reg_uctdatwriteprot uctdatwriteprot;
	union reg_uctlerr uctlerr;
	volatile uint16_t reservred3[73];
	union reg_ucclkhclkenables ucclkhclkenables;
	volatile uint16_t reservred4;
	union reg_arceccindications arceccindications;
	union reg_arciccmsberrctr arciccmsberrctr;
	union reg_arcdccmsberrctr arcdccmsberrctr;
	union reg_arcsbctrenables arcsbctrenables;
	union reg_arcpmueccctl arcpmueccctl;
	volatile uint16_t reservred5;
	union reg_startdccmclear startdccmclear;
	union reg_dccmclearrunning dccmclearrunning;
	volatile uint16_t reservred6[99];
	union reg_custpubrev custpubrev;
	union reg_pubrev pubrev;
	volatile uint16_t reservred7;
	union reg_dfifreqxlatx dfifreqxlat0;
	union reg_dfifreqxlatx dfifreqxlat1;
	union reg_dfifreqxlatx dfifreqxlat2;
	union reg_dfifreqxlatx dfifreqxlat3;
	union reg_dfifreqxlatx dfifreqxlat4;
	union reg_dfifreqxlatx dfifreqxlat5;
	union reg_dfifreqxlatx dfifreqxlat6;
	union reg_dfifreqxlatx dfifreqxlat7;
	union reg_dfifreqxlatx dfifreqxlat8;
	union reg_dfifreqxlatx dfifreqxlat9;
	union reg_dfifreqxlatx dfifreqxlat10;
	union reg_dfifreqxlatx dfifreqxlat11;
	union reg_dfifreqxlatx dfifreqxlat12;
	union reg_dfifreqxlatx dfifreqxlat13;
	union reg_dfifreqxlatx dfifreqxlat14;
	union reg_dfifreqxlatx dfifreqxlat15;
	union reg_psdmabase psdmabase;
	union reg_psdmaoffset psdmaoffset;
	union reg_psdmalen psdmalen;
	union reg_psdmastatus psdmastatus;
	union reg_psdmactrl psdmactrl;
	union reg_psdmaparityinvert psdmaparityinvert;
	volatile uint16_t reservred8[2];
	union reg_psdmaxlatoffsetx psdmaxlatoffset0;
	union reg_psdmaxlatoffsetx psdmaxlatoffset1;
	union reg_psdmaxlatoffsetx psdmaxlatoffset2;
	union reg_psdmaxlatoffsetx psdmaxlatoffset3;
	union reg_psdmaxlatlenx psdmaxlatlen0;
	union reg_psdmaxlatlenx psdmaxlatlen1;
	union reg_psdmaxlatlenx psdmaxlatlen2;
	union reg_psdmaxlatlenx psdmaxlatlen3;
	union reg_psdmaxlatbasex psdmaxlatbase0;
	union reg_psdmaxlatbasex psdmaxlatbase1;
	union reg_psdmaxlatbasex psdmaxlatbase2;
	union reg_psdmaxlatbasex psdmaxlatbase3;
	union reg_psdmaxlatbasex psdmaxlatbase4;
	union reg_psdmaxlatbasex psdmaxlatbase5;
	union reg_psdmaxlatbasex psdmaxlatbase6;
	union reg_psdmaxlatbasex psdmaxlatbase7;
	union reg_psdmaxlatbasex psdmaxlatbase8;
	union reg_psdmaxlatbasex psdmaxlatbase9;
	union reg_psdmaxlatbasex psdmaxlatbase10;
	union reg_psdmaxlatbasex psdmaxlatbase11;
	union reg_psdmaxlatbasex psdmaxlatbase12;
	union reg_psdmaxlatbasex psdmaxlatbase13;
	union reg_psdmaxlatbasex psdmaxlatbase14;
	union reg_psdmaxlatbasex psdmaxlatbase15;
	union reg_psdmahalfspeed psdmahalfspeed;
	union reg_psdmaramsize psdmaramsize;
};

/**
 * DWC_DDRPHYA_APBONLYj Registers struct, direct mapping to hardware address.
 * so can operate APBONL register by struct pointer
 */
struct reg_apbonly_top {
	union reg_microcontmuxsel microcontmuxsel;
	union reg_contexttomicro contexttomicro;
	union reg_externalahbreset externalahbreset;
	// union reg_tdrdisable tdrdisable;
	volatile uint16_t reservred;
	union reg_uctshadowregs uctshadowregs;
	volatile uint16_t reservred0[43];
	union reg_dctwriteonly dctwriteonly;
	union reg_dctwriteprot dctwriteprot;
	union reg_uctwriteonlyshadow uctwriteonlyshadow;
	volatile uint16_t reservred1;
	union reg_uctdatwriteonlyshadow uctdatwriteonlyshadow;
	union reg_nevergatecsrclock nevergatecsrclock;
	union reg_nevergateaccsrclock nevergateaccsrclock;
	union reg_dficfgrddatavalidticks dficfgrddatavalidticks;
	volatile uint16_t reservred2[97];
	union reg_microreset microreset;
	volatile uint16_t reservred3[77];
	union reg_sequenceroverride sequenceroverride;
	volatile uint16_t reservred4[18];
	union reg_dfiinitcompleteshadow dfiinitcompleteshadow;
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#endif  // SNPS_DDRPHY_REG_H_
