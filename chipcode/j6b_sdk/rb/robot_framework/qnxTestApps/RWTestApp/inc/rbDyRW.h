/************************************************************************************************/
/* @copyright  (C) 2024 Robert Bosch GmbH                                                      */
/*                                                                                             */
/* The reproduction, distribution and utilization of this file as well as the                  */
/* communication of its contents to others without express authorization is                    */
/* prohibited. Offenders will be held liable for the payment of damages. All                   */
/* rights reserved in the event of the grant of a patent, utility model or design.             */
/*                                                                                             */
/* @file rbDyRW.h                                                                              */
/***********************************************************************************************/
#ifndef RBDY_RW_H
#define RBDY_RW_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>
#include <dlfcn.h>
#include <sys/sysctl.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>
#include <sys/statvfs.h>
#include <sys/dcmd_blk.h>
#include <sys/fs_stats.h>
#include <sys/procmgr.h>
#include <sys/dcmd_cam.h>
#include <hw/dcmd_sim_sdmmc.h>
#include <pci/pci.h>
#include <pci/pci_id.h>
#include <pci/pci_ccode.h>
#include <pci/pci_strings.h>

#define BUFF_SIZE (256 + 1)
#define FILENAME "rbDyRWTest"
#define SYNC_FLAG (O_DSYNC | O_RSYNC | O_SYNC)
#define RBDYRW_PERMISSIONS (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH)
#define PCI_STRINGS_LIB_PATH "/lib/dll/pci/pci_strings.so"

// Define a struct to hold filesystem information
struct FilesystemInfo {
	char filesystemType[256]; // Filesystem Type
	uint64_t totalSpaceBytes; // Total space in Bytes
	uint64_t freeSpaceBytes; // Free space in  Bytes
	uint64_t usedSpaceBytes; // Used space in Bytes
	double totalSpaceMB; // Total space in MB
	double freeSpaceMB;  // Free space in MB
	double usedSpaceMB; // Used space in MB
	double usedSpacePercentage; // Used space in Percentage.
};

// Define a struct to hold parsed options
struct ParsedOptions {
	uint32_t repeatCount;
	char path[256];
	char record_size[256];
	char file_size[256];
	uint8_t syncFlag;
	uint8_t cacheTestFlag;
	uint8_t initNVME;
};

// Define a struct to hold hardware information
struct HwInfo {
	char os[256];
	char release[256];
	char machine[256];
	char hwProvider[256];
};

// Inner structure for performance metrics
struct PerformanceDetails
{
	double readWriteTimeMS;    // Read/Write time in milliseconds
	double timeUsecReadWrite;  // Time for usec/write() or usec/read() in microseconds
	double cpuPercentage;      // CPU percentage
	double speedMibPerSec;     // Speed in Mib/sec
	float overallCpuUsage;     // overall system CPU usage.
};

// Main structure containing creation time and performance details
struct PerformanceMetrics
{
	double                    createTimeMS;  // Create time in milliseconds
	struct PerformanceDetails writeDetails;  // Inner structure for performance details
	struct PerformanceDetails readDetails;   // Inner structure for performance details
	double                    deleteTimeMS;
};

struct rwMeasureParams {
	uint64_t fileSize;
	uint64_t recordSize;
	const char* path;
	uint8_t syncFlag;
};

struct MeasureParams {
	uint64_t fileSize;
	uint64_t recordSize;
	const char* path;
	uint32_t repeatCount;
	uint8_t syncFlag;
};

struct TimeInfo {
	struct timespec start_real;
	struct timespec end_real;
	struct timespec start_cpu;
	struct timespec end_cpu;
};

// Define a structure to hold CPU states
struct CpuStates {
	float user;
	float kernel;
};

struct FilesystemInfo checkFilesystem(const char* mountPoint);
double calculateCPUPercentage(struct TimeInfo timeInfo);
void getCpuStates(struct CpuStates* cpuStates);
double createFileMeasure(const char* path, uint8_t syncFlag);
double deleteFileMeasure(const char* path);
struct PerformanceDetails performReadWriteOperation(
		const char* rw_filename, uint8_t rwFlag, const struct MeasureParams* params);
void displayResult(struct PerformanceMetrics measureTime, uint32_t repeatCount);
struct PerformanceMetrics measureSpeedAndCPU(const struct MeasureParams* params);
struct HwInfo queryHwInfo(void);
// Function to convert the unit to bytes
uint64_t convertToBytes(const char* size);
void display_usage(const char *appname);
uint8_t parseOptions(const int32_t argc, char* const argv[], struct ParsedOptions* options);
uint8_t *allocateAndFillMemory(size_t size);
uint8_t clearFsysStats(const char* name);
struct fs_stats getCacheHitMissRatio(const char* mount_point);
void displayCacheHitMissRatio(const struct fs_stats *stats);
uint8_t getProductName(const char* mount_point, char *productName);
uint8_t initializeNvme(void);

#endif
