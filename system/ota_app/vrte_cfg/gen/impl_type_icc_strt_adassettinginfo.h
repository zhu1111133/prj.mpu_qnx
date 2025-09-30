#ifndef IMPL_TYPE_ICC_STRT_ADASSETTINGINFO_H
#define IMPL_TYPE_ICC_STRT_ADASSETTINGINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_adassettinginfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_enum_aebsettingst.h"
#include "impl_type_icc_enum_amapsettingst.h"
#include "impl_type_icc_enum_apasettingst.h"
#include "impl_type_icc_enum_bsdsettingst.h"
#include "impl_type_icc_enum_dowsettingst.h"
#include "impl_type_icc_enum_drivingvoiceremindsettingst.h"
#include "impl_type_icc_enum_elksettingst.h"
#include "impl_type_icc_enum_esasettingst.h"
#include "impl_type_icc_enum_fctawarntype.h"
#include "impl_type_icc_enum_fcwsettingst.h"
#include "impl_type_icc_enum_fcwwarndistance.h"
#include "impl_type_icc_enum_fsracruisespdmod.h"
#include "impl_type_icc_enum_fsracruisespdoffsetmod.h"
#include "impl_type_icc_enum_fsracruisespdoffsetpercent.h"
#include "impl_type_icc_enum_fsracruisespdoffsetspd.h"
#include "impl_type_icc_enum_fsraspdsetmod.h"
#include "impl_type_icc_enum_hodwarnsettingst.h"
#include "impl_type_icc_enum_hpasettingst.h"
#include "impl_type_icc_enum_icaenablebtnsts.h"
#include "impl_type_icc_enum_islicruisespdabdoffset.h"
#include "impl_type_icc_enum_islicruisespdreloffset.h"
#include "impl_type_icc_enum_islispdoffsetmod.h"
#include "impl_type_icc_enum_isliwarnmod.h"
#include "impl_type_icc_enum_ldwwarntype.h"
#include "impl_type_icc_enum_lkssettingst.h"
#include "impl_type_icc_enum_nopenablebtnsts.h"
#include "impl_type_icc_enum_noplanechangemod.h"
#include "impl_type_icc_enum_noplanechangestyle.h"
#include "impl_type_icc_enum_noplanechangewarntype.h"
#include "impl_type_icc_enum_nrasettingst.h"
#include "impl_type_icc_enum_rctawarntype.h"
#include "impl_type_icc_enum_u_nopenablebtnsts.h"
#include "impl_type_icc_enum_voiceremindsettingmode.h"
#include "impl_type_icc_enum_voiceremindsettingst.h"
#include "impl_type_icc_enum_vpasettingst.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 37, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_Strt_ADASSettingInfo = struct ICC_Strt_ADASSettingInfo {
                                    ICC_enum_ICAEnableBtnSts m_ICAEnableBtnSts;
                                    ICC_enum_FSRASpdSetMod m_FSRASpdSetMod;
                                    ICC_enum_FSRACruiseSpdMod m_FSRACruiseSpdMod;
                                    ICC_enum_FSRACruiseSpdOffsetMod m_FSRACruiseSpdOffsetMod;
                                    ICC_enum_FSRACruiseSpdOffsetSpd m_FSRACruiseSpdOffsetSpd;
                                    ICC_enum_FSRACruiseSpdOffsetPercent m_FSRACruiseSpdOffsetPercent;
                                    ICC_enum_ISLIWarnMod m_ISLIWarnMod;
                                    ICC_enum_ISLISpdOffsetMod m_ISLISpdOffsetMod;
                                    ICC_enum_ISLICruiseSpdRelOffset m_ISLICruiseSpdRelOffset;
                                    ICC_enum_ISLICruiseSpdAbdOffset m_ISLICruiseSpdAbdOffset;
                                    ICC_enum_FCWWarnDistance m_FCWWarnDistance;
                                    ICC_enum_FCWSettingSt m_FCWSettingSt;
                                    ICC_enum_AEBSettingSt m_AEBSettingSt;
                                    ICC_enum_LKSSettingSt m_LKSSettingSt;
                                    ICC_enum_LDWWarnType m_LDWWarnType;
                                    ICC_enum_ELKSettingSt m_ELKSettingSt;
                                    ICC_enum_BSDSettingSt m_BSDSettingSt;
                                    ICC_enum_DOWSettingSt m_DOWSettingSt;
                                    ICC_enum_HODWarnSettingSt m_HODWarnSettingSt;
                                    ICC_enum_FCTAWarnType m_FCTAWarnType;
                                    ICC_enum_RCTAWarnType m_RCTAWarnType;
                                    ICC_enum_ESASettingSt m_ESASettingSt;
                                    ICC_enum_AMAPSettingSt m_AMAPSettingSt;
                                    ICC_enum_NOPEnableBtnSts m_NOPEnableBtnSts;
                                    ICC_enum_VoiceRemindSettingMode m_VoiceRemindSettingMode;
                                    ICC_enum_NOPLaneChangeStyle m_NOPLaneChangeStyle;
                                    ICC_enum_NOPLaneChangeMod m_NOPLaneChangeMod;
                                    ICC_enum_NOPLaneChangeWarnType m_NOPLaneChangeWarnType;
                                    ICC_enum_U_NOPEnableBtnSts m_U_NOPEnableBtnSts;
                                    ICC_enum_HPASettingSt m_HPASettingSt;
                                    ICC_enum_VPASettingSt m_VPASettingSt;
                                    ICC_enum_APASettingSt m_APASettingSt;
                                    ICC_enum_VoiceRemindSettingSt m_VoiceRemindSettingSt;
                                    ICC_enum_DrivingVoiceRemindSettingSt m_DrivingVoiceRemindSettingSt;
                                    ICC_enum_NRASettingSt m_NRASettingSt;
                                  };

#endif

