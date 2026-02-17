#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cstring>
#include <vector>
#include <random>
#include <iostream>
#include <chrono>
#include <thread>
#include <fstream>

//#include "emmctestapp.hpp"

constexpr size_t MB = 1024 * 1024;
constexpr size_t FILE_SIZE = 100 * MB;

const char* FILE1_PATH = "/log/test_file_1.bin";
const char* FILE2_PATH = "/log/test_file_2.bin";

/*--------------------------------------------------*/
bool write_pattern_file(const char* path)
{
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0)
        return false;

    uint16_t pattern = 0x55AA;
    size_t written = 0;

    while (written < FILE_SIZE)
    {
        std::cout << "[eMMC Test] Writing pattern file started..\n";
        ssize_t ret = write(fd, &pattern, sizeof(pattern));
        if (ret != sizeof(pattern))
        {
            close(fd);
            return false;
        }
        written += ret;
    }

    fsync(fd);
    close(fd);
    return true;
}


/*--------------------------------------------------*/
bool write_random_file(const char* path)
{
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0)
        return false;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint8_t> dist(0, 255);

    std::vector<uint8_t> buffer(4096);
    size_t written = 0;

    while (written < FILE_SIZE)
    {
        for (auto& b : buffer)
            b = dist(gen);
        std::cout << "[eMMC Test] Writing random file started..\n";
        size_t to_write = std::min(buffer.size(), FILE_SIZE - written);
        ssize_t ret = write(fd, buffer.data(), to_write);

        if (ret <= 0)
        {
            close(fd);
            return false;
        }
        written += ret;
    }

    fsync(fd);
    close(fd);
    return true;
}


/*--------------------------------------------------*/
bool verify_pattern_file(const char* path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return false;

    struct stat st {};
    if (fstat(fd, &st) != 0 || st.st_size != FILE_SIZE)
    {
        close(fd);
        return false;
    }

    uint16_t expected = 0x55AA;
    uint16_t value;
    std::cout << "[eMMC Test] Pattern file verification started..\n";
    while (read(fd, &value, sizeof(value)) == sizeof(value))
    {
        if (value != expected)
        {
            close(fd);
            return false;
        }
    }

    close(fd);
    return true;
}

int main()
{
auto start_time = std::chrono::system_clock::now();
    std::cout << "[eMMC Test] Start\n";

    /* Write phase */
    if (!write_pattern_file(FILE1_PATH))
    {
        std::cout << "[eMMC Test] Write test_file_1 FAILED\n";
        return 1;
    }

    if (!write_random_file(FILE2_PATH))
    {
        std::cout << "[eMMC Test] Write test_file_2 FAILED\n";
        return 1;
    }

    std::cout << "[eMMC Test] Write phase completed\n";

    /* Wait 5 seconds */
    std::this_thread::sleep_for(std::chrono::seconds(5));

    /* Read & verify */
    if (!verify_pattern_file(FILE1_PATH))
    {
        std::cout << "[eMMC Test] Verification FAILED\n";
        return 1 ;
    }

    /* Read file 2 (no verification) */
    std::ifstream ifs(FILE2_PATH, std::ios::binary);
    if (!ifs)
    {
        std::cout << "[eMMC Test] Read test_file_2 FAILED\n";
        return 1;
    }

    std::cout << "[eMMC Test] Verification PASSED\n";

    auto end_time = std::chrono::system_clock::now();
    std::cout << "[eMMC Test] Completed successfully\n";
   return 1;
}
