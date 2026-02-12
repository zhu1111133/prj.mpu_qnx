/***********************************************************************************************/
/* @copyright  (C) 2024 Robert Bosch GmbH                                                      */
/*                                                                                             */
/* The reproduction, distribution and utilization of this file as well as the                  */
/* communication of its contents to others without express authorization is                    */
/* prohibited. Offenders will be held liable for the payment of damages. All                   */
/* rights reserved in the event of the grant of a patent, utility model or design.             */
/*                                                                                             */
/* @file rbDyRW.c                                                                              */
/***********************************************************************************************/

/*PRQA S 2956,0339,3122,3200,2972,0179,2849,2839 ++*/

#include "rbDyRW.h"

static double timespec_diff(struct timespec end, struct timespec start);
static void*  threadGetCpuStates(void* args);
static struct fs_stats getStat(const char* name);
static uint8_t wrapperDevctl(const char* path, int32_t dcmd, void* dev_data_ptr, size_t n_bytes);
static uint8_t mountPartition(void);
static uint8_t createAndMountPartition(const char *deviceNode);
static uint8_t intitializeNvmeDriver(void);
static uint32_t getTotalCylinders(const char *deviceNode);
static void generateRandomBytes(void* buffer, size_t size);
static int32_t randomFd = -1;

typedef const char *(*pci_strings_find_vid_func_t)(const pci_vid_t vid);
typedef const char *(*pci_strings_find_did_func_t)(const pci_vid_t vid, const pci_did_t did);

// Function to check filesystem and return information
struct FilesystemInfo checkFilesystem(const char* mountPoint)
{
	struct FilesystemInfo fsInfo;

	struct statvfs fs;
	if (statvfs(mountPoint, &fs) == 0)
	{
		// Fill the struct with the respective values
		const char* snfmt = "%s";
		(void)snprintf(fsInfo.filesystemType, sizeof(fsInfo.filesystemType), snfmt, fs.f_basetype);
		fsInfo.totalSpaceBytes = fs.f_blocks * fs.f_frsize;
		fsInfo.freeSpaceBytes  = fs.f_bfree * fs.f_frsize;
		fsInfo.usedSpaceBytes  = fsInfo.totalSpaceBytes - fsInfo.freeSpaceBytes;

		fsInfo.totalSpaceMB = fsInfo.totalSpaceBytes / (1024.0 * 1024.0);
		fsInfo.freeSpaceMB  = fsInfo.freeSpaceBytes / (1024.0 * 1024.0);
		fsInfo.usedSpaceMB  = fsInfo.usedSpaceBytes / (1024.0 * 1024.0);

		fsInfo.usedSpacePercentage = ((double)fsInfo.usedSpaceBytes / fsInfo.totalSpaceBytes) * 100.0;
	}
	else
	{
		// Handle error
		(void)fprintf(stderr, "Failed to check filesystem");
		// Initialize the struct with meaningful default values
		(void)memset(&fsInfo, 0, sizeof(struct FilesystemInfo));
	}

	return fsInfo;
}


// Helper function to calculate time difference in seconds
static double timespec_diff(struct timespec end, struct timespec start)
{
	return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}

// Function to calculate CPU percentage
double calculateCPUPercentage(struct TimeInfo timeInfo)
{
	double real_time = timespec_diff(timeInfo.end_real, timeInfo.start_real);
	double cpu_time  = timespec_diff(timeInfo.end_cpu, timeInfo.start_cpu);

	return (cpu_time / real_time) * 100.0;
}

// Function to create a new file with the process ID
double createFileMeasure(const char* path, uint8_t syncFlag)
{
	struct timespec start_real, end_real;
	int32_t             file_fd;
	double          createTimeMS;

	if (clock_gettime(CLOCK_MONOTONIC, &start_real) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	if (syncFlag != 0)
	{
		file_fd = open(path, O_RDWR | O_CREAT | SYNC_FLAG, RBDYRW_PERMISSIONS); /* PRQA S 0339*/
	}
	else
	{
		file_fd = open(path, O_RDWR | O_CREAT, RBDYRW_PERMISSIONS); /* PRQA S 0339*/
	}

	if (file_fd == -1)
	{
		(void)fprintf(stderr, "Failed to create file");
		exit(EXIT_FAILURE);
	}

	(void)close(file_fd);

	if (clock_gettime(CLOCK_MONOTONIC, &end_real) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	createTimeMS = timespec_diff(end_real, start_real) * 1000.0;
	return createTimeMS;
}

// Function to create a new file with the process ID
double deleteFileMeasure(const char* path)
{
	struct timespec start_real, end_real;
	double          createTimeMS;

	if (clock_gettime(CLOCK_MONOTONIC, &start_real) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	// Delete file
	(void)remove(path);

	if (clock_gettime(CLOCK_MONOTONIC, &end_real) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	createTimeMS = timespec_diff(end_real, start_real) * 1000.0;
	return createTimeMS;
}

void getCpuStates(struct CpuStates* cpuStates)
{
	const char* command = "top -db -i 1 -z 5 | grep 'CPU states'";
	char commandOutput[BUFF_SIZE];

	// Open a pipe to run the command and capture its output
	FILE* pipeFd = popen(command, "r");
	if (pipeFd == NULL)
	{
		(void)fprintf(stderr, "Error opening pipe");
		return;
	}

	// Read the output of the command
	if (fgets(commandOutput, sizeof(commandOutput), pipeFd) == NULL)
	{
		(void)fprintf(stderr, "Error reading from pipe");
		(void)pclose(pipeFd);
		return;
	}

	// Close the pipe
	(void)pclose(pipeFd);

	// Use strstr to find the position of "CPU states:"
	const char* cpu_states_start = strstr(commandOutput, "CPU states:");

	if (cpu_states_start != NULL)
	{
		// Use sscanf to extract the CPU states string
		if (sscanf(cpu_states_start, "CPU states: %f%% user, %f%% kernel", &cpuStates->user, &cpuStates->kernel)
				!= 2)
		{
			(void)fprintf(stderr, "Error parsing CPU states.\n");
		}
	}
	else
	{
		(void)fprintf(stderr, "Error: Unable to find 'CPU states:' in the top output.\n");
	}
}

static void* threadGetCpuStates(void* args)
{
	struct CpuStates* cpuStates = (struct CpuStates*)args; /* PRQA S 0316*/
	getCpuStates(cpuStates);
	return NULL;
}

static struct fs_stats getStat(const char* name)
{
	struct fs_stats stats;
	int32_t             fd;

	(void)memset(&stats, 0, sizeof(stats));

	fd = open(name, O_RDONLY);

	if (fd == -1)
	{
		(void)fprintf(stderr, "Error opening file or directory");
	}
	else
	{
		// Use DCMD_FSYS_STATISTICS to get file system statistics
		if (devctl(fd, DCMD_FSYS_STATISTICS, &stats, sizeof(stats), NULL) == -1)
		{
			(void)fprintf(stderr, "Failed to get file system statistics");
		}
		(void)close(fd);
	}

	return stats;
}

uint8_t clearFsysStats(const char* name)
{
	int32_t fd;
	uint8_t ret = 0;
	struct fs_stats statsOfmountPoint;

	fd = open(name, O_RDONLY);
	if (fd == -1)
	{
		(void)fprintf(stderr, "Error opening file or directory");
		ret = 1;
	}
	else {
		(void)procmgr_ability(0, PROCMGR_AOP_ALLOW | PROCMGR_ADN_ROOT);

		// Use DCMD_FSYS_STATISTICS_CLR to clear file system statistics
		if (devctl(fd, DCMD_FSYS_STATISTICS_CLR, &statsOfmountPoint, sizeof(statsOfmountPoint), NULL) == -1)
		{
			(void)fprintf(stderr, "Failed to clear file system statistics");
			ret = 1;
		}

		(void)close(fd);
	}

	return ret;
}

struct fs_stats getCacheHitMissRatio(const char* mount_point)
{
	int32_t             fd;
	struct fs_stats statsOfmountPoint;
	struct fs_stats statsOfblockDev;
	char            blockDeviceName[256];
	(void)memset(&statsOfmountPoint, 0, sizeof(statsOfmountPoint));
	(void)memset(&statsOfblockDev, 0, sizeof(statsOfblockDev));

	fd = open(mount_point, O_RDONLY);

	if (fd == -1)
	{
		(void)fprintf(stderr, "Error opening file or directory");
	}
	else
	{
		if (devctl(fd, DCMD_FSYS_MOUNTED_ON, blockDeviceName, sizeof(blockDeviceName), NULL) == -1)
		{
			(void)fprintf(stderr, "Error getting mount point");
			(void)close(fd);
		}
		else {
			statsOfmountPoint = getStat(mount_point);
			statsOfblockDev   = getStat(blockDeviceName);

			// Combine result
			statsOfmountPoint.s_buf_rcache          = statsOfblockDev.s_buf_rcache;
			statsOfmountPoint.s_buf_wcache          = statsOfblockDev.s_buf_wcache;
			statsOfmountPoint.s_buf_rcache_bytes    = statsOfblockDev.s_buf_rcache_bytes;
			statsOfmountPoint.s_buf_wcache_bytes    = statsOfblockDev.s_buf_wcache_bytes;
			statsOfmountPoint.s_buf_rphys_bytes     = statsOfblockDev.s_buf_rphys_bytes;
			statsOfmountPoint.s_buf_wphys_bytes     = statsOfblockDev.s_buf_wphys_bytes;
			statsOfmountPoint.s_buf_readahead_bytes = statsOfblockDev.s_buf_readahead_bytes;
			statsOfmountPoint.s_buf_direct_bytes    = statsOfblockDev.s_buf_direct_bytes;

			statsOfmountPoint.s_buf_rphys     = statsOfblockDev.s_buf_rphys;
			statsOfmountPoint.s_buf_wphys     = statsOfblockDev.s_buf_wphys;
			statsOfmountPoint.s_buf_readahead = statsOfblockDev.s_buf_readahead;
			statsOfmountPoint.s_buf_direct    = statsOfblockDev.s_buf_direct;
			statsOfmountPoint.s_buf_badblks   = statsOfblockDev.s_buf_badblks;

			(void)close(fd);
		}
	}

	return statsOfmountPoint;
}

void displayCacheHitMissRatio(const struct fs_stats *stats)
{
	char output[1024];

	if (stats == NULL) {
		// Handle the case where stats is NULL
		(void)fprintf(stdout, "Error: The pointer stats is NULL.\n");
		return;
	}

	// DISK I/O
	snprintf(output, sizeof(output),
			"\nDISK I/O\n"
			"\t\tread\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\tr/a\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\twrite\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\tio req\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\tdirect\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\tbad\t%" PRIu64 "\n",
			stats->s_buf_rphys, stats->s_buf_rphys_bytes,
			stats->s_buf_readahead, stats->s_buf_readahead_bytes,
			stats->s_buf_wphys, stats->s_buf_wphys_bytes,
			stats->s_buf_io_count, stats->s_buf_io_bytes,
			stats->s_buf_direct, stats->s_buf_direct_bytes,
			stats->s_buf_badblks);

	// CACHE
	snprintf(output + strlen(output), sizeof(output) - strlen(output),
			"CACHE\n"
			"\t\tread\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\twrite\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\tmfu\t%" PRIu64 " kB\tmru\t%" PRIu64 " kB\tratio\t%ld%%\n",
			stats->s_buf_rcache, stats->s_buf_rcache_bytes,
			stats->s_buf_wcache, stats->s_buf_wcache_bytes,
			stats->s_buf_mfu, stats->s_buf_mru,
			(((stats->s_buf_mfu * 100) / (stats->s_buf_mru + stats->s_buf_mfu))));

	// SYSCALL
	snprintf(output + strlen(output), sizeof(output) - strlen(output),
			"SYSCALL\n"
			"\t\topen\t%" PRIu64 "\tcreate\t%" PRIu64 "\tdelete\t%" PRIu64 "\n"
			"\t\ttrunc\t%" PRIu64 "\tstat\t%" PRIu64 "\tnamei\t%" PRIu64 "\n"
			"\t\tmodes\t%" PRIu64 "\towner\t%" PRIu64 "\trename\t%" PRIu64 "\n"
			"\t\tdevctl\t%" PRIu64 "\tsync\t%" PRIu64 "\tpause\t%" PRIu64 "\n"
			"\t\tchange\t%" PRIu64 "\ttimed\t%" PRIu64 "\n"
			"\t\tread\t%" PRIu64 " Bytes\t%" PRIu64 "\n"
			"\t\twrite\t%" PRIu64 " Bytes\t%" PRIu64 "\n",
			stats->s_syscall_open, stats->s_syscall_create, stats->s_syscall_unlink,
			stats->s_syscall_trunc, stats->s_syscall_stat, stats->s_syscall_namei,
			stats->s_syscall_modes, stats->s_syscall_owner, stats->s_syscall_rename,
			stats->s_syscall_devctl, stats->s_syscall_sync, stats->s_msg_resume,
			stats->s_vfs_relearn, stats->s_vfs_periodic,
			stats->s_syscall_read, stats->s_syscall_read_bytes,
			stats->s_syscall_write, stats->s_syscall_write_bytes);

	// NAMES
	snprintf(output + strlen(output), sizeof(output) - strlen(output),
			"NAMES\n"
			"\t\tPositive hits\t%" PRIu64 "\tNegative hits\t%" PRIu64 "\tmisses\t%" PRIu64 "\n"
			"\t\tunsuit\t%" PRIu64 "\tstale\t%" PRIu64 "\n",
			stats->s_name_poshits, stats->s_name_neghits, stats->s_name_misses,
			stats->s_name_uncacheable, stats->s_name_stale);

	snprintf(output + strlen(output), sizeof(output) - strlen(output),
			"BMAP\n"
			"\t\thit\t%" PRIu64 "\tmiss\t%" PRIu64 "\trate\t%" PRIu64 "%%\n",
			stats->s_map_hits, stats->s_map_misses,
			((stats->s_map_hits * 100)/(stats->s_map_hits + stats->s_map_misses)));

	// Print the final message
	(void)fprintf(stdout, "%s", output);
}

static uint8_t wrapperDevctl(const char* path, int32_t dcmd, void* dev_data_ptr, size_t n_bytes)
{
	int32_t     fd;
	uint8_t ret = 1;
	fd          = open(path, O_RDONLY);

	if (fd == -1)
	{
		(void)fprintf(stderr, "Error opening file or directory %s", path);
	}
	else
	{
		if (devctl(fd, dcmd, dev_data_ptr, n_bytes, NULL) == -1)
		{
			(void)fprintf(stderr, "Error devctl dcmd: %d", dcmd);
		}
		else
		{
			ret = 0;
		}
		(void)close(fd);

	}
	return ret;
}

uint8_t getProductNameNvmeSSD(char *productName)
{
	pci_vid_t vid;
	pci_did_t did;
	pci_ccode_t ccode;
	pci_bdf_t bdf;
	pci_err_t r;
	int32_t idx = 0;
	uint8_t ret = 1;
	static const pci_ccode_t ssd_nvme_ccode = {PCI_CCODE_STORAGE_SSD_NVMe};

	const char *pci_strings_file = getenv("PCI_STRINGS_LIB_PATH");

	if (!pci_strings_file)
	{
		pci_strings_file = PCI_STRINGS_LIB_PATH;
	}

	// Load the dynamic library
	void *lib_handle = dlopen(pci_strings_file, RTLD_NOW);
	if (!lib_handle)
	{
		fprintf(stderr, "Error loading dynamic library: %s\n", dlerror());
		return ret;
	}

	// Obtain pointers to the functions
	pci_strings_find_vid_func_t pci_strings_find_vid = (pci_strings_find_vid_func_t)dlsym(lib_handle, "pci_strings_find_vid");
	pci_strings_find_did_func_t pci_strings_find_did = (pci_strings_find_did_func_t)dlsym(lib_handle, "pci_strings_find_did");

	if (!pci_strings_find_vid || !pci_strings_find_did)
	{
		fprintf(stderr, "Error getting function pointers: %s\n", dlerror());
		dlclose(lib_handle);
		return ret;
	}

	while ((bdf = pci_device_find(idx, PCI_VID_ANY, PCI_DID_ANY, ssd_nvme_ccode)) != PCI_BDF_NONE)
	{
		if ((r = pci_device_read_vid(bdf, &vid)) != PCI_ERR_OK)
		{
			continue;
		}

		if ((r = pci_device_read_did(bdf, &did)) != PCI_ERR_OK)
		{
			continue;
		}

		if ((r = pci_device_read_ccode(bdf, &ccode)) != PCI_ERR_OK)
		{
			continue;
		}

		const char *vendor_string = pci_strings_find_vid(vid);
		const char *device_string = pci_strings_find_did(vid, did);

		if (!vendor_string)
		{
			strcat(productName, "<vendor id - unknown>");
		}
		else
		{
			strcat(productName, vendor_string);
		}

		strcat(productName, ", "); // Add a space between vendor and device strings

		if (!device_string)
		{
			strcat(productName, "<device id - unknown>");
		}
		else
		{
			strcat(productName, device_string);
		}

		ret =  0; //Alteast one device entry found.
		++idx;
	}

	dlclose(lib_handle); // Close the library handle before returning
	return ret;
}

uint8_t getProductName(const char* mount_point, char* productName)
{
	char              partitionName[256]   = "";
	char              blockDeviceName[256] = "";
	uint8_t           ret                  = 1;
	SDMMC_DEVICE_INFO deviceInfo = {0};

	if (wrapperDevctl(mount_point, DCMD_FSYS_MOUNTED_ON, partitionName, sizeof(partitionName)) == 1)
	{
		(void)fprintf(stderr, "Error getting mount point");
	}
	else
	{
		if (wrapperDevctl(partitionName, DCMD_FSYS_MOUNTED_ON, blockDeviceName, sizeof(blockDeviceName)) == 1)
		{
			(void)fprintf(stderr, "Error getting block device name");
		}
		else
		{
			if (strcmp(blockDeviceName, "/dev/emmc0") == 0)
			{
				if (wrapperDevctl(blockDeviceName, DCMD_SDMMC_DEVICE_INFO, &deviceInfo, sizeof(SDMMC_DEVICE_INFO))
						== 1)
				{
					(void)fprintf(stderr, "Error getting deviceInfo");
				}
				else
				{
					if (deviceInfo.pnm[0] != 0U)
					{
						(void)strcpy(productName, (const char *)deviceInfo.pnm);
						ret = 0;
					}
				}
			}
			else if (strcmp(blockDeviceName, "/dev/nvme0") == 0) //Its NVME SSD Device.
			{
				ret = getProductNameNvmeSSD(productName);
			}
			else
			{
				/* Do nothing */
			}
		}
	}
	return ret;
}

// Function to perform write operation and measure performance
struct PerformanceDetails performReadWriteOperation(
		const char* rw_filename, uint8_t rwFlag, const struct MeasureParams* params)
{
	struct TimeInfo           timeInfo;
	double                    diff;
	int32_t                   file_fd;
	struct PerformanceDetails rwDetails;
	// Declare a variable of the CpuStates structure
	struct CpuStates cpuStates;
	pthread_t        getCpuUsage = 0;
	uint8_t randNumber;

	(void)memset(&cpuStates, 0, sizeof(cpuStates));

	uint8_t *buffArray[5];
	// Loop to initialize each element
	for (uint8_t i = 0; i < 5; ++i)
	{
		buffArray[i] = allocateAndFillMemory(params->recordSize);
	}

	uint8_t *buffer = buffArray[0]; /* PRQA S 2981*/

	if (params->syncFlag != 0)
	{
		file_fd = open(rw_filename, O_RDWR | SYNC_FLAG, RBDYRW_PERMISSIONS); /* PRQA S 0339*/
	}
	else
	{
		file_fd = open(rw_filename, O_RDWR, RBDYRW_PERMISSIONS); /* PRQA S 0339*/
	}

	if (file_fd == -1)
	{
		(void)fprintf(stderr, "Failed to create file");
		exit(1);
	}

	// Get starting real time
	if (clock_gettime(CLOCK_MONOTONIC, &timeInfo.start_real) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	// Get starting CPU time
	if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &timeInfo.start_cpu) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	for (uint32_t i = 0; i < (uint32_t)(params->fileSize / params->recordSize); i++)
	{
		generateRandomBytes(&randNumber, 1);
		buffer = buffArray[randNumber % 5];

		if (i == ((uint32_t)(params->fileSize / params->recordSize)) / 2)
		{
			// Create the thread to fill the buffer with random numbers
			if (pthread_create(&getCpuUsage, NULL, &threadGetCpuStates, (void*)&cpuStates) != 0)
			{
				(void)fprintf(stderr, "Failed to create getCpuUsage thread\n");
				exit(1);
			}
		}

		if (rwFlag != 0)
		{
			ssize_t written = write(file_fd, buffer, params->recordSize);
			if (written != params->recordSize) {
				(void)fprintf(stderr, "Failed to write record\n");
				close(file_fd);
				exit(EXIT_FAILURE);
			}
			fsync(file_fd);
		}
		else
		{
			ssize_t read_bytes = read(file_fd, buffer, params->recordSize);
			if (read_bytes != params->recordSize) {
				(void)fprintf(stderr, "Failed to read record\n");
				close(file_fd);
				exit(EXIT_FAILURE);
			}
			fsync(file_fd);
		}
	}

	if (params->syncFlag != 0)
	{
		(void)fsync(file_fd);
	}

	// Get ending real time
	if (clock_gettime(CLOCK_MONOTONIC, &timeInfo.end_real) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	// Get ending CPU time
	if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &timeInfo.end_cpu) == -1)
	{
		(void)fprintf(stderr, "clock gettime");
		exit(EXIT_FAILURE);
	}

	(void)close(file_fd);

	diff                        = timespec_diff(timeInfo.end_real, timeInfo.start_real);
	rwDetails.readWriteTimeMS   = (diff * 1000);
	rwDetails.timeUsecReadWrite = ((diff * 1000000) / (double)(params->fileSize / params->recordSize)); /* PRQA S 4118 */
	rwDetails.cpuPercentage     = calculateCPUPercentage(timeInfo);
	rwDetails.speedMibPerSec    = ((double)(params->fileSize / (1024 * 1024)) / diff); /* PRQA S 4118 */

	// Clean up and join the fillBuffer thread
	(void)pthread_join(getCpuUsage, NULL); /* PRQA S 2810 # Called in for loop*/
	rwDetails.overallCpuUsage   = cpuStates.user + cpuStates.kernel;

	// Free all buffers in one line
	for (uint8_t i = 0; i < 5; ++i)
	{
		free(buffArray[i]); /* PRQA S 2721*/
	}
	close(randomFd);
	randomFd = -1;
	return rwDetails;
}

void displayResult(struct PerformanceMetrics measureTime, uint32_t repeatCount)
{
	if (repeatCount > 1)
	{
		(void)fprintf(stdout, "\nOverall Result (Divided by %d):\n", repeatCount);
	}

	(void)fprintf(stdout, "\nCreate: %.3f msec\n", (measureTime.createTimeMS / repeatCount));

	(void)fprintf(stdout,
			"Write: %.3f msec, %.3f usec/write(), %.2f%% CPU, %.2f%% Over all CPU, %.2f MiB/sec\n",
			measureTime.writeDetails.readWriteTimeMS / repeatCount,
			measureTime.writeDetails.timeUsecReadWrite / repeatCount,
			measureTime.writeDetails.cpuPercentage / repeatCount,
			measureTime.writeDetails.overallCpuUsage / repeatCount,
			measureTime.writeDetails.speedMibPerSec / repeatCount);

	(void)fprintf(stdout,
			"Read: %.3f msec, %.3f usec/read(), %.2f%% CPU, %.2f%% Over all CPU, %.2f MiB/sec\n",
			measureTime.readDetails.readWriteTimeMS / repeatCount,
			measureTime.readDetails.timeUsecReadWrite / repeatCount,
			measureTime.readDetails.cpuPercentage / repeatCount,
			measureTime.readDetails.overallCpuUsage / repeatCount,
			measureTime.readDetails.speedMibPerSec / repeatCount);

	(void)fprintf(stdout, "Delete: %.3f msec\n", measureTime.deleteTimeMS / repeatCount);
}

// Function to generate random bytes using /dev/random
static void generateRandomBytes(void* buffer, size_t size)
{
	if (randomFd == -1) {
		randomFd = open("/dev/random", O_RDONLY);
		if (randomFd == -1) {
			perror("Error opening /dev/urandom");
			exit(EXIT_FAILURE);
		}
	}

	ssize_t bytesRead = read(randomFd, buffer, size);
	if (bytesRead < 0) {
		perror("Error reading from /dev/random");
		close(randomFd);
		exit(EXIT_FAILURE);
	} else if (bytesRead == 0) {
		fprintf(stderr, "Warning: Zero bytes read from /dev/random. Insufficient entropy.\n");
	} else {
		//Getting random byte success
	}
}

// Function to allocate memory of specified size, fill with random numbers, and return pointer
uint8_t *allocateAndFillMemory(size_t size)
{
	// Allocate memory. If record size is more, it internally uses mmap().
	uint8_t *buffer = (uint8_t *)malloc(size); /* PRQA S 0701*/

	if (buffer == NULL)
	{
		(void)fprintf(stderr, "Memory allocation failed");
		exit(EXIT_FAILURE);
	}

	generateRandomBytes(buffer, size);
	return buffer;
}

static struct PerformanceDetails addPerformanceDetails(
		struct PerformanceDetails previous, struct PerformanceDetails current)
{
	previous.cpuPercentage += current.cpuPercentage;
	previous.overallCpuUsage += current.overallCpuUsage;
	previous.readWriteTimeMS += current.readWriteTimeMS;
	previous.speedMibPerSec += current.speedMibPerSec;
	previous.timeUsecReadWrite += current.timeUsecReadWrite;
	return previous;
}

struct PerformanceMetrics measureSpeedAndCPU(const struct MeasureParams* params)
{
	char                      rw_filename[256];
	struct PerformanceMetrics measureTime;
	struct PerformanceDetails rwDetails;
	// Initializing all members to zero using memset
	(void)memset(&measureTime, 0, sizeof(measureTime));

	// Get the process ID
	pid_t pid = getpid();

	for (uint32_t i = 1; i <= params->repeatCount; i++)
	{
		// Create a new file name with the process ID
		const char* snfmt = "%s/%s_%d_%d.tmp";
		(void)snprintf(rw_filename, sizeof(rw_filename), snfmt, params->path, FILENAME, i, pid);

		// Call the function to create a new file with the process ID
		measureTime.createTimeMS += createFileMeasure(rw_filename, params->syncFlag);

		// Perform Write operation and measure the time.
		rwDetails                = performReadWriteOperation(rw_filename, 1, params);
		measureTime.writeDetails = addPerformanceDetails(measureTime.writeDetails, rwDetails);

		// Perform Read operation and measure the time.
		rwDetails               = performReadWriteOperation(rw_filename, 0, params);
		measureTime.readDetails = addPerformanceDetails(measureTime.readDetails, rwDetails);

		// Deletethe file and measure the time.
		measureTime.deleteTimeMS += deleteFileMeasure(rw_filename);
	}

	return measureTime;
}

// Function to query hardware information and return the result
struct HwInfo queryHwInfo(void)
{
	struct HwInfo hwInfo;

	(void)confstr(_CS_SYSNAME, hwInfo.os, sizeof(hwInfo.os));
	(void)confstr(_CS_RELEASE, hwInfo.release, sizeof(hwInfo.release));
	(void)confstr(_CS_MACHINE, hwInfo.machine, sizeof(hwInfo.machine));
	(void)confstr(_CS_HW_PROVIDER, hwInfo.hwProvider, sizeof(hwInfo.hwProvider));

	return hwInfo;
}

static uint8_t intitializeNvmeDriver(void)
{
	uint8_t retValue = 1;
	const char *deviceNode = "/dev/nvme0";
	char command[128];
	snprintf(command, sizeof(command), "devb-nvme disk name=nvme &");
	system(command);

	uint8_t seconds_to_check = 10; // Total seconds to check
	uint8_t check_interval = 1;    // Interval between checks (in seconds)
	uint8_t elapsed_time = 0;      // Track elapsed time

	// Loop until the device is found or the total time is reached
	do {
		// Use access function to check if the file exists
		if (access(deviceNode, F_OK) == 0) {
			// File exists, enumerate the SSD partition table
			snprintf(command, sizeof(command), "mount -e /dev/nvme0");
			system(command);
			(void)usleep(2000000);  /* PRQA S 3200 */
			retValue = 0;
			break; // Exit the loop if the device is found
		}

		// Wait for the specified interval
		(void)usleep(1000000);  /* PRQA S 3200 */
		elapsed_time += check_interval;
	} while (elapsed_time < seconds_to_check);

	return retValue;
}

static uint32_t getTotalCylinders(const char *deviceNode)
{
	uint32_t numCylinders_u32;
	char command[128];
	const char* snfmt = "%s%s%s";
	snprintf(command, sizeof(command), snfmt, "fdisk ", deviceNode, " query -T");
	char commandOutput[BUFF_SIZE];

	// Open a pipe to run the command and capture its output
	FILE* pipeFd = popen(command, "r");
	if (pipeFd == NULL)
	{
		(void)fprintf(stderr, "Error opening pipe");
		return 0;
	}

	// Read the output of the command
	if (fgets(commandOutput, sizeof(commandOutput), pipeFd) == NULL)
	{
		(void)fprintf(stderr, "Error reading from pipe");
		(void)pclose(pipeFd);
		return 0;
	}
	else {
		numCylinders_u32 = (uint32_t)atoi(commandOutput);
	}

	// Close the pipe
	(void)pclose(pipeFd);

	return numCylinders_u32;
}

static uint8_t mountPartition(void)
{
	char command[128];
	uint8_t retValue;
	const char *dosPartition = "/dev/nvme0t12";
	const char *qnx6Partition = "/dev/nvme0t179";
	const char *dosMountPoint = "/NVME_dos";
	const char *qnx6MountPoint = "/NVMe_qnx6";
	const char* snfmt = "%s%s%s%s";

	if (access(dosMountPoint, F_OK) != 0) {
		snprintf(command, sizeof(command), snfmt, "mount -t dos ", dosPartition, " ", dosMountPoint);
		printf("%s\n", command);
		system(command);
	}

	if (access(qnx6MountPoint, F_OK) != 0) {
		snprintf(command, sizeof(command), snfmt, "mount -t qnx6 ", qnx6Partition, " ", qnx6MountPoint);
		printf("%s\n", command);
		system(command);
	}

	if ((access(dosMountPoint, F_OK) == 0) && (access(qnx6MountPoint, F_OK) == 0)) {
		retValue = 0;
	} else {
		retValue = 1;
	}
	return retValue;
}

static uint8_t createAndMountPartition(const char *deviceNode)
{
	char command[128];
	char cmdfmt[128];
	char syncCmd[128];
	uint8_t retValue;

	strcpy(cmdfmt, "fdisk %s delete -a");
	snprintf(command, sizeof(command), cmdfmt, deviceNode);
	(void)fprintf(stdout, "%s\n", command);
	system(command);
	(void)usleep(100000);  /* PRQA S 3200 */

	snprintf(syncCmd, sizeof(syncCmd), "mount -e %s", deviceNode);
	(void)fprintf(stdout, "%s\n", command);
	system(syncCmd);
	(void)usleep(100000);  /* PRQA S 3200 */

	uint32_t numCylinders_u32 = getTotalCylinders(deviceNode);

	if (numCylinders_u32 > 0)
	{
		strcpy(cmdfmt, "fdisk %s add -t 179 -c%d,%d");
		snprintf(command, sizeof(command), cmdfmt, deviceNode, 0, numCylinders_u32/2);
		(void)fprintf(stdout, "%s\n", command);
		system(command);
		(void)fprintf(stdout, "%s\n", syncCmd);
		system(syncCmd);

		(void)usleep(100000);  /* PRQA S 3200 */

		strcpy(cmdfmt, "fdisk %s add -t 12 -c%d,%d");
		snprintf(command, sizeof(command), cmdfmt, deviceNode, (numCylinders_u32/2) + 1, numCylinders_u32 - 1);
		(void)fprintf(stdout, "%s\n", command);
		system(command);
		(void)fprintf(stdout, "%s\n", syncCmd);
		system(syncCmd);

		(void)usleep(100000);  /* PRQA S 3200 */

		strcpy(cmdfmt, "mkdosfs %st12");
		snprintf(command, sizeof(command), cmdfmt, deviceNode);
		(void)fprintf(stdout, "%s\n", command);
		system(command);

		strcpy(cmdfmt, "mkqnx6fs %st179");
		snprintf(command, sizeof(command), cmdfmt, deviceNode);
		(void)fprintf(stdout, "%s\n", command);
		system(command);
		(void)usleep(100000);  /* PRQA S 3200 */
		retValue = mountPartition();
	}
	else {
		retValue = 1;
	}

	return retValue;
}

// Function to to initialize NVME driver, delete and create partition and mount.
uint8_t initializeNvme(void)
{
	uint8_t retValue;
	const char *deviceNode = "/dev/nvme0";
	const char *dosPartition = "/dev/nvme0t12";
	const char *qnx6Partition = "/dev/nvme0t179";
	const char *dosMountPoint = "/NVME_dos";
	const char *qnx6MountPoint = "/NVMe_qnx6";

	// Use access function to check if the file exists
	if (access(deviceNode, F_OK) == 0) {
		(void)fprintf(stdout, "NVME Driver already initialized\n");
		retValue = 0;
	} else {
		retValue = intitializeNvmeDriver();
	}

	if (retValue != 1)
	{
		(void)fprintf(stdout, "NVME Driver initialized\n");
		if ((access(dosPartition, F_OK) == 0) && (access(qnx6Partition, F_OK) == 0)) {
			if ((access(dosMountPoint, F_OK) == 0) && (access(qnx6MountPoint, F_OK) == 0)) {
				(void)fprintf(stdout, "NVME partition already mounted\n");
				retValue = 0;
			} else {
				retValue = mountPartition();
				if (retValue == 0) {
					(void)fprintf(stdout, "NVME partition mounted successfully\n");
				} else {
					(void)fprintf(stdout, "NVME partition mount failed\n");
				}
			}
		} else {
			retValue = createAndMountPartition(deviceNode);
		}
	}
	else {
		(void)fprintf(stdout, "NVME Driver initialization failed\n");
	}

	return retValue;
}

// Function to convert the unit to bytes
uint64_t convertToBytes(const char* size)
{
	uint64_t multiplier = 1;
	size_t             len        = strlen(size);   /* PRQA S 2839*/
	char               unit       = size[len - 1];  // Get the last character (unit)

	// Convert to lowercase for simplicity
	unit = tolower(unit);

	// Set multiplier based on the unit
	switch (unit)
	{
	case 'k':
		multiplier = (uint64_t)1024;
		break;
	case 'm':
		multiplier = (uint64_t)(1024 * 1024);
		break;
	case 'g':
		multiplier = (uint64_t)(1024 * 1024 * 1024);
		break;
	default:
		break;
	}

	// Extract the numeric value and multiply by the multiplier
	return ((uint64_t)atoll(size) * multiplier);
}

void display_usage(const char* appname)
{
	(void)fprintf(
			stderr,
			"Usage: %s -p <file path> -r <record size><unit in k/K/m/M>"
			" -s <file size><unit in k/K/m/M/g/G> "
			"[-t count][-o 1][-c 1][-i 1]\n",
			appname);
	(void)fprintf(stderr, "\tt -    Test Repeat counter (For stress Test)\n");
	(void)fprintf(stderr, "\to -    Set extra file open flags (O_SYNC, O_DSYNC, O_RSYNC)\n");
	(void)fprintf(stderr, "\tc -    Display cache hit/miss ratio information\n\n");
	(void)fprintf(stderr, "\ti -    Initialize NVME Driver, create partitiona and mount\n\n");
	(void)fprintf(stderr, "Simple Example: %s -p / -r 512K -s 128M -o 1\n", appname);
	(void)fprintf(stderr, "Stress Test Example: %s -p / -r 512K -s 128M -t 100 -o 1\n", appname);
}

// Function to parse options and return the parsed information
uint8_t parseOptions(const int32_t argc, char* const argv[], struct ParsedOptions* options)
{
	int32_t opt;
	if (options == NULL)
	{
		(void)fprintf(stderr, "options is NULL\n");
		return 1;
	}

	(void)memset(options, 0, sizeof(struct ParsedOptions));
	options->repeatCount = 1;
	options->record_size[0] = '\0';
	options->file_size[0] = '\0';
	options->path[0] = '\0';

	const char* optionString = "t:p:r:s:o:c:i:";
	opt = getopt(argc, argv, optionString);
	while (opt != -1)
	{
		switch (opt)
		{
		case 't':
			options->repeatCount = (uint32_t)atol(optarg);
			break;
		case 'p':
			(void)strncpy(options->path, optarg, sizeof(options->path) - 1); /* PRQA S 2839*/
			options->path[sizeof(options->path) - 1] = '\0';
			break;
		case 'r':
			(void)strncpy(options->record_size, optarg, sizeof(options->record_size) - 1); /* PRQA S 2839*/
			options->record_size[sizeof(options->record_size) - 1] = '\0';
			break;
		case 's':
			(void)strncpy(options->file_size, optarg, sizeof(options->file_size) - 1); /* PRQA S 2839*/
			options->file_size[sizeof(options->file_size) - 1] = '\0';
			break;
		case 'o':
			options->syncFlag = (uint8_t)atoi(optarg);
			break;
		case 'c':
			options->cacheTestFlag = (uint8_t)atoi(optarg);
			break;
		case 'i':
			options->initNVME = (uint8_t)atoi(optarg);
			break;
		case '?':
			// Display usage and return an error code
			display_usage(argv[0]);
			return 1;
		default:
			break;
		}

		opt = getopt(argc, argv, optionString);
	}

	return 0;
}
