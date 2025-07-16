#ifndef SEMAPHORE_HPP_INCLUDED
#define SEMAPHORE_HPP_INCLUDED

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <semaphore.h>
#include <fcntl.h>

class Semaphore
{
    public:
        Semaphore(const char* name)
        {
            if ((sem = sem_open(name, O_CREAT, 0644, 0)) == SEM_FAILED)
            {
                perror("Semaphore initialization error");
                exit(1);
            }
        }
        
        // rule of five
        ~Semaphore() = default;
        Semaphore(const Semaphore&) = default;
        Semaphore(Semaphore&&) = delete;
        Semaphore& operator=(const Semaphore&) = delete;
        Semaphore& operator=(Semaphore&&) = delete;

        void post()
        {
            if(sem_post(sem) != 0)
            {
                perror("Semaphore post error");
                exit(1);
            }
        }

        void wait()
        {
            if(sem_wait(sem) != 0)
            {
                perror("Semaphore wait error");
                exit(1);
            }
        }
        
        sem_t* sem = nullptr;
};

#endif
