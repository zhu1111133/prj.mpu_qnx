#ifndef FILESYNC_HPP_
#define FILESYNC_HPP_

#include <fcntl.h>
#include <cstdio>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <fstream>

class FileSync
{
public:

    /// @brief Default constructor
    FileSync()
    {
    }

    static bool lockIfPossible(const char* file_name)
    {
        // this is an atomic "create if not exist"
        int fd = open(file_name, O_CREAT | O_EXCL, 0777);
        return (fd>0);
    }

    // Checks for the existence of a file
    static bool Exists(const char* file_name)
    {
        std::ifstream fs(file_name);
        return fs.good();
    }

private:

};

#endif // FILESYNC_HPP_
