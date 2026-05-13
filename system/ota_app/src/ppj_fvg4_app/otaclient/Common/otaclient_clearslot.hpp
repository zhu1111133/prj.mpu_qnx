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

/// @file         src/lib/app/otaclient_cmdline.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef OTACLIENT_CLEARSLOT_HPP
#define OTACLIENT_CLEARSLOT_HPP

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <regex>
#include <sstream>
#include <string>
#include <sys/mount.h>
#include <sys/wait.h>
#include <tuple>
#include <unistd.h>
#include <vector>
extern "C" {
#include "ota_boot_control.h"
}
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{

struct PartitionInfo {
    String full_path;    // full path of the device, e.g. "/dev/hd0.11406AE2-5098-0E47-B0BF-417F04CE5B4B.vbmeta_a"
    String device_name;  // device name, e.g. "/dev/hd0"
    String UUID;         // UUID of the device, e.g. "11406AE2-5098-0E47-B0BF-417F04CE5B4B" or "efi"
    String partition;    // partition name, e.g. "vbmeta"
    String slot;         // slot (e.g. "_a" or "_b")
};

struct CleanupResult {
    Bool success;
    Int32 errorCode;
    String errorMsg;
    Vector<PartitionInfo> freedDevices;
    size_t freedBytes;
};

struct InvalidateResult {
    Bool success;
    Int32 errorCode;
    String errorMsg;
};

struct FormatResult {
    Bool success;
    String errorMsg;
};

// Execute a shell command and capture its output
inline String execCmd(const String& cmd) {
    Array<Char, 256> buffer{};
    String result;
    FILE* const pipe = popen(cmd.c_str(), "r");
    if (pipe == nullptr) {
        return "";
    }

    const auto fd = fileno(pipe);
    ssize_t readBytes = read(fd, buffer.data(), buffer.size());
    while (readBytes > 0) {
        for (ssize_t index = 0; index < readBytes; ++index) {
            result.push_back(buffer[static_cast<size_t>(index)]);
        }
        readBytes = read(fd, buffer.data(), buffer.size());
    }

    const auto closeRc = pclose(pipe);
    //static_cast<void>(closeRc);
    return result;
}

// Execute a shell command and return its status code
inline Int32 execCmdStatus(const String& cmd) {
    const pid_t pid = fork();
    if (pid < 0) {
        return -1;
    }

    if (pid == 0) {
        const auto execRc = execl("/bin/sh", "sh", "-c", cmd.c_str(), static_cast<Char*>(nullptr));
        _exit(127);
    }

    Int32 status = 0;
    const pid_t waitRc = waitpid(pid, &status, 0);
    if (waitRc < 0) {
        return -1;
    }

    const UInt32 uStatus = static_cast<UInt32>(status);
    if ((uStatus & 0x7FU) == 0U) {
        UInt32 temp = (uStatus >> 8U) & 0xFFU;
        return static_cast<Int32>(temp);
    }

    return -1;
}

inline String shellQuote(const String& value) {
    String quoted = "'";
    for (const Char c : value) {
        if (c == '\'') {
            quoted += "'\\''";
        } else {
            quoted += c;
        }
    }
    quoted += "'";
    return quoted;
}

// Parse ls -l /dev/hd0.* to get all partitions with their device, UUID, partition name and slot info
inline Vector<PartitionInfo> getAllPartitions() {
    Vector<PartitionInfo> partitions;
    
    const String output = execCmd("ls -1 /dev/hd0.* 2>/dev/null");
    size_t start = 0U;

    while (start < output.length()) {
        const size_t end = output.find('\n', start);
        String line;
        if (end == String::npos) {
            line = output.substr(start);
            start = output.length();
        } else {
            line = output.substr(start, end - start);
            start = end + 1U;
        }

        // remove trailing newline characters
        while (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        // check if the line ends with _a or _b
        if (line.length() < 3U) {
            continue;
        }
        String suffix = line.substr(line.length() - 2U);
        if (suffix != "_a" && suffix != "_b") {
            continue;
        }

        PartitionInfo info{};
        info.full_path = line;
        info.slot = std::move(suffix);  // use move to avoid copy
        
        // remove _a/_b suffix
        const String withoutSuffix = line.substr(0, line.length() - 2U);
        
        // find the first and last dot positions
        const size_t firstDot = withoutSuffix.find('.');
        const size_t lastDot = withoutSuffix.find_last_of('.');
        
        if (firstDot != String::npos) {
            // device: part before the first dot
            info.device_name = withoutSuffix.substr(0, firstDot);
        } else {
            info.device_name = withoutSuffix;
            info.UUID = "";
            info.partition = "";
            partitions.push_back(info);
            continue;
        }
        
        if (lastDot != String::npos && lastDot != firstDot) {
            // layout: /dev/hd0.{UUID}.{partition}
            // UUID: content between the first dot and the last dot
            info.UUID = withoutSuffix.substr(firstDot + 1, lastDot - firstDot - 1);
            // partition: content after the last dot
            info.partition = withoutSuffix.substr(lastDot + 1);
        }
        
        partitions.push_back(info);
    }
    
    return partitions;
}

inline Vector<PartitionInfo> getInactivePartitions(Int32 currentSide) {
    Vector<PartitionInfo> inactivePartitions;
    
    // Whitelist: partitions that are known to be safe to clear
    Vector<String> partitionWhiteList = {
        //"boot",       // boot partition
        //"uboot",      // uboot partition
        //"bl31",       // bl31 partition
        //"acore_cfg",  // acore_cfg partition
        //"vbmeta",     // vbmeta partition
        //"optee",      // optee partition
        "system",     // system partition
        "basesystem", // base system partition
        "asw",        // application  partition
        "bsw",        // base  partition
        "dataset"     // dataset partition
    };
    
    const auto partitions = getAllPartitions();
    for (const auto& info : partitions) {
        // check if the partition is in the whitelist
        Bool inWhitelist = false;
        for (const auto& p : partitionWhiteList) {
            if (info.partition == p) {
                inWhitelist = true;
                break;
            }
        }
        
        // Extract side value (0=A, 1=B)
        Int32 side = (info.slot == "_a") ? 0 : 1;
        
        // Only return partitions that are in the whitelist and are on the inactive side
        if (inWhitelist && side != currentSide) {
            inactivePartitions.push_back(info);
        }
    }
    
    return inactivePartitions;
}

// Format a partition as an empty QNX6 file system
inline FormatResult formatPartition(const String& device) {
    // First, try to unmount
    String mountPoint = execCmd("mount | awk -v dev=" + shellQuote(device) + " '$1==dev {print $2; exit}'");
    while (!mountPoint.empty() && (mountPoint.back() == '\n' || mountPoint.back() == '\r')) {
        mountPoint.pop_back();
    }
    if (!mountPoint.empty()) {
        if (umount(mountPoint.c_str(), 1) != 0) {
            return {false, "Failed to unmount " + mountPoint + " for " + device};
        }
    }
    
    // Execute formatting
    const String cmd = "mkqnx6fs -q " + device;
    const auto ret = execCmdStatus(cmd);
    
    if (ret != 0) {
        return {false, "mkqnx6fs failed with exit code " + std::to_string(ret)};
    }
    
    return {true, ""};
}

// Main API: Free inactive partition
inline CleanupResult freeInactivePartition(Int32 currentSide) {
    CleanupResult result{false, 0, "", {}, 0U};

    if (currentSide != 0 && currentSide != 1) {
        result.errorMsg = "Invalid currentSide, expected 0(a) or 1(b)";
        result.errorCode = 1;
        return result;
    }
    
    // 1. Get the list of inactive partitions
    Vector<PartitionInfo> inactiveDevices = getInactivePartitions(currentSide);
    if (inactiveDevices.empty()) {
        result.errorMsg = "No inactive partitions found";
        result.errorCode = 2;
        return result;
    }
    
    // 2. Clear each inactive  partition
    for (const auto& device : inactiveDevices) {
        const FormatResult formatResult = formatPartition(device.full_path);
        if (!formatResult.success) {
            result.errorMsg = "Failed to format " + device.full_path + ": " + formatResult.errorMsg;
            result.errorCode = 3;
            return result;
        }
        result.freedDevices.push_back(device);
    }

    result.success = true;
    
    return result;
}

// Main API: Invalidate inactive partition
inline InvalidateResult invalidateInactivePartition(Int32 currentSide) {
    InvalidateResult result{false, 0, ""};

    if (currentSide != 0 && currentSide != 1) {
        result.errorMsg = "Invalid currentSide, expected 0(a) or 1(b)";
        result.errorCode = 1;
        return result;
    }
    
    Int32 oppositeSide = (currentSide == 0) ? 1 : 0;
    Int32 ret = ota_set_slot_unbootable(oppositeSide);
    if (ret != 0) {
        result.errorMsg = "Failed to set slot unbootable for side " + std::to_string(oppositeSide);
        result.errorCode = 3;
        return result;
    }

    result.success = true;
    
    return result;
}



}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // OTACLIENT_CLEARSLOT_HPP
