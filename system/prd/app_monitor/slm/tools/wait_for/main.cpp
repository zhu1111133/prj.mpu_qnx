#include <iostream>

#if 1
#include <libgen.h>

int main (int argc, char** argv)
{
    if (argc != 4) {
        std::cout << "argc != 3, argc: " << argc << std::endl;
        return -1;
    }
    int poll = std::stoi(argv[1]);
    int total = std::stoi(argv[2]);
    std::string file(argv[3]);
    int r = waitfor(file.c_str(), total, poll);
    return r;
}
#else
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <sys/time.h>

inline bool exists(const std::string& name) 
{
    struct stat buffer;
    return (stat (name.c_str(), &buffer) == 0); 
}

int main (int argc, char** argv)
{
    if (argc != 4) {
        std::cout << "argc != 3, argc: " << argc << std::endl;
        return -1;
    }
    int poll = std::stoi(argv[1]);
    int total = std::stoi(argv[2]);
    std::string file(argv[3]);
    int now = 0;
    while (now < total) {
        if (exists(file))
            return 0;
        usleep(poll * 1000);
        now += poll;
    }
    return -1;
}
#endif
