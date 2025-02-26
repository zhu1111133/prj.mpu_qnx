/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "VersionFileHandler.h"

#include "utils/ccrc_factory.h"
#include "utils/chrono_measurement.h"
#include "utils/icrc.h"
#include "utils/logging.h"

#include "ara/core/string.h"

#include <fstream>

namespace update_and_install
{

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::Log;

VersionFileHandler::VersionFileHandler(const ara::core::String& fileName) noexcept
{
    CHRONO_MEASUREMENT;
    versionFile = fileName;

    std::ifstream inFile(fileName.c_str());

    // Try to open the given file and read in the stored version numbers
    if (inFile.is_open())
    {  // File exists and is open now
        std::string line;
        uint32_t calcCrc;
        uint32_t readCrc;
        bool readValid = true;

        versionSWC = "";
        versionExec = "";
        line = "4711";  // Default value that will lead to invalid checksum

        std::string helper;
        static_cast<void>(getline(inFile, helper));
        versionSWC = helper.c_str();
        static_cast<void>(getline(inFile, helper));
        versionExec = helper.c_str();

        static_cast<void>(getline(inFile, line));
        readCrc = static_cast<uint32_t>(atoll(line.c_str()));
        inFile.close();

        // Check checksum
        line = "";
        line += versionSWC.c_str();
        line += versionExec.c_str();

        ara::core::String araHelper = line.c_str();
        auto crcResult = calculateCrc32(araHelper);

        if (crcResult)
        {
            calcCrc = static_cast<uint32_t>(crcResult.Value());
            // Compare the checksums
            readValid = (calcCrc == readCrc);
        }
        else
        {
            readValid = false;
        }

        if (!readValid)
        {  // Ensures that the versions are invalid
            versionSWC = "invalid";
            versionExec = "invalid";
            Log.LogError() << "CRC-Check of the versions failed - no valid versions could be read.";
        }

        // Set fileExists flag to true, as the data was obviously installed before
        fileExists = true;
    }
    else
    {  // File does not exist or cannot be read - initialize with 0
        ara::core::String noVersion = "0.0.0-0";
        fileExists = false;
        versionSWC = noVersion;
        versionExec = noVersion;

        Log.LogWarn() << "File '" << versionFile << "' could not be opened. Versions set to '" << noVersion << "'";
    }
}

bool
VersionFileHandler::getVersionFileAvailable() const noexcept
{
    CHRONO_MEASUREMENT;
    return fileExists;
}

const ara::core::String&
VersionFileHandler::getSoftwareClusterVersionString() const noexcept
{
    CHRONO_MEASUREMENT;
    return versionSWC;
}

const ara::core::String&
VersionFileHandler::getExecutableVersionString() const noexcept
{
    CHRONO_MEASUREMENT;
    return versionExec;
}

void
VersionFileHandler::setSoftwareClusterVersionString(const ara::core::String& version) noexcept
{
    CHRONO_MEASUREMENT;
    versionSWC = version;
}

void
VersionFileHandler::setExecutableVersionString(const ara::core::String& version) noexcept
{
    CHRONO_MEASUREMENT;
    versionExec = version;
}

void
VersionFileHandler::save() noexcept
{
    CHRONO_MEASUREMENT;
    std::ofstream outFile(versionFile.c_str());
    if (outFile.is_open())
    {
        // Calculate checksum
        ara::core::String line = "";
        line += versionSWC;
        line += versionExec;
        auto crcResult = calculateCrc32(line);

        if (crcResult)
        {
            outFile << versionSWC << std::endl;
            outFile << versionExec << std::endl;
            outFile << static_cast<uint32_t>(crcResult.Value()) << std::endl;
            if (outFile.bad())
            {
                Log.LogError() << "Persisting updated VersionInformation failed: Could not write to file";
                fileExists = false;
            }
            else
            {
                Log.LogDebug() << "VersionInformation written to file successfully";
                fileExists = true;
            }
        }
        else
        {
            Log.LogError() << "Writing VersionInformation failed: CRC failed";
        }
        outFile.close();
    }
    else
    {
        Log.LogError() << "something went wrong when trying to write to file";
    }
}

ara::core::Result<uint64_t>
VersionFileHandler::calculateCrc32(ara::core::String& data) noexcept
{
    CHRONO_MEASUREMENT;
    auto l_crcfactory = std::make_shared<CCrcFactory>();
    auto crc32 = l_crcfactory->create(32U, CrcAlgo::CRC_ETHERNET);
    if (!crc32)
    {
        Log.LogError() << "CRC32 object creation failed.";
        return ara::core::Result<uint64_t>::FromError(crc32.Error());
    }
    else
    {
        return crc32.Value()->calc(data, 0U, true);
    }
}

std::shared_ptr<IVersionFileHandler>
make_sharedVersionFileHandler(const ara::core::String& fileName)
{
    CHRONO_MEASUREMENT;
    return std::make_shared<VersionFileHandler>(fileName);
}

}  // namespace update_and_install
