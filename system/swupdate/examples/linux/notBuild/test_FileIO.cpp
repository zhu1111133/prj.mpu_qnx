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

/// @file         examples/linux/test_FileIO.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include <sys/param.h>
#include <stdlib.h>
#include <libgen.h>
#include <fstream>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "typesdefine.hpp"
#include "fileUtility.hpp"
#include "timehelper.hpp"

using namespace bosch::bsw::swupdate::utl;
using namespace std;

static const size_t BUFFER_SIZE = 4096;
static const size_t FILE_SIZE = (size_t)1024 * 1024 * 1024 * 8;
char* progname;

void usage()
{
    printf("Usage: %s [-m mode] [-i filename] [-o filename] [-b size] [-f size]\n",
           progname);
    printf("-m: test mode, r/w, 'r' test read, 'w' test write, or rw, test read and write.\n");
    printf("-i: input file for testing read.\n");
    printf("-o: output file for testing write.\n");
    printf("-b: buffer size for testing read or write.\n");
    printf("-f: file size for testing write.\n");
    exit(-1);
}

enum class Mode
{
    Unknown = 0,
    Read = 1,
    Write = 2,
    ReadWrite = 3,
};

void testRead(const String& filename, size_t bufferSize)
{
    if (filename.empty()) {
        usage();
    }
    // std::ifstream ifs(filename.c_str());
    // char* buffer = new char[bufferSize];
    // UInt64 start = TimeHelper::Instance().getCurrentMillisecond();
    // while (ifs.good() && !ifs.eof()) {
    //     ifs.read(buffer, bufferSize);
    // }
    FILE* fp = fopen(filename.c_str(), "rb");
    char* buffer = new char[bufferSize];
    size_t len = 0;
    UInt64 start = TimeHelper::Instance().getCurrentMillisecond();
    do {
        len = fread(buffer, 1, bufferSize, fp);
    } while (len != 0);
    fclose(fp);

    UInt64 end = TimeHelper::Instance().getCurrentMillisecond();
    UInt64 wholeTime = (end - start) / 1000;
    size_t fileSize = fileGetSize(filename) / 1024;
    UInt64 speed = (double)fileSize / wholeTime;
    cout << "test read:" << endl;
    cout << "time: " << wholeTime << " seconds" << endl;
    cout << "bufferSize: " << bufferSize / 1024 << " KB" << endl;
    cout << "fileSize: " << fileSize << " KB" << endl;
    cout << "speed: " << speed << " KB/seconds" << endl;
    delete[] buffer;
}

void testWrite(const String& filename, size_t bufferSize, size_t fileSize)
{
    if (filename.empty()) {
        usage();
    }
    std::ofstream ofs(filename.c_str());
    char* buffer = new char[bufferSize];
    UInt64 start = TimeHelper::Instance().getCurrentMillisecond();
    while (ofs.good() && !ofs.eof() && ofs.tellp() < fileSize) {
        ofs.write(buffer, bufferSize);
    }
    UInt64 end = TimeHelper::Instance().getCurrentMillisecond();
    UInt64 wholeTime = (end - start) / 1000;
    size_t nfileSize = fileSize / 1024;
    UInt64 speed = (double)nfileSize / wholeTime;
    cout << "test write:" << endl;
    cout << "time: " << wholeTime << " seconds" << endl;
    cout << "bufferSize: " << bufferSize / 1024 << " KB" << endl;
    cout << "fileSize: " << nfileSize << " KB" << endl;
    cout << "speed: " << speed << " KB/seconds" << endl;
    delete[] buffer;
}

void testReadWrite(const String& inFile, const String& outFile, size_t bufferSize)
{
    if (inFile.empty() || outFile.empty()) {
        usage();
    }
    std::ifstream ifs(inFile.c_str());
    std::ofstream ofs(outFile.c_str());
    char* buffer = new char[bufferSize];
    UInt64 start = TimeHelper::Instance().getCurrentMillisecond();
    while (ifs.good() && !ifs.eof() && ofs.good()) {
        ifs.read(buffer, bufferSize);
        ofs.write(buffer, bufferSize);
    }
    UInt64 end = TimeHelper::Instance().getCurrentMillisecond();
    UInt64 wholeTime = (end - start) / 1000;
    size_t fileSize = fileGetSize(inFile) / 1024;
    UInt64 speed = (double)fileSize / wholeTime;
    cout << "test read write:" << endl;
    cout << "time: " << wholeTime << " seconds" << endl;
    cout << "bufferSize: " << bufferSize / 1024 << " KB" << endl;
    cout << "fileSize: " << fileSize << " KB" << endl;
    cout << "speed: " << speed << " KB/seconds" << endl;
    delete[] buffer;
}

int main(int argc, char** argv)
{
    int c;
    Mode mode = Mode::Unknown;
    char* type = nullptr;
    String inputFile;
    String outputFile;
    size_t bufferSize = 0;
    size_t fileSize = 0;
    progname = basename(argv[0]);

    while ((c = getopt(argc, argv, "m:i:o:b:f:")) != -1) {
        switch (c) {
        case 'm':
            type = strdup(optarg);
            if (strcmp(type, "r") == 0) {
                mode = Mode::Read;
                free(type);
            }
            else if (strcmp(type, "w") == 0) {
                mode = Mode::Write;
                free(type);
            }
            else if (strcmp(type, "rw") == 0) {
                mode = Mode::ReadWrite;
                free(type);
            }
            else {
                free(type);
                usage();
            }
            break;
        case 'i':
            inputFile = strdup(optarg);
            break;
        case 'o':
            outputFile = strdup(optarg);
            break;
        case 'b':
            bufferSize = std::stoi(strdup(optarg));
            break;
        case 'f':
            fileSize = std::stoi(strdup(optarg));
            break;
        default:
            usage();
            break;
        }
    }

    if (bufferSize == 0) bufferSize = BUFFER_SIZE;
    if (fileSize == 0) fileSize = FILE_SIZE;

    switch (mode) {
    case Mode::Read:
        testRead(inputFile, bufferSize);
        break;
    case Mode::Write:
        testWrite(outputFile, bufferSize, fileSize);
        break;
    case Mode::ReadWrite:
        testReadWrite(inputFile, outputFile, bufferSize);
        break;
    default:
        usage();
        break;
    }

    return 0;
}