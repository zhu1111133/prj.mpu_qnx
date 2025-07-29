#ifndef UDS_CLIENT_HPP
#define UDS_CLIENT_HPP

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <unistd.h>

#define SERVER_PATH "tpf_unix_sock.server"

class ClientSocket
{
public:
    ClientSocket()
    {
        /****************************************/
        /* Create a UNIX domain datagram socket */
        /****************************************/
        client_socket = socket(AF_UNIX, SOCK_DGRAM, 0);
        if (client_socket == -1)
        {
            printf("SOCKET ERROR = %d\n", errno);
            std::abort();
        }

        /***************************************/
        /* Set up the UNIX sockaddr structure  */
        /* by using AF_UNIX for the family and */
        /* giving it a filepath to send to.    */
        /***************************************/
        memset(&remote, 0, sizeof(struct sockaddr_un));
        remote.sun_family = AF_UNIX;
        strcpy(remote.sun_path, SERVER_PATH);
    }

    template<size_t NBytes>
    void send()
    {
        char buf[NBytes];
        // strcpy(buf, DATA);
        // printf("Sending data...\n");
        rc = static_cast<int>(sendto(client_socket, buf, NBytes, 0, (struct sockaddr*)&remote, sizeof(remote)));
        // rc = ::send(client_socket, buf, strlen(buf), 0);
        if (rc == -1)
        {
            printf("SENDTO ERROR = %d\n", errno);
        }
        else
        {
            // printf("Data sent!\n");
        }
    }

    ~ClientSocket()
    {
        rc = close(client_socket);
    }

private:
    int client_socket, rc;
    struct sockaddr_un remote;
};

#endif // UDS_CLIENT_HPP
