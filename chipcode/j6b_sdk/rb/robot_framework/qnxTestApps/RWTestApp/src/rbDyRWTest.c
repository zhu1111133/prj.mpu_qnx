/************************************************************************************************/
/* @copyright  (C) 2024 Robert Bosch GmbH                                                       */
/*                                                                                              */
/* The reproduction, distribution and utilization of this file as well as the                   */
/* communication of its contents to others without express authorization is                     */
/* prohibited. Offenders will be held liable for the payment of damages. All                    */
/* rights reserved in the event of the grant of a patent, utility model or design.              */
/*                                                                                              */
/* @file rbDyRWTest.c                                                                           */
/************************************************************************************************/
/* PRQA S 3122, 2956 ++*/

#include "rbDyRW.h"
#include <sys/procmgr.h>
#include <sys/fs_stats.h>

int32_t main(int32_t argc, char* argv[])
{
	if ((argc > 1) && (argv != NULL))
	{
		// Declare a struct to hold parsed options
		struct ParsedOptions options;

		// Call the function to parse options and store the result in the options struct
		uint8_t result = parseOptions(argc, argv, &options);

		if (result == 0)
		{
			if (options.initNVME == 1)
			{
				if (initializeNvme() == 0)
				{
					(void)fprintf(stdout, "NVME Driver initialized successfully\n");
				}
			}

			if ((options.record_size[0] != '\0') && (options.file_size[0] != '\0')
							&& (options.path[0] != '\0'))
			{
				uint64_t record_bytes = convertToBytes(options.record_size);
				uint64_t file_bytes   = convertToBytes(options.file_size);

				if (record_bytes > file_bytes)
				{
					(void)fprintf(stderr, "Record size should be less than file size\n");
					exit(EXIT_FAILURE);
				}

				// Use access function to check if the folder exists or not
				if (access(options.path, F_OK) == -1) {
					(void)fprintf(stderr, "Folder name %s doesn't exist\n", options.path);
					exit(EXIT_FAILURE);
				}

				(void)fprintf(stdout, "Sequential File Write/Read Benchmark Test\n");
				(void)fprintf(stdout, "*****************************************\n");
				struct HwInfo hwInfo = queryHwInfo();

				(void)fprintf(stdout, "OS:\t%s\t %s\t %s\t %s\n", hwInfo.os, hwInfo.release,
						hwInfo.machine, hwInfo.hwProvider);

				(void)fprintf(stdout, "\nConfig: ");
				(void)fprintf(stdout, "\n\tRecord size: %" PRIu64 " bytes", record_bytes);
				(void)fprintf(stdout, "\n\tFile size: %" PRIu64 " bytes", file_bytes);
				(void)fprintf(stdout, "\n\tFile path: %s", options.path);

				if (options.syncFlag != 0)
				{
					(void)fprintf(stdout, "\n\tfd, fsync, malloc");
				}

				// Call the function to get filesystem information
				struct FilesystemInfo fsInfo = checkFilesystem(options.path);

				(void)fprintf(stdout, "\n\nFilesystem type: %s", fsInfo.filesystemType);

				char productName[256] = "";
				if (getProductName(options.path, productName) == 0)
				{
					(void)fprintf(stdout, "\tProduct name: %s", productName);
				}

				(void)fprintf(stdout, "\n\nTotal space\tFree space\tUsed space\tUsed space in %%\n");
				(void)fprintf(stdout, "%.2lf MB\t", fsInfo.totalSpaceMB);                         /* PRQA S 0166*/
				(void)fprintf(stdout, "%.2lf MB\t", fsInfo.freeSpaceMB);                          /* PRQA S 0166*/
				(void)fprintf(stdout, "%.2lf MB\t", fsInfo.usedSpaceMB);                          /* PRQA S 0166*/
				(void)fprintf(stdout, "%.2lf%%\n\n", fsInfo.usedSpacePercentage);                 /* PRQA S 0166*/

				if (file_bytes >= fsInfo.freeSpaceBytes)
				{
					(void)fprintf(stderr, "Mentioned file size is greater than available free space\n");
					return 1;
				}

				// Declare a variable of the CpuStates structure
				struct CpuStates cpuStates;

				// Call the function to get the CPU states values
				getCpuStates(&cpuStates);

				// Display the results
				(void)fprintf(stdout, "Current CPU states: ");
				(void)fprintf(stdout, "User: %.1f%%\t", cpuStates.user);
				(void)fprintf(stdout, "Kernel: %.1f%%\n", cpuStates.kernel);

				struct MeasureParams params =
				{
					.fileSize    = file_bytes,
					.recordSize  = record_bytes,
					.path        = options.path,
					.repeatCount = options.repeatCount
				};

				if (options.cacheTestFlag != 0)
				{
					(void)clearFsysStats(options.path);
				}

				// Call the function to measure speed and CPU and get the result
				struct PerformanceMetrics measurementResult = measureSpeedAndCPU(&params);
				displayResult(measurementResult, options.repeatCount);

				if (options.cacheTestFlag != 0)
				{
					struct fs_stats stats = getCacheHitMissRatio(options.path);
					displayCacheHitMissRatio(&stats);
				}
			}
		}
	}
	else
	{
		(void)fprintf(stderr, "Options -p, -r, and -s are required.\n");
		if (argv != NULL)
		{
			display_usage(argv[0]); /* PRQA S 2822*/
		}
	}

	return 0;
}
