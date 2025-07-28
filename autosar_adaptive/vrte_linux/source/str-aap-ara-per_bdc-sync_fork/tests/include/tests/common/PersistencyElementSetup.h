/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_ELEMENT_SETUP_H
#define PERSISTENCY_ELEMENT_SETUP_H

#include "filesystem.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

/// @brief Helper for handling files in the tests
class PersistencyElementSetupHelper
{
private:
    /// @brief Creates the file if not exist
    static bool
    CheckAndCreateFile(std::string filePath, bool& fileCreated, int flags = O_CREAT | O_RDWR)
    {
        bool result = false;
        int accessRet = access(filePath.c_str(), F_OK);
        if ((accessRet == -1) && (errno != ENOENT))
        {
            // access() call has failed
            std::cerr << "Unable to access file \"" << filePath << "\" errno:" << errno << " - " << strerror(errno)
                      << std::endl;
        }
        else if (accessRet == -1)
        {
            // file does not exist

            // setting the file mode to 660
            int fileDes = open(filePath.c_str(), flags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);
            if (fileDes == -1)
            {
                std::cerr << "Unable to create file \"" << filePath << "\" errno:" << errno << " - " << strerror(errno)
                          << std::endl;
            }
            else
            {
                // close the file descriptor
                int closeRet = close(fileDes);
                if (closeRet == -1)
                {
                    std::cerr << "Unable to close file desc \"" << filePath << "\" errno:" << errno << " - "
                              << strerror(errno) << std::endl;
                }
                else
                {
                    // file created successfully
                    fileCreated = true;
                    result = true;
                }
            }
        }
        else
        {
            // file exist
            fileCreated = false;
            result = true;
        }

        return result;
    }

    static const std::string
    masterFileName()
    {
        return std::string("master");
    }

    static const std::string
    crcFileName()
    {
        return std::string("crc");
    }

    static const std::string
    fileSep()
    {
        return std::string("/");
    }

public:
    /// @brief Computes the path of meta directory
    static std::string
    ComputePerMetaDirName(std::string perDbPath)
    {
        return perDbPath;
    }

    /// @brief Computes the path of meta file redundant path
    static std::string
    ComputePerMetaFileRedundantPath(std::string perDbPath, std::string perMetaFile)
    {
        return ComputePerMetaDirName(perDbPath) + fileSep() + perMetaFile;
    }

    /// @brief Computes the path of meta file CRC path
    static std::string
    ComputePerMetaFileCrcPath(std::string perDbPath)
    {
        return ComputePerMetaDirName(perDbPath) + fileSep() + crcFileName();
    }

    /// @brief Computes the path of master file path
    static std::string
    ComputePerMasterFilePath(std::string perDbPath)
    {
        return ComputePerMetaDirName(perDbPath) + fileSep() + masterFileName();
    }

    /// @brief Deletes the persistently element and the meta elements if present
    static bool
    DeletePerElemDb(std::string perElemDbPath)
    {
        bool result = true;
        auto perElemDbMstr = ComputePerMasterFilePath(perElemDbPath);
        // remove the main file
        remove(perElemDbMstr.c_str());
        // remove meta data files
        DIR* dirp = opendir(perElemDbPath.c_str());
        if (dirp != NULL)
        {
            dirent* dirEnt_p = NULL;
            do {
                dirEnt_p = readdir(dirp);
                if ((dirEnt_p != NULL) && (strcmp(dirEnt_p->d_name, ".") != 0) && (strcmp(dirEnt_p->d_name, "..") != 0))
                {
                    auto dbMetaDataPath = perElemDbPath + fileSep() + dirEnt_p->d_name;
                    remove(dbMetaDataPath.c_str());
                }
            }
            while (dirEnt_p != NULL);
            // close the directory
            closedir(dirp);
        }
        else
        {
            result = false;
        }
        // remove meta data dir
        rmdir(perElemDbPath.c_str());
        return result;
    }

    /// @brief Create the persistenety element, setsup the empty element and the meta elements as per
    /// configuration
    static bool
    SetupPerElemDb(std::string perElemDbPath, unsigned int cfgN, bool cfgCrc, bool force = false)
    {
        // if force flag is specified delete all files related to KVS
        if (force)
        {
            DeletePerElemDb(perElemDbPath);
        }
        // create the root dir
        bool result = Filesystem::CreateFolderRecursive(perElemDbPath);

        if (result)
        {
            bool fileCreated;
            // if redundancy is configured
            if ((cfgN > 0) || (cfgCrc == true))
            {
                // create the meta data files
                // create N files
                if (cfgN > 0)
                {
                    for (unsigned int i = 1; i <= cfgN; ++i)
                    {
                        result &= CheckAndCreateFile(
                            ComputePerMetaFileRedundantPath(perElemDbPath, std::to_string(i)), fileCreated);
                    }
                }
                // create crc file
                if (cfgCrc == true)
                {
                    result &= CheckAndCreateFile(ComputePerMetaFileCrcPath(perElemDbPath), fileCreated);
                }
            }

            // create the master file
            result &= CheckAndCreateFile(ComputePerMasterFilePath(perElemDbPath), fileCreated);
        }

        return result;
    }
};

#endif  // PERSISTENCY_ELEMENT_SETUP_H
