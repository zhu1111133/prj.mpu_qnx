#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <sys/user.h>
#include <stddef.h>
#include <sys/syscall.h>

#include <string>
#include <map>

/* Tracee is waiting in openat syscall */
static void hit_syscall_openat(const pid_t pid)
{
    /* Get location of filename string in process memory */
    size_t filename;
    filename = ptrace(PTRACE_PEEKUSER, pid, offsetof (struct user_regs_struct, rsi), NULL);

    std::string name;

    /* Is used to convert a long variable to a character c string */
    union {
        char text[sizeof(long)+1];
        long num;
    } part;
    part.text[sizeof(long)] = '\0';

    /* Retrieve full string from tracee process memory */
    size_t filename_ptr = filename;
    do {
        part.num = ptrace(PTRACE_PEEKTEXT, pid, filename_ptr, NULL);
        filename_ptr += 8;

        name += part.text;
    } while( strlen(part.text) >= 8 );

}

/**
 * This loader can be removed after there is a mechanism to load nodeStructure
 * files from a local dir.
 */
int main(int argc, char *argv[], char *envp[])
{
    if (argc < 2) {
        return EXIT_FAILURE;
    }

    pid_t child;
    if ((child = fork()) == 0) {
        ptrace(PTRACE_TRACEME, 0, 0, 0);
        execve(argv[1], argv+1, envp);
    } else {
        int sys_nr = -1;

        /**
         * Intercept all syscalls made by child process until a socket call is made.
         * The socket call indicates that the configuration phase of dlt-daemon is done.
         */
        while (sys_nr != SYS_socket)
        {
            wait(NULL);
            sys_nr = ptrace(PTRACE_PEEKUSER, child, offsetof (struct user_regs_struct, orig_rax), NULL);

            if (sys_nr == SYS_openat) {
                hit_syscall_openat(child);
            }

            ptrace(PTRACE_SYSCALL, child, 0, 0);
        }
        wait(NULL);
        ptrace(PTRACE_CONT, child, 0, 0);
    }

    return EXIT_SUCCESS;
}
