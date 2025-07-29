#ifndef COMMON_MEMORY_HELPER_H
#define COMMON_MEMORY_HELPER_H

#include "ara/core/span.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#if defined(__linux__)
    #include <sys/sysmacros.h>
#elif defined(__QNX__)
    #include <sys/mman.h>
#endif

namespace tests
{

/// @brief Type representing a memory mapping.
struct MemoryMapping
{
    /// @brief Enumeration of different kinds of mappings.
    enum class Kind : unsigned
    {
        // clang-format off
        UNKNOWN   = 0U,
        ANONYMOUS = 1U << 0U,
        STACK     = 1U << 1U,
        HEAP      = 1U << 2U,
        BSS       = 1U << 3U,
        VVAR      = 1U << 4U,
        VDSO      = 1U << 5U,
        VSYSCALL  = 1U << 6U,
        FILE      = 1U << 7U,
        // clang-format on
    };

    /// @brief Permission states that a memory mapping may have.
    struct Permissions
    {
        bool read    : 1;
        bool write   : 1;
        bool execute : 1;
        bool shared  : 1;
    };

    // data members
    std::uintptr_t addr_start {};
    std::uintptr_t addr_end {};
    Permissions perms {};
    off_t offset {};  // if memory mapped file, offset in file, otherwise 0
    dev_t device {};  // if memory mapped file, device containing file, otherwise 0
    ino_t inode {};   // if memory mapped file, inode of file, otherwise 0
    std::string path;
    Kind kind = Kind::UNKNOWN;

    /// @brief Compares using kind, then base address, and then size.
    [[nodiscard]] friend bool
    operator<(const MemoryMapping& lhs, const MemoryMapping& rhs) noexcept
    {
        if (lhs.kind != rhs.kind)
        {
            auto lhs_kind = static_cast<unsigned>(lhs.kind);
            auto rhs_kind = static_cast<unsigned>(rhs.kind);
            return lhs_kind < rhs_kind;
        }
        if (lhs.addr_start != rhs.addr_start)
        {
            return lhs.addr_start < rhs.addr_start;
        }
        else
        {
            auto lhs_size = lhs.addr_end - lhs.addr_start;
            auto rhs_size = rhs.addr_end - lhs.addr_start;
            return lhs_size < rhs_size;
        }
    }

    /// @brief Representation matching /proc/[pid]/maps on Linux.
    friend std::ostream&
    operator<<(std::ostream& os, const MemoryMapping& map)
    {
        // stream output locally
        std::stringstream ss;
        ss.fill('0');
        // clang-format off
        ss << std::hex << std::setw(8) << map.addr_start << '-'
           << std::hex << std::setw(8) << map.addr_end   << ' '
           << (map.perms.read    ? 'r' : '-')
           << (map.perms.write   ? 'w' : '-')
           << (map.perms.execute ? 'x' : '-')
           << (map.perms.shared  ? 's' : 'p') << ' '
           << std::hex << std::setw(8) << map.offset        << ' '
           << std::hex << std::setw(2) << major(map.device) << ':'
           << std::hex << std::setw(2) << minor(map.device) << ' '
           << std::dec << map.inode << ' ';
        // clang-format on

        // save flags
        auto old_flags = os.flags();

        // stream into output
        os.flags(std::ios(nullptr).flags());
        if (map.kind == MemoryMapping::Kind::ANONYMOUS)
        {
            os << ss.str();
        }
        else
        {
            os.width(25 + sizeof(void*) * 6 - 1);
            os << std::left << ss.str() << ' ' << map.path;
        }

        // restore flags
        os.flags(old_flags);
        return os;
    }
};

/// @brief Helper for accessing process memory.
class MemoryHelper
{
public:
    /// @brief   Appends list of all memory mappings from current process to output vector.
    /// @details If this function fails, it may still append elements to the vector.
    [[nodiscard]] static testing::AssertionResult
    ListProcessMappings(std::vector<MemoryMapping>& maps_out);

    /// @brief   Inserts into the map all spans of memory (and their mapping) that match buffer contents (including buffer).
    /// @details This function will not modify the output vector on failure. If a mapping cannot be read, it is skipped.
    /// @warning This function will not protect against SIGSEGV/SIGBUS in the event that the memory is no longer accessible (TOCTOU).
    [[nodiscard]] static testing::AssertionResult
    UnsafeSearchMemory(ara::core::Span<const char> buffer,
                       std::multimap<MemoryMapping, ara::core::Span<const char>>& mm_out);

private:
    // data members
    static const std::string s_path;
    static const int s_skip_lines;

    /// @brief Determine kind of path.
    [[nodiscard]] static MemoryMapping::Kind
    GetKindFromPath(const std::string& path) noexcept;

    /// @brief   Parse string into mapping.
    /// @return  On success returns true, otherwise false.
    [[nodiscard]] static bool
    ParseMappingInto(const std::string& line, MemoryMapping& map_out);
};

/// @brief   Appends list of all memory mappings from current process to output vector.
/// @details If this function fails, it may still append elements to the vector.
[[nodiscard]] testing::AssertionResult
MemoryHelper::ListProcessMappings(std::vector<MemoryMapping>& maps_out)
{
    // read file
    std::vector<std::string> lines;
    {
        std::ifstream ifs(s_path);
        std::string line;
        int skip_lines = s_skip_lines;
        while (skip_lines-- > 0 && std::getline(ifs, line))
            ;
        while (std::getline(ifs, line))
        {
            lines.emplace_back(std::move(line));
        }
    }

    // check read was successful
    if (lines.empty())
    {
        return testing::AssertionFailure() << "Failed to read file " << s_path;
    }

    // parse file
    std::uintmax_t line_no = 0U;
    for (auto&& line : lines)
    {
        ++line_no;
        MemoryMapping mapping;
        if (!ParseMappingInto(line, mapping))
        {
            return testing::AssertionFailure() << "Failed to parse line " << line_no << " of file " << s_path;
        }
        maps_out.emplace_back(std::move(mapping));
    }

    // success
    return testing::AssertionSuccess();
}

/// @brief   Inserts into the map all spans of memory (and their mapping) that match buffer contents (including buffer).
/// @pre     Input buffer must not be empty.
/// @details This function will not modify the output vector on failure. If a mapping cannot be read, it is skipped.
/// @warning This function will not protect against SIGSEGV/SIGBUS in the event that the memory is no longer accessible (TOCTOU).
[[nodiscard]] testing::AssertionResult
MemoryHelper::UnsafeSearchMemory(ara::core::Span<const char> buffer,
                                 std::multimap<MemoryMapping, ara::core::Span<const char>>& mm_out)
{
    // check buffer is not empty
    if (buffer.empty())
    {
        return testing::AssertionFailure() << "Input buffer is empty";
    }

    // get all process mappings
    std::vector<MemoryMapping> mappings;
    auto res = ListProcessMappings(mappings);
    if (!res)
    {
        return res;
    }

    // go through all mappings
    for (auto&& map : mappings)
    {
        // skip mapping if not readable
        if (!map.perms.read)
        {
            continue;
        }

        // bug? in the linux kernel means vvar mappings aren't readable
        // potentially only readable by code in vdso mapping
        // https://lists.archive.carbon60.com/linux/kernel/2127010
        if (map.kind == MemoryMapping::Kind::VVAR)
        {
            continue;
        }

        // compiler barrier to prevent compiler optimisations since compiler doesn't count this as dependent
        // memory access, even though it is intended as such
        std::atomic_signal_fence(std::memory_order_acq_rel);

        // search mapping
        auto begin = reinterpret_cast<const char*>(map.addr_start);
        auto end = reinterpret_cast<const char*>(map.addr_end);
        auto it = std::search(begin, end, buffer.begin(), buffer.end());
        while (it != end)
        {
            auto buf = ara::core::Span<const char>(it, buffer.size());
            mm_out.emplace(map, buf);
            std::advance(it, buffer.size());
            it = std::search(it, end, buffer.begin(), buffer.end());
        }

        // compiler barrier (for same reason as above)
        std::atomic_signal_fence(std::memory_order_acq_rel);
    }

    // success
    return testing::AssertionSuccess();
}

#if defined(__linux__)

// data members
const std::string MemoryHelper::s_path = "/proc/self/maps";
const int MemoryHelper::s_skip_lines = 0;

/// @brief Determine kind of path.
[[nodiscard]] MemoryMapping::Kind
MemoryHelper::GetKindFromPath(const std::string& path) noexcept
{
    if (path.empty())
    {
        return MemoryMapping::Kind::ANONYMOUS;
    }
    else if (path == "[stack]")
    {
        return MemoryMapping::Kind::STACK;
    }
    else if (path == "[heap]")
    {
        return MemoryMapping::Kind::HEAP;
    }
    else if (path == "[vvar]")
    {
        return MemoryMapping::Kind::VVAR;
    }
    else if (path == "[vdso]")
    {
        return MemoryMapping::Kind::VDSO;
    }
    else if (path == "[vsyscall]")
    {
        return MemoryMapping::Kind::VSYSCALL;
    }
    else
    {
        std::uintmax_t tid;
        int res = std::sscanf(path.c_str(), "[stack:%ju]", &tid);

        if (res == 1)
        {
            return MemoryMapping::Kind::STACK;
        }
        else if (path.front() == '/')
        {
            return MemoryMapping::Kind::FILE;
        }
        else
        {
            return MemoryMapping::Kind::UNKNOWN;
        }
    }
}

/// @brief   Parse string into mapping.
/// @return  On success returns true, otherwise false.
[[nodiscard]] bool
MemoryHelper::ParseMappingInto(const std::string& line, MemoryMapping& map_out)
{
    std::uintptr_t addr_start;
    std::uintptr_t addr_end;
    std::array<char, 4> perms {};
    std::uintmax_t offset;
    int dev_major;
    int dev_minor;
    std::uintmax_t inode;
    int bytes_read;

    // address           perms offset  dev   inode       pathname
    // 00400000-00452000 r-xp 00000000 08:02 173521      /usr/bin/dbus-daemon
    int res = std::sscanf(line.c_str(),
                          "%" SCNxPTR   // addr_start
                          "-%" SCNxPTR  // addr_end
                          " %c%c%c%c"   // perms[0-3]
                          " %jx"        // offset
                          " %x:%x"      // dev (major:minor)
                          " %ju"        // inode
                          " %n",        // characters read so far
                          &addr_start,
                          &addr_end,
                          &perms[0],
                          &perms[1],
                          &perms[2],
                          &perms[3],
                          &offset,
                          &dev_major,
                          &dev_minor,
                          &inode,
                          &bytes_read);

    // check we parsed all arguments correctly
    if ((res != 10) || (perms[0] != '-' && perms[0] != 'r') || (perms[1] != '-' && perms[1] != 'w') ||
        (perms[2] != '-' && perms[2] != 'x') || (perms[3] != 's' && perms[3] != 'p'))
    {
        return false;
    }

    // copy data into mapping
    map_out.addr_start = addr_start;
    map_out.addr_end = addr_end;
    map_out.offset = static_cast<off_t>(offset);
    map_out.device = makedev(dev_major, dev_minor);
    map_out.inode = static_cast<ino_t>(inode);
    map_out.path = line.substr(bytes_read);
    map_out.kind = GetKindFromPath(map_out.path);
    map_out.perms.read = (perms[0] == 'r');
    map_out.perms.write = (perms[1] == 'w');
    map_out.perms.execute = (perms[2] == 'x');
    map_out.perms.shared = (perms[3] == 's');

    // success
    return true;
}

#elif defined(__QNX__)

// data members
const std::string MemoryHelper::s_path = "/proc/self/pmap";
const int MemoryHelper::s_skip_lines = 1;

/// @brief Determine kind of path.
[[nodiscard]] MemoryMapping::Kind
MemoryHelper::GetKindFromPath(const std::string& path) noexcept
{
    if (path.empty())
    {
        return MemoryMapping::Kind::ANONYMOUS;
    }
    else if (path == "{stack}")
    {
        return MemoryMapping::Kind::STACK;
    }
    else if (path == "{heap}")
    {
        return MemoryMapping::Kind::HEAP;
    }
    else if (path == "{bss}")
    {
        return MemoryMapping::Kind::BSS;
    }
    else if (path.front() == '/')
    {
        return MemoryMapping::Kind::FILE;
    }
    else
    {
        return MemoryMapping::Kind::UNKNOWN;
    }
}

/// @brief   Parse string into mapping.
/// @return  On success returns true, otherwise false.
[[nodiscard]] bool
MemoryHelper::ParseMappingInto(const std::string& line, MemoryMapping& map_out)
{
    std::uintptr_t addr_start;
    std::uintmax_t addr_size;
    std::uintmax_t flags;
    std::uintmax_t prot;
    std::uintmax_t offset;
    std::uintmax_t dev;
    std::uintmax_t inode;
    int bytes_read;

    // vaddr,size,flags,prot,maxprot,dev,ino,offset,rsv,guardsize,refcnt,mapcnt,path
    // 0x00000014efc9c000,0x0000000000005000,0x00020001,0x03,0x0f,0x00000001,0x0000000062d16036,0x0000000000000000,0x0000000000000000,0x00000000,0x00000003,0x00000001,/dev/shmem/slogger2/console.2
    int res = std::sscanf(
        line.c_str(),
        /// @note Skipped args are marked as %x rather than %jx otherwise gcc warns about length modifiers in the format.
        ///       All args apart from vaddr, path, and bytes_read that aren't skipped should be %jx
        "%" SCNxPTR  // vaddr
        ",%jx"       // size
        ",%jx"       // flags
        ",%jx"       // prot
        ",%*x"       // maxprot   (skipped)
        ",%jx"       // dev
        ",%jx"       // ino
        ",%jx"       // offset
        ",%*x"       // rsv       (skipped)
        ",%*x"       // guardsize (skipped)
        ",%*x"       // refcnt    (skipped)
        ",%*x"       // mapcnt    (skipped)
        ",%n",       // characters read so far
        &addr_start,
        &addr_size,
        &flags,
        &prot,
        &dev,
        &inode,
        &offset,
        &bytes_read);

    // check we parsed all arguments correctly
    if (res != 7)
    {
        return false;
    }

    // constant guessed from looking at dumps from /proc/self/pmap and guessing how to parse it
    // because there's literally zero documentation apart from one photo in a tutorial
    // the intention is that PROT_READ -> 0x1, PROT_WRITE -> 0x2, PROT_EXEC -> 0x4 (or whichever order they are)
    constexpr std::uintmax_t prot_offset = 8U;

    // copy data into mapping
    map_out.addr_start = addr_start;
    map_out.addr_end = addr_start + addr_size;
    map_out.offset = static_cast<off_t>(offset);
    map_out.device = static_cast<dev_t>(dev);
    map_out.inode = static_cast<ino_t>(inode);
    map_out.path = line.substr(bytes_read);
    map_out.kind = GetKindFromPath(map_out.path);
    map_out.perms.read = ((prot & (PROT_READ >> prot_offset)) != 0);
    map_out.perms.write = ((prot & (PROT_WRITE >> prot_offset)) != 0);
    map_out.perms.execute = ((prot & (PROT_EXEC >> prot_offset)) != 0);
    map_out.perms.shared = ((flags & MAP_SHARED) != 0);

    // success
    return true;
}

#else
    #error Unsupported Operating System
#endif

}  // namespace tests

#endif  // COMMON_MEMORY_HELPER_H
