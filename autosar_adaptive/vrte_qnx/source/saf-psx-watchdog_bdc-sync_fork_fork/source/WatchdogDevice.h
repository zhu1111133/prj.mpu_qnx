//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// initialization of internal states of watchdog device
// @param[in] f_wdgName_p The watchdog device name
// @return int32_t        success state of watchdog initialization
int32_t initializeWatchdog(const char* f_wdgName_p);

// enable watchdog device
// @return int32_t        success state of enabling watchdog
int32_t enableWatchdog();

// disable watchdog device
// @return int32_t        success state of disabling watchdog
int32_t disableWatchdog();

// set timeout for watchdog device
// @param  int32_t        Watchdog timeout in milliseconds
// @return int32_t        success state of setting timeout
int32_t setTimeOutWatchdog(int32_t f_timeOutms);

// get timeout for watchdog device
// @return int32_t        success state of getting timeout
int32_t getTimeOutWatchdog(int32_t *f_returnTimeOutms);

// get timeleft for watchdog device
// @return int32_t        success state of getting timeleft
int32_t getTimeLeftWatchdog(int32_t *f_returnTimeLeftms);

// Refresh watchdog
// @return int32_t        success state of refreshing watchdog
int32_t keepAliveWatchdog();
