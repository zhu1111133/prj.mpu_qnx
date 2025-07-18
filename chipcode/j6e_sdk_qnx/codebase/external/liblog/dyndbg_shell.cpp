#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <poll.h>
#include <iostream>
#include <fstream>

static void add_event(struct pollfd *pollfd, int fd, int16_t events)
{
    if (!pollfd || fd < 0) {
        return;
    }

    pollfd->fd = fd;
    pollfd->events = events;
}

struct shell_header {
    uint32_t body_size;
    union {
        uint8_t mode;
        uint32_t reserved;
    };
};
struct shell_body {
    char *data;
};

static int handle_fd_shell_r(int fd)
{
    int ret = 0;

    struct shell_header header;
    int len = read(fd, &header, sizeof(struct shell_header));
    do {
        if (len <= 0) {
            break;
        }
        if (!header.body_size) {
            ret = -1;
            break;
        }
        struct shell_body body;
        body.data = (char*)malloc(header.body_size);
        int data_len = read(fd, body.data, header.body_size);
        if (data_len < 0) {
            ret = data_len;
            free(body.data);
            break;
        }
        write(1, body.data, data_len);
        free(body.data);
    } while(0);

    return ret;
}

void loop(int srv_fd, int argc, char** argv)
{
    int fd_shell_r = srv_fd;
    int fd_shell_w = srv_fd;

    auto cmd_writer = [&](const std::string &cmd, bool interactive = false) {
        struct shell_header header;
        header.mode = interactive;
        header.body_size = cmd.size();
        write(fd_shell_w, &header, sizeof(header));
        write(fd_shell_w, cmd.c_str(), cmd.size());
    };

    std::string cmd;
    bool interactive = (1 == argc);
    if (!interactive) {
        for (int i = 1; i < argc; i++) {
            cmd += argv[i]; cmd += " ";
        }
        cmd_writer(cmd, interactive);
    }

    bool start_wait_input = true;
    bool quit = false;
    while (!quit) {
        if (interactive && start_wait_input) {
            std::cout << ">> " << std::flush;
            start_wait_input = false;
        }

        struct pollfd fds[2];
        memset(&fds, 0, sizeof(fds));

        int index = -1;
        add_event(&fds[++index], 0, POLLIN);
        add_event(&fds[++index], fd_shell_r, POLLIN);
        int fd_cnt = index + 1;

        int num = poll(fds, fd_cnt, -1);
        if (num <= 0) {
            break;
        } else {
            for (int i = 0; i < fd_cnt; i ++) {
                if (fds[i].fd == 0 && (fds[i].revents & POLLIN)) {
                    std::getline(std::cin, cmd);
                    cmd_writer(cmd);
                    start_wait_input = true;
                } else if (fds[i].fd == fd_shell_r && (fds[i].revents & POLLIN)) {
                    if (handle_fd_shell_r(fd_shell_r) < 0 && !interactive) {
                        quit = true;
                        break;
                    }
                }
            }
        }
    }
}

static const char *dyndbg_envname = "DYNDBG_SOCK";
static const char* get_shell_unix_sock_path()
{
    const char *path = "/tmp/dyndbg-log-0.sock";
    const char *env = getenv(dyndbg_envname);
    if (env) {
        path = env;
    }
    return path;
}

extern "C"
int main(int argc, char** argv)
{
    struct sockaddr_un address;
    address.sun_family = AF_UNIX;
    strcpy(address.sun_path, get_shell_unix_sock_path());

    /* create a socket */
    int sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        fprintf(stderr, "create socket failed: %s\n", strerror(errno));
        fprintf(stderr, "connect to \"socket://%s\" failed: %s\n",
                address.sun_path, strerror(errno));
        fprintf(stderr, "Please try using env[\"%s\"] to specify the socket\n", dyndbg_envname);
        exit(1);
    }

    /* connect to the server */
    int result = connect(sockfd, (struct sockaddr *)&address, sizeof(address));
    if (result == -1)
    {
        fprintf(stderr, "connect to \"socket://%s\" failed: %s\n",
                address.sun_path, strerror(errno));
        fprintf(stderr, "Please try using env[\"%s\"] to specify the socket\n", dyndbg_envname);
        exit(1);
    }

    loop(sockfd, argc, argv);

    /* close the socket */
    close(sockfd);

    return 0;
}
