/*
  from zlib/contrib/minizip/miniunz.c
  miniunz.c
   Version 1.1, February 14h, 2010
   sample part of the MiniZip project - ( http://www.winimage.com/zLibDll/minizip.html )

         Copyright (C) 1998-2010 Gilles Vollant (minizip) ( http://www.winimage.com/zLibDll/minizip.html )

         Modifications of Unzip for Zip64
         Copyright (C) 2007-2008 Even Rouault

         Modifications for Zip64 support on both zip and unzip
         Copyright (C) 2009-2010 Mathias Svensson ( http://result42.com )
*/

/* zlib Copyright notice:

 (C) 1995-2024 Jean-loup Gailly and Mark Adler

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.

  Jean-loup Gailly        Mark Adler
  jloup@gzip.org          madler@alumni.caltech.edu
*/



/**
 * @file hb_zip.c
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 */
#ifndef _WIN32
#ifndef __USE_FILE_OFFSET64
#define __USE_FILE_OFFSET64
#endif
#ifndef __USE_LARGEFILE64
#define __USE_LARGEFILE64
#endif
#ifndef _LARGEFILE64_SOURCE
#define _LARGEFILE64_SOURCE
#endif
#ifndef _FILE_OFFSET_BIT
#define _FILE_OFFSET_BIT 64
#endif
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>
#include <utime.h>

#include "ota_log.h"
#include "ota_utils.h"
#include "unzip.h"
#include "hb_zip.h"
#include "veeprom_flag.h"

#define WRITEBUFFERSIZE (8192) /**< write buffer size */
#define MAXFILENAME (256) /**< the length of file name */

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char g_zip_buf[WRITEBUFFERSIZE] = { 0 }; /**< read and write buffer */
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief change the date/time of a file
 *
 * @param[in] filename: the filename of the file where date/time must be modified
 * @param[in] dosdate: the new date at the MSDos format (4 bytes)
 * @param[in] tmu_date: the SAME new date at the tm_unz format
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void change_file_date(const char *filename, uLong dosdate,
			     tm_unz tmu_date)
{
	struct utimbuf ut;
	struct tm      newdate;
	newdate.tm_sec = tmu_date.tm_sec;
	newdate.tm_min = tmu_date.tm_min;
	newdate.tm_hour = tmu_date.tm_hour;
	newdate.tm_mday = tmu_date.tm_mday;
	newdate.tm_mon = tmu_date.tm_mon;
	if (tmu_date.tm_year > 1900)
		newdate.tm_year = tmu_date.tm_year - 1900;
	else
		newdate.tm_year = tmu_date.tm_year;
	newdate.tm_isdst = -1;

	// coverity[cert_env33_c_violation:SUPPRESS]
	// coverity[cert_err33_c_violation:SUPPRESS]
	ut.actime = ut.modtime = mktime(&newdate);
	utime(filename, &ut);
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief create directory
 * mymkdir and change_file_date are not 100 % portable
 * As I don't know well Unix, I wait feedback for the unix portion
 *
 * @param[in] dirname: directory name
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t mymkdir(const char *dirname)
{
	int32_t ret = 0;
	errno = 0;
	ret = mkdir(dirname, 0775);
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Create a multi-level directory
 *
 * @param[in] newdir: directory path
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t makedir(const char *newdir)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	char   *buffer;
	char   *p;
	size_t len = (size_t)strlen(newdir);

	if (len <= (size_t)0)
		return -1;

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	buffer = (char *)malloc((len + 1UL));
	if (buffer == NULL) {
		OTA_LOGERR("Error allocating memory\n");
		return UNZ_INTERNALERROR;
	}
	strncpy(buffer, newdir, len + 1UL);

	if (buffer[len - 1UL] == '/') {
		buffer[len - 1UL] = '\0';
	}
	if (mymkdir(buffer) == 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buffer);
		return 0;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = buffer + 1;
	while (1) {
		char hold;

		while (*p != '\0' && *p != '\\' && *p != '/')
			p++;
		hold = *p;
		*p = '\0';
		if ((mymkdir(buffer) == -1) && (errno == ENOENT)) {
			OTA_LOGERR("couldn't create directory %s\n", buffer);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(buffer);
			return -1;
		}
		if (hold == '\0') {
			break;
		}
		*p++ = hold;
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(buffer);
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Unzip the current file
 *
 * @param[in] uf: Zip file descriptor
 * @param[in] opt_extract_without_path: Whether to decompress with path
 * @param[in] opt_overwrite: Overwrite old file flag
 * @param[in] password: Decompress password
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t do_extract_currentfile(unzFile	     uf,
				      const int32_t *popt_extract_without_path,
				      int32_t	    *popt_overwrite,
				      const char    *password)
{
	char	filename_inzip[256];
	char   *filename_withoutpath;
	char   *p;
	int32_t err = UNZ_OK;
	FILE   *fout = NULL;
	uInt	size_buf;

	unz_file_info64 file_info;
	//uLong ratio=0;
	err = unzGetCurrentFileInfo64(uf, &file_info, filename_inzip,
				      sizeof(filename_inzip), NULL, 0, NULL, 0);

	if (err != UNZ_OK) {
		OTA_LOGERR("error %d with zipfile in unzGetCurrentFileInfo\n",
			   err);
		return err;
	}

	size_buf = WRITEBUFFERSIZE;

	p = filename_withoutpath = filename_inzip;
	while ((*p) != '\0') {
		if (((*p) == '/') || ((*p) == '\\'))
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			filename_withoutpath = p + 1;
		p++;
	}

	if ((*filename_withoutpath) == '\0') {
		if ((*popt_extract_without_path) == 0) {
			//OTA_LOGINFO("creating directory: %s\n",filename_inzip);
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			(void)mymkdir(filename_inzip);
		}
	} else {
		const char *write_filename;
		int32_t	    skip = 0;

		if ((*popt_extract_without_path) == 0)
			write_filename = filename_inzip;
		else
			write_filename = filename_withoutpath;

		err = unzOpenCurrentFilePassword(uf, password);
		if (err != UNZ_OK) {
			OTA_LOGERR(
				"error %d with zipfile in unzOpenCurrentFilePassword\n",
				err);
		}

		if (((*popt_overwrite) == 0) && (err == UNZ_OK)) {
			char  rep = '\0';
			FILE *ftestexist;
			ftestexist = fopen64(write_filename, "rb");
			if (ftestexist != NULL) {
				(void)fclose(ftestexist);
				do {
					char	answer[128];
					int32_t ret;

					OTA_LOGINFO(
						"The file %s exists. Overwrite ? [y]es, [n]o, [A]ll: ",
						write_filename);
					ret = scanf("%1s", answer);
					if (ret != 1) {
						//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
						exit(EXIT_FAILURE);
					}
					rep = answer[0];
					if ((rep >= 'a') && (rep <= 'z'))
						rep -= 0x20;
				} while ((rep != 'Y') && (rep != 'N') &&
					 (rep != 'A'));
			}

			if (rep == 'N')
				skip = 1;
			if (rep == 'A')
				*popt_overwrite = 1;
		}
		if ((file_info.external_fa & 0xF0000000) == 0xA0000000) {
			int32_t filename_len =
				unzReadCurrentFile(uf, g_zip_buf, size_buf);
			// coverity[cert_str31_c_violation:SUPPRESS]
			g_zip_buf[filename_len] = '\0';
			OTA_LOGINFO("g_zip_buf is %s, filename_inzip = %s\n",
				    g_zip_buf, filename_inzip);
			int32_t symret = symlink(g_zip_buf, filename_inzip);
			if (symret != 0) {
				OTA_LOGERR("%s symlink error\n", g_zip_buf);
			}

			skip = 1;
		}

		if ((skip == 0) && (err == UNZ_OK)) {
			//coverity[misra_c_2012_rule_22_3_violation:SUPPRESS], ## violation reason SYSSW_V_22.3_01
			fout = fopen64(write_filename, "wb");

			/* some zipfile don't contain directory alone before file */
			if ((fout == NULL) &&
			    ((*popt_extract_without_path) == 0) &&
			    (filename_withoutpath != (char *)filename_inzip)) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				char c = *(filename_withoutpath - 1);
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				*(filename_withoutpath - 1) = '\0';
				makedir((const char *)write_filename);
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				*(filename_withoutpath - 1) = c;
				//coverity[misra_c_2012_rule_22_3_violation:SUPPRESS], ## violation reason SYSSW_V_22.3_01
				fout = fopen64(write_filename, "wb");
			}

			if (fout == NULL) {
				OTA_LOGERR("error opening %s\n",
					   write_filename);
			}
		}

		if (fout != NULL) {
			//OTA_LOGINFO(" extracting: %s\n",write_filename);

			do {
				err = unzReadCurrentFile(uf, g_zip_buf,
							 size_buf);
				if (err < 0) {
					OTA_LOGERR(
						"error %d with zipfile in unzReadCurrentFile\n",
						err);
					break;
				}
				if (err > 0)
					if (fwrite(g_zip_buf, (size_t)err, 1, fout) !=
					    1UL) {
						OTA_LOGERR(
							"error in writing extracted file\n");
						err = UNZ_ERRNO;
						break;
					}
			} while (err > 0);
			if (fout != NULL)
				(void)fclose(fout);

			if (err == 0)
				change_file_date(write_filename,
						 file_info.dosDate,
						 file_info.tmu_date);
		}

		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		(void)chmod(write_filename, (mode_t)((file_info.external_fa >> 16UL) & 0x1FFUL));
		if (err == UNZ_OK) {
			err = unzCloseCurrentFile(uf);
			if (err != UNZ_OK) {
				OTA_LOGERR(
					"error %d with zipfile in unzCloseCurrentFile\n",
					err);
			}
		} else
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			unzCloseCurrentFile(uf); /* don't lose the error */
	}

	return err;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief extract file
 *
 * @param[in] uf: Zip file descriptor
 * @param[in] opt_extract_without_path: Whether to decompress with path
 * @param[in] opt_overwrite: Overwrite old file flag
 * @param[in] password: Decompress password
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t do_extract(unzFile uf, int32_t opt_extract_without_path,
			  int32_t opt_overwrite, const char *password)
{
	uLong		  i;
	unz_global_info64 gi;
	int32_t		  err;

	err = unzGetGlobalInfo64(uf, &gi);
	if (err != UNZ_OK)
		OTA_LOGERR("error %d with zipfile in unzGetGlobalInfo \n", err);

	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	for (i = 0; i < gi.number_entry; i++) {
		if (do_extract_currentfile(uf, &opt_extract_without_path,
					   &opt_overwrite,
					   password) != UNZ_OK) {
			return -1;
		}
		if ((i + 1UL) < gi.number_entry) {
			err = unzGoToNextFile(uf);
			if (err != UNZ_OK) {
				OTA_LOGERR(
					"error %d with zipfile in unzGoToNextFile\n",
					err);
				return -1;
			}
		}
	}

	return 0;
}

void change_data_of_file(const char *filename, uLong dosdate, tm_unz tmu_date) {
	struct utimbuf ut;
	struct tm date_new;
	date_new.tm_sec = tmu_date.tm_sec;
	date_new.tm_min = tmu_date.tm_min;
	date_new.tm_hour = tmu_date.tm_hour;
	date_new.tm_mday = tmu_date.tm_mday;
	date_new.tm_mon = tmu_date.tm_mon;
	if (tmu_date.tm_year > 1900)
		date_new.tm_year = tmu_date.tm_year - 1900;
	else
		date_new.tm_year = tmu_date.tm_year;
	date_new.tm_isdst = -1;

	// coverity[cert_env33_c_violation:SUPPRESS]
	// coverity[cert_err33_c_violation:SUPPRESS]
	ut.actime = ut.modtime = mktime(&date_new);
	utime(filename, &ut);
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a file from a zip package
 *
 * @param[in] src: zip file path
 * @param[in] dest: decompression directory
 * @param[in] file_name: file name
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 #ifdef OTA_ZST_TAR
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_unzip_one(const char *src, const char *dest,
			  const char *file_name)
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_uncompress_one(const char *src, const char *dest,
			  const char *file_name)
#endif
{
	int32_t	    ret = 0;
	unzFile	    uf = NULL;
	const char *password = NULL;
	int32_t	    opt_do_extract_withoutpath = 0;
	int32_t	    opt_overwrite = 1;
	char	    dir_path[128] = { 0 };

	if (getcwd(dir_path, sizeof(dir_path)) == NULL) {
		OTA_LOGERR("get current directory absolute path error!\n");
		return -1;
	}
	uf = unzOpen64(src);
	if (uf == NULL) {
		OTA_LOGINFO("Cannot open %s or %s.zip\n", src, src);
		return -1;
	}
	if (chdir(dest))
		OTA_LOGWARN("%s is not exist, create it\n", dest);
	ret = unzLocateFile(uf, file_name, 0);
	if (ret != UNZ_OK) {
		unzClose(uf);
		OTA_LOGWARN("%d with zipfile in unzGoToNextFile, src: %s, file_name:%s, dest: %s\n", ret, src, file_name, dest);
		return -1;
	}
	if (do_extract_currentfile(uf, &opt_do_extract_withoutpath,
				   &opt_overwrite, password) != UNZ_OK) {
		unzClose(uf);
		OTA_LOGERR("extract file failed\n");
		return -1;
	}
	unzClose(uf);
	if (chdir(dir_path)) {
		OTA_LOGERR("change dir failed \n");
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Unzip file from src to dest
 *
 * @param[in] src: zip file path
 * @param[in] dest: decompression directory
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_uncompress(const char *src, const char *dest)
{
	int32_t	    ret_value = 0;
	unzFile	    uf = NULL;
	//const char *filename_to_extract=NULL;
	const char *password = NULL;
	int32_t	    opt_do_extract_withoutpath = 0;
	int32_t	    opt_overwrite = 1;
	char	    dir_path[128] = { 0 };

	if (dest == NULL || src == NULL) {
		OTA_LOGERR("destnation or source file is null\n");
		return -1;
	}
	if (getcwd(dir_path, sizeof(dir_path)) == NULL) {
		OTA_LOGERR("get current directory absolute path error!\n");
		return -1;
	}
	uf = unzOpen64(src);
	if (uf == NULL) {
		OTA_LOGERR("Cannot open %s or %s.zip\n", src, src);
		return -1;
	}
	if (chdir(dest)) {
		OTA_LOGERR("%s is not exist, create it\n", dest);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		makedir((const char *)dest);
		if (chdir(dest)) {
			OTA_LOGERR("change dir failed \n");
			unzClose(uf);
			return -1;
		}
		//return -1;
	}

	ret_value = do_extract(uf, opt_do_extract_withoutpath, opt_overwrite,
			       password);
	unzClose(uf);
	if (chdir(dir_path)) {
		OTA_LOGERR("change dir failed \n");
		return -1;
	}
	return ret_value;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether there is a image file in the zip file
 *
 * @param[in] zipfile:zip file path
 * @param[in] file_name: image file name
 *
 * @retval =0: unfind
 * @retval =1: find
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_zip_has_file(const char *zipfile, const char *file_name)
{
	unzFile		  uf = NULL;
	uint64_t	  i;
	int32_t		  has_file = 0;
	unz_global_info64 gi;
	int32_t		  err;
	char		  filename_inzip[256];
	unz_file_info64	  file_info;

	if (zipfile == NULL) {
		OTA_LOGERR("error:no zip file\n");
		return -1;
	}
	uf = unzOpen64(zipfile);
	if (uf == NULL) {
		OTA_LOGERR("open %s failed\n", zipfile);
		return -1;
	}
	err = unzGetGlobalInfo64(uf, &gi);
	if (err != UNZ_OK) {
		OTA_LOGERR("error %d with zipfile in unzGetGlobalInfo \n", err);
		unzClose(uf);
		return -1;
	}
	for (i = 0; i < gi.number_entry; i++) {
		memset(filename_inzip, 0, sizeof(filename_inzip));
		err = unzGetCurrentFileInfo64(uf, &file_info, filename_inzip,
					      sizeof(filename_inzip), NULL, 0,
					      NULL, 0);
		if (err != UNZ_OK) {
			OTA_LOGERR(
				"error %d with zipfile in unzGetCurrentFileInfo\n",
				err);
			unzClose(uf);
			return -1;
		}
		// OTA_LOGINFO("file name in zip:%s\n", filename_inzip);
		if (0 == strncmp(filename_inzip, file_name, strlen(file_name))) {
			OTA_LOGINFO("in zip has file:%s\n", file_name);
			has_file = 1;
			break;
		}
		if ((i + 1UL) < gi.number_entry) {
			err = unzGoToNextFile(uf);
			if (err != UNZ_OK) {
				OTA_LOGERR(
					"error %d with zipfile in unzGoToNextFile\n",
					err);
				break;
			}
		}
	}
	unzClose(uf);
	return has_file;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the uncompressed size of the zip file
 *
 * @param[in] zipfile: zip file path
 * @param[in] img_size: image file size
 *
 * @retval other: the uncompressed size of the zip file
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int64_t hb_get_zip_size(const char *zipfile, uint64_t *img_size)
{
	unzFile		  uf = NULL;
	uint64_t	  i;
	uint64_t	  total_size = 0;
	unz_global_info64 gi;
	int32_t		  err;
	char		  filename_inzip[256];
	unz_file_info64	  file_info;
	//char name_tmp[4] = {0};

	if (zipfile == NULL) {
		OTA_LOGERR("no zip file\n");
		return -1;
	}
	uf = unzOpen64(zipfile);
	if (uf == NULL) {
		OTA_LOGERR("open %s failed\n", zipfile);
		return -1;
	}
	err = unzGetGlobalInfo64(uf, &gi);
	if (err != UNZ_OK) {
		OTA_LOGERR("error %d with zipfile in unzGetGlobalInfo \n", err);
	}
	//OTA_LOGINFO("entry: %d\n",gi.number_entry);
	for (i = 0; i < gi.number_entry; i++) {
		memset(filename_inzip, 0, sizeof(filename_inzip));
		err = unzGetCurrentFileInfo64(uf, &file_info, filename_inzip,
					      sizeof(filename_inzip), NULL, 0,
					      NULL, 0);
		if (err != UNZ_OK) {
			OTA_LOGERR(
				"error %d with zipfile in unzGetCurrentFileInfo\n",
				err);
			unzClose(uf);
			return -1;
		}
		OTA_LOGDEBUG("file name in zip:%s\n", filename_inzip);
		if (is_xxx_file(filename_inzip, "img")) {
			*img_size += file_info.uncompressed_size;
		}
		total_size += file_info.uncompressed_size;
		OTA_LOGDEBUG("len:%llu\n", file_info.uncompressed_size);
		if ((i + 1UL) < gi.number_entry) {
			err = unzGoToNextFile(uf);
			if (err != UNZ_OK) {
				OTA_LOGERR(
					"error %d with zipfile in unzGoToNextFile\n",
					err);
				break;
			}
		}
	}
	unzClose(uf);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return total_size;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the size of all zip file in the zip file
 *
 * @param[in] path: zip file path
 *
 * @retval other: file size
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int64_t hb_all_image_size(const char *path)
{
	uint64_t total_size = 0;
	uint64_t tmp_size = 0;
	int64_t	 ret = 0;
	DIR	*dir = NULL;

	struct dirent *ptr = NULL;

	if (path == NULL) {
		OTA_LOGERR("no zip file\n");
		return -1;
	}
	if ((dir = opendir(path)) == NULL) {
		OTA_LOGERR("Open dir error...\n");
		return -1;
	}
	while ((ptr = readdir(dir)) != NULL) {
		tmp_size = 0;
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (strcmp(ptr->d_name, ".") == 0 ||
		    strcmp(ptr->d_name, "..") ==
			    0) ///current dir OR parent dir
			continue;
		else {
			#ifdef __QNX__
			if (8U == (unsigned char)8) {
			#else
			if (ptr->d_type == (unsigned char)8) {
			#endif
				//OTA_LOGINFO("file name:%s\n", ptr->d_name);
				if (0 == is_xxx_file(ptr->d_name, "zip"))
					continue;
				ret = hb_get_zip_size(ptr->d_name, &tmp_size);
				OTA_LOGINFO("zip name:%s, image size:%lu\n",
				    ptr->d_name, tmp_size);
				if (ret < 0) {
					OTA_LOGERR("get zip size error\n");
					closedir(dir);
					return -1;
				}
				total_size += tmp_size;
			}
		}
	}
	closedir(dir);
	return (int64_t)total_size;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the size of the largest zip file in the zip file
 *
 * @param[in] path: zip file path
 *
 * @retval other: file size
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int64_t hb_get_max_zip_size(const char *path)
{
	uint64_t       img_size = 0;
	DIR	      *dir = NULL;
	int64_t	       tmp_size = 0, max_size = 0;
	struct dirent *ptr = NULL;
	char	       dir_path[128] = { 0 };

	if (getcwd(dir_path, sizeof(dir_path)) == NULL) {
		OTA_LOGERR("get current directory absolute path error!\n");
		return -1;
	}
	if (path == NULL) {
		OTA_LOGERR("no zip file\n");
		return -1;
	}
	if (chdir(path)) {
		OTA_LOGERR("change dir:%s failed \n", path);
		return -1;
	}
	if ((dir = opendir(path)) == NULL) {
		OTA_LOGERR("Open dir error...\n");
		return -1;
	}
	while ((ptr = readdir(dir)) != NULL) {
		img_size = 0;
		if (strcmp(ptr->d_name, ".") == 0 ||
		    strcmp(ptr->d_name, "..") ==
			    0) ///current dir OR parent dir
			continue;
		else {
			#ifdef __QNX__
			if (8U == (unsigned char)8) {
			#else
			if (ptr->d_type == (unsigned char)8) {
			#endif
				//OTA_LOGINFO("file name:%s\n", ptr->d_name);
				if (0 == is_xxx_file(ptr->d_name, "zip"))
					continue;
				tmp_size = hb_get_zip_size(ptr->d_name, &img_size);
				if (tmp_size < 0) {
					OTA_LOGERR("get zip size error\n");
					closedir(dir);
					return -1;
				}
				OTA_LOGINFO("zip name:%s, zip size:%ld\n", ptr->d_name,
				    tmp_size);
				if (max_size < tmp_size) {
					max_size = tmp_size;
				}
			}
		}
	}
	closedir(dir);
	if (chdir(dir_path)) {
		OTA_LOGERR("change dir:%s failed \n", dir_path);
		return -1;
	}
	return max_size;
}

#ifdef OTA_ZST_TAR
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a file from a package
 *
 * @param[in] src: pkg file path
 * @param[in] dest: decompression directory
 * @param[in] file_name: file name
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_uncompress_one(const char *src, const char *dest,
			  const char *file_name)
{
	int ret = 0;

	char output_img_path[ARRAY_256];

	(void)snprintf(output_img_path, ARRAY_256, "%s/%s", dest, file_name);
	size_t len = strlen(output_img_path);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (len >= 4U && strcmp(output_img_path + len - 4U, ".zst") == 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		output_img_path[len - 4U] = '\0';
	}

	if (NULL != strstr(src, "zip")) {
		ret = hb_unzip_one(src, dest, file_name);
	} else if (NULL != strstr(src, "tar")) {
		if (NULL == strstr(file_name, IMG_COMPRESS_METHOD))
			ret = untar(src, file_name, dest);
		else {
			ret = ota_untar_unzst_to_file(src, file_name, output_img_path, NULL);
		}
	} else {
		OTA_LOGERR("unknown file formate %s\n", src);
		ret = -1;
	}

	if (ret < 0)
		OTA_LOGERR("hb_uncompress_one %s from %s failed\n", file_name, src);

	return ret;
}
#endif

