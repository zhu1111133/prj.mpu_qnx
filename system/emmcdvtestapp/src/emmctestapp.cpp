#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <cstdint>
#include <cerrno>
#include <cstring>
#include <vector>
#include <random>
#include <iostream>
#include <chrono>
#include <thread>
#include <cstdlib>
#include "emmctestapp.hpp"



// Ensure /log exists
static bool ensure_log_dir()
{
    struct stat st {};
    if (stat("/log", &st) == 0)
    {
        return S_ISDIR(st.st_mode);
    }
    if (mkdir("/log", 0755) == 0)
    {
        return true;
    }
    return false;
}

static bool has_enough_space(const char* dir_path, std::size_t required_bytes)
{
    struct statvfs vfs {};
    if (statvfs(dir_path, &vfs) != 0)
    {
        std::cout << "[eMMC Test] Failed to query free space for " << dir_path
                  << ": " << std::strerror(errno) << "\n";
        return false;
    }

    const std::uint64_t free_bytes =
        static_cast<std::uint64_t>(vfs.f_bavail) * static_cast<std::uint64_t>(vfs.f_frsize);
    if (free_bytes < static_cast<std::uint64_t>(required_bytes))
    {
        std::cout << "[eMMC Test] Not enough space in partition " << dir_path
                  << ": required=" << required_bytes
                  << " bytes, available=" << free_bytes << " bytes\n";
        errno = ENOSPC;
        return false;
    }

    return true;
}

// --------------------------------------------------
static bool write_pattern_file(const char* path)
{
    if (!has_enough_space("/log", FILE_SIZE))
    {
        return false;
    }

    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0)
    {
        return false;
    }

#ifdef POSIX_FADV_SEQUENTIAL
    posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL);
#endif

    const uint16_t pattern = 0x55AA;
    // Buffered writes (64KB per write)
    std::vector<uint16_t> buf((64U * 1024U) / sizeof(uint16_t), pattern);

    size_t written = 0U;
    while (written < FILE_SIZE)
    {
        size_t remaining = FILE_SIZE - written;
        size_t chunk_bytes = std::min(remaining, buf.size() * sizeof(uint16_t));
        chunk_bytes -= (chunk_bytes % sizeof(uint16_t));

        ssize_t ret = write(fd, buf.data(), chunk_bytes);
        if (ret <= 0)
        {
            close(fd);
            return false;
        }
        written += static_cast<size_t>(ret);
    }

    return ((fsync(fd) == 0) & (close(fd) == 0));
}

// --------------------------------------------------
static bool write_random_file(const char* path)
{
    if (!has_enough_space("/log", FILE_SIZE))
    {
        return false;
    }

    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0)
    {
        return false;
    }

#ifdef POSIX_FADV_SEQUENTIAL
    posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL);
#endif

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint8_t> dist(0, 255);

    std::vector<uint8_t> buffer(1 * MB);
    size_t written = 0U;

    while (written < FILE_SIZE)
    {
        size_t to_write = std::min(buffer.size(), FILE_SIZE - written);
        for (size_t i = 0; i < to_write; ++i)
        {
            buffer[i] = dist(gen);
        }

        ssize_t ret = write(fd, buffer.data(), to_write);
        if (ret <= 0)
        {
            close(fd);
            return false;
        }
        written += static_cast<size_t>(ret);
    }

    return ((fsync(fd) == 0) & (close(fd) == 0));
}


// --------------------------------------------------
// Faster verification using chunk-wise compare and odd-byte handling.
static bool verify_pattern_file(const char* path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0)
    {
        return false;
    }

#ifdef POSIX_FADV_SEQUENTIAL
    posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL);
#endif

    struct stat st {};
    if (fstat(fd, &st) != 0 || static_cast<size_t>(st.st_size) != FILE_SIZE)
    {
        close(fd);
        return false;
    }

    const uint16_t expected16 = 0x55AA;

    // Prebuild an expected block of 1 MiB (even number of bytes)
    const size_t kBufBytes = 1 * MB;
    std::vector<uint8_t> buf(kBufBytes);
    std::vector<uint16_t> exp16(kBufBytes / sizeof(uint16_t), expected16);
    const uint8_t* exp = reinterpret_cast<const uint8_t*>(exp16.data());

    // Determine host byte order for the two pattern bytes
    uint8_t pbytes[2];
    std::memcpy(pbytes, &expected16, sizeof(expected16));
    const uint8_t firstByte = pbytes[0];
    const uint8_t secondByte = pbytes[1];

    std::cout << "[eMMC Test] Pattern file verification started..\n";

    bool haveOdd = false; // leftover first byte from previous read
    size_t total_read = 0;

    while(true)
    {
        ssize_t ret = read(fd, buf.data(), buf.size());
        if (ret < 0)
        {
            close(fd);
            return false;
        }
        if (ret == 0)
            break; // EOF

        size_t n = static_cast<size_t>(ret);
        size_t start = 0;

        if (haveOdd)
        {
            if (buf[0] != secondByte)
            {
                close(fd);
                return false;
            }
            start = 1;
            haveOdd = false;
        }

        // Compare the even-aligned portion via memcmp
        size_t even_len = ((n - start) / 2) * 2;
        if (even_len > 0)
        {
            if (std::memcmp(buf.data() + start, exp, even_len) != 0)
            {
                close(fd);
                return false;
            }
        }

        // Handle leftover odd first byte of the next pair
        if ((n - start) % 2 == 1)
        {
            if (buf[start + even_len] != firstByte)
            {
                close(fd);
                return false;
            }
            haveOdd = true;
        }

        total_read += n;
    }

    if (haveOdd)
    {
        // File ended mid-pattern (should not happen)
        close(fd);
        return false;
    }

    std::cout << "[eMMC Test] Pattern file verification completed successfully..\n";
    return (close(fd) == 0);
}
// --------------------------------------------------
static bool read_file_no_verify(const char* path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0)
    {
        return false;
    }

#ifdef POSIX_FADV_SEQUENTIAL
    posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL);
#endif

    std::vector<uint8_t> buf(1 * MB);
    while(true)
    {
        ssize_t ret = read(fd, buf.data(), buf.size());
        if (ret < 0)
        {
            close(fd);
            return false;
        }
        if (ret == 0)
            break;
    }

    close(fd);
    return true;
}

// Check whether a file exists
static bool file_exists(const char* path)
{
    struct stat st {};
    return (stat(path, &st) == 0);
}

// Delete a file; returns true on success or if already absent
static bool delete_file(const char* path)
{
    if (unlink(path) == 0)
    {
        std::cout << "[eMMC Test] Deleted " << path << "\n";
        return true;
    }
    if (errno == ENOENT)
    {
        return true;
    }
    std::cout << "[eMMC Test] Failed to delete " << path << "\n";
    return false;
}

int main()
{
    using clock = std::chrono::steady_clock;

    std::cout << "[eMMC Test] Start continuous mode\n";

    if (!ensure_log_dir())
    {
        std::cout << "[eMMC Test] Failed to ensure /log directory\n";
        return EXIT_FAILURE;
    }

    std::uint64_t iteration = 0U;

    while (true)
    {
        ++iteration;
        const auto iter_start = clock::now();
        std::cout << "\n[eMMC Test] ===== Iteration " << iteration << " =====\n";

        // ---- Cleanup from previous cycle ----
        if (!delete_file(FILE1_PATH) || !delete_file(FILE2_PATH))
        {
            std::cout << "[eMMC Test] Error: unable to delete test files\n";
        }

        // ---- Write phase ----
        bool test_passed = true;
        auto t0 = clock::now();
        if (!write_pattern_file(FILE1_PATH))
        {
            std::cout << "[eMMC Test] Write test_file_1 FAILED\n";
            test_passed = false;
        }
        auto t1 = clock::now();
        const double s_write1 = std::chrono::duration<double>(t1 - t0).count();
        std::cout << "[eMMC Test] Wrote test_file_1: " << s_write1 << " s, "
                  << (static_cast<double>(FILE_SIZE) / (static_cast<double>(MB) * s_write1)) << " MB/s\n";

        t0 = clock::now();
        if (!write_random_file(FILE2_PATH))
        {
            std::cout << "[eMMC Test] Write test_file_2 FAILED\n";
            test_passed = false;
        }
        t1 = clock::now();
        const double s_write2 = std::chrono::duration<double>(t1 - t0).count();
        std::cout << "[eMMC Test] Wrote test_file_2: " << s_write2 << " s, "
                  << (static_cast<double>(FILE_SIZE) / (static_cast<double>(MB) * s_write2)) << " MB/s\n";

        std::cout << "[eMMC Test] Write phase completed\n";

        // Wait 5 seconds
        std::this_thread::sleep_for(std::chrono::seconds(5));

        // Read & verify
        t0 = clock::now();
        if (!verify_pattern_file(FILE1_PATH))
        {
            std::cout << "[eMMC Test] Verification FAILED\n";
            test_passed = false;
        }
        t1 = clock::now();
        const double s_verify = std::chrono::duration<double>(t1 - t0).count();
        std::cout << "[eMMC Test] Verified test_file_1: " << s_verify << " s, "
                  << (static_cast<double>(FILE_SIZE) / (static_cast<double>(MB) * s_verify)) << " MB/s\n";

        // Read file 2 (no verification, full read)
        t0 = clock::now();
        if (!read_file_no_verify(FILE2_PATH))
        {
            std::cout << "[eMMC Test] Read test_file_2 FAILED\n";
            test_passed = false;
        }
        t1 = clock::now();
        const double s_read2 = std::chrono::duration<double>(t1 - t0).count();
        std::cout << "[eMMC Test] Read test_file_2: " << s_read2 << " s, "
                  << (static_cast<double>(FILE_SIZE) / (static_cast<double>(MB) * s_read2)) << " MB/s\n";

        if (test_passed)
        {
            std::cout << "[eMMC Test] Verification PASSED\n";
        }
        else
        {
            std::cout << "[eMMC Test] Iteration FAILED\n";
        }

        const auto iter_end = clock::now();
        const double s_iter = std::chrono::duration<double>(iter_end - iter_start).count();
        std::cout << "[eMMC Test] Iteration " << iteration
                  << " completed in " << s_iter << " s\n";

    }

    return EXIT_SUCCESS;
}
