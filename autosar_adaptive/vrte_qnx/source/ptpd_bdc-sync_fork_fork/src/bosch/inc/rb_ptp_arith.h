//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2024] ETAS GmbH and Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the
// communication of its contents to others without express authorization is
// prohibited. Offenders will be held liable for the payment of damages. All
// rights reserved in the event of the grant of a patent, utility model or
// design.
//==============================================================================================

#ifndef RB_PTP_ARITH_H
#define RB_PTP_ARITH_H

#include "rb_ptp_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Algorithm to add two timestamps.
 * @details
 * This function enables the user to add two timestamps. The timestamps
 * have sign as well. Hence as per the sign, the addition/subtraction shall be
 * performed.
 * @param[in]  timeStampIn1             First Timestamp operand.
 * @param[in]  timeStampIn2             Second Timestamp operand.
 * @param[out] timeStampResultOut       The result is of the operation is
 * updated here.
 * @return None.
 */
void Rb_PtpCalculateTimeSum(const Rb_PtpSignedTimeStampType *timeStampIn1,
                            const Rb_PtpSignedTimeStampType *timeStampIn2,
                            Rb_PtpSignedTimeStampType *timeStampResultOut);

/** @brief Algorithm to subtract two timestamps.
 * @details
 * This function enables the user to subtract two timestamps.
 * @param[in]  timeStampIn1             First Timestamp operand.
 * @param[in]  timeStampIn2             Second Timestamp operand.
 * @param[out] timeStampResultOut       The result is of the operation is
 * updated here.
 * @return None.
 */
void Rb_PtpCalculateTimeDiff(const Rb_PtpSignedTimeStampType *timeStampIn1,
                             const Rb_PtpSignedTimeStampType *timeStampIn2,
                             Rb_PtpSignedTimeStampType *timeStampResultOut);

/** @brief Algorithm to convert uint64_t(nanoseconds) value to TimeStamp stamp.
 * @details
 * This function enables the user convert uint64_t value into TimeStamp type.
 * It also initializes the sign of the TimeStamp generated as POSITIVE.
 * @param[in]  timeValue           Time value in 64 bits format.
 * @param[in]  factor              Number of bits to shift.
 * @param[out] timeStampResultOut  The result is of the operation is updated
 * here.
 * @return None.
 */
void Rb_PtpConvertToTimeStamp(uint64_t timeValue, uint8_t factor, Rb_PtpSignedTimeStampType *timeStampResultOut);

/** @brief Algorithm to interpolate the global time based on VirtualLocalTimes.
 * @details
 * This function interpolates the global time based on the passed
 * VirtualLocalTime. The computation is as follows :
 * new_global_time =
 * global_time_passed + (new_virtual_local_time - old_virtual_local_time)
 * @param[in]  vltCurrentIn                The new Virtual Local time.
 * @param[in]  vltPreviousIn               The previous/old Virtual Local Time.
 * @param[in]  globalTimeStampPreviousIn   The previous/old global time.
 * @param[out] resultCurrentTimeStampOut   Pointer to newly computed global
 * time.
 * @return None.
 */
void Rb_PtpInterpolateTime(const TSync_VirtualLocalTimeType *vltCurrentIn,
                           const TSync_VirtualLocalTimeType *vltPreviousIn,
                           const Rb_PtpSignedTimeStampType *globalTimeStampPreviousIn,
                           Rb_PtpSignedTimeStampType *resultCurrentTimeStampOut);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* RB_PTP_ARITH_H */
