/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file stl_eventid.h
 *
 * @NO{S05E03C01}
 * @ASIL{B}
 */
#ifndef STL_EVENTID_H
#define STL_EVENTID_H

enum stl_eventid {
	EventIdXtstl_winrotErr = 101,
	EventIdXtstl_icachewaysErr,
	EventIdXtstl_icacheprotiram0Err,
	EventIdXtstl_itagprotiram0Err,
	EventIdXtstl_dcachewaysErr,
	EventIdXtstl_iramprotErr,
	EventIdXtstl_dcacheb0protErr,
	EventIdXtstl_dcacheb1protErr,
	EventIdXtstl_dtagprotErr,
	EventIdXtstl_dramprot0Err,
	EventIdXtstl_loadstore0Err,
	EventIdXtstl_sg0Err,
	EventIdXtstl_sgeccenc0Err,
	EventIdXtstl_dramprot1Err,
	EventIdXtstl_loadstore1Err,
	EventIdXtstl_sg1Err,
	EventIdXtstl_sgeccenc1Err,
	EventIdXtstl_externintErr,
	EventIdXtstl_instfetchErr,
	EventIdXtstl_srErr,
	EventIdXtstl_erErr,
	EventIdXtstl_iramloadstoreErr,
	EventIdXtstl_iram0l32rErr,
	EventIdXtstl_regfileloadstore0Err,
	EventIdXtstl_regfileloadstore1Err,
	EventIdXtstl_idma0Err,
	EventIdXtstl_idmaeccenc0Err,
	EventIdXtstl_idma1Err,
	EventIdXtstl_idmaeccenc1Err,
	EventIdXtstl_mpuErr,
	EventIdXtstl_mpuentryErr,
	EventIdXtstl_dspvq8allnoDspOptsErr,
	EventIdXtstl_csrparityErr,
	EventIdXtstl_wwdtErr,
	EventIdXtstl_hbwwdtkeyregcheckErr,
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	EventIdXtstl_versionErr,
	EventIdXtstl_ar_reg_csrparityErr,
	EventIdXtstl_vec_reg_csrparityErr,
#endif
	EventIdXtstl_Max,
};

#endif //STL_EVENTID_H
