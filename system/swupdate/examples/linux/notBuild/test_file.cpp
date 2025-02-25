/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_file.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include "fileUtility.hpp"
#include <iostream>
#include <unistd.h>
#include <sys/param.h>
#include <stdlib.h>
#include <libgen.h>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "typesdefine.hpp"

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

char* progname;

void usage()
{
    printf("Usage: %s [-t type] [-s|-e|-m|-n|-b|-d|-c] [filename1] [filename2]\n",
           progname);
    printf("-b: get path dirname.\n");
    printf("-c: create dir.\n");
    printf("-d: delete file or dir.\n");
    printf("-e: check file exists.\n");
    printf("-m: move file/dir.\n");
    printf("-n: get path filename.\n");
    printf("-s: get file/dir size.\n");
    printf("-t: type f means file, d means dir.\n");
    exit(-1);
}

enum class Mode
{
    Unknown = 0,
    GetFileDir = 1,
    CreateDir = 2,
    DeleteFile = 3,
    DeleteAllFiles = 4,
    CheckExist = 5,
    GetFileName = 6,
    GetSize = 7,
    MoveFile = 8,
};

enum class Type
{
    unknown = 0,
    file = 1,
    dir = 2
};

int main(int argc, char** argv)
{
    int c;
    Mode mode = Mode::Unknown;
    char* type = nullptr;
    Type fileType = Type::unknown;
    char* path = nullptr;
    char* newpath = nullptr;
    String name;
    String dir;

    progname = basename(argv[0]);

    while ((c = getopt(argc, argv, "bcdemnst:")) != -1) {
        switch (c) {
        case 'b':
            if (mode != Mode::Unknown)
                usage();
            mode = Mode::GetFileDir;
            break;
        case 'c':
            if (mode != Mode::Unknown)
                usage();
            mode = Mode::CreateDir;
            break;
        case 'd':
            if (mode != Mode::Unknown)
                usage();
            if (fileType == Type::file) {
                mode = Mode::DeleteFile;
            }
            else if (fileType == Type::dir) {
                mode = Mode::DeleteAllFiles;
            }
            break;
        case 'e':
            if (mode != Mode::Unknown)
                usage();
            mode = Mode::CheckExist;
            break;
        case 'm':
            if (mode != Mode::Unknown)
                usage();
            mode = Mode::MoveFile;
            break;
        case 'n':
            if (mode != Mode::Unknown)
                usage();
            mode = Mode::GetFileName;
            break;
        case 's':
            if (mode != Mode::Unknown)
                usage();
            mode = Mode::GetSize;
            break;
        case 't':
            type = strdup(optarg);
            if (strcmp(type, "f") == 0) {
                fileType = Type::file;
                free(type);
            }
            else if (strcmp(type, "d") == 0) {
                fileType = Type::dir;
                free(type);
            }
            else {
                free(type);
                usage();
            }
            break;
        default:
            usage();
        }
    }
    path = argv[optind];
    switch (mode) {
    case Mode::GetFileDir:
        dir = fileGetDir(path);
        std::cout << "dir: " << dir << std::endl;
        break;
    case Mode::CreateDir:
        if (createDir(path)) {
            std::cout << "create dir successfully: " << path << std::endl;
        }
        else {
            std::cout << "create dir failed" << std::endl;
        }
        break;
    case Mode::DeleteFile:
        if (fileType == Type::file) {
            deleteFile(path);
        }
        else if (fileType == Type::dir) {
            deleteAllFiles(path);
        }
        else {
            usage();
        }
        break;
    case Mode::DeleteAllFiles:
        if (fileType == Type::dir) {
            deleteAllFiles(path);
        }
        else {
            usage();
        }
        break;
    case Mode::CheckExist:
        if (fileType == Type::file) {
            if (fileExists(path)) {
                std::cout << path << " exists" << std::endl;
            }
            else {
                std::cout << path << " not exist" << std::endl;
            }
        }
        else {
            usage();
        }
        break;
    case Mode::GetFileName:
        name = fileGetName(path);
        std::cout << "file name: " << name << std::endl;
        break;
    case Mode::GetSize:
        if (fileType == Type::file) {
            size_t size = fileGetSize(path);
            std::cout << "file size: " << size << std::endl;
        }
        else {
            size_t size = dirGetSize(path);
            std::cout << "dir size: " << size << std::endl;
        }
        break;
    case Mode::MoveFile:
        newpath = argv[optind + 1];
        if (newpath == nullptr) {
            usage();
        }
        renameFile(path, newpath);
        std::cout << "rename " << path << " to " << newpath << std::endl;
        break;
    default:
        usage();
        break;
    }

    return 0;
}