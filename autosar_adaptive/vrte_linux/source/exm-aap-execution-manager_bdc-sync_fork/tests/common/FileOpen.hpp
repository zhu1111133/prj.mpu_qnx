#ifndef FILE_OPEN_HPP_
#define FILE_OPEN_HPP_

#include <sys/resource.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

static inline bool is_file_open(const int fd)
{
    return (-1 != fcntl(fd, F_GETFD));
}

static inline int get_n_of_opened_files()
{
    int cnt = 0;
    struct rlimit rl;
    
    if(0 != getrlimit(RLIMIT_NOFILE, &rl))
    {
        return -1;
    }

    printf("file descriptor found: ");
    
    for(int fd=0; fd<static_cast<int>(rl.rlim_max); fd++)
    {
        if(is_file_open(fd))
        {
            printf("%d ", fd);
            cnt++;
        }
    }
    printf("\n");
    
    return cnt;
}

#endif
