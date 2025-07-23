#ifndef UDS_SERVER_HPP
#define UDS_SERVER_HPP

#include <atomic>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCK_PATH "tpf_unix_sock.server"

class ServerSocket
{
public:
    ServerSocket()
    {
        /****************************************/
        /* Create a UNIX domain datagram socket */
        /****************************************/

        server_sock = socket(AF_UNIX, SOCK_DGRAM, 0);
        if (server_sock == -1)
        {
            printf("SOCKET ERROR = %d", errno);
            return;
        }

        /***************************************/
        /* Set up the UNIX sockaddr structure  */
        /* by using AF_UNIX for the family and */
        /* giving it a filepath to bind to.    */
        /*                                     */
        /* Unlink the file so the bind will    */
        /* succeed, then bind to that file.    */
        /***************************************/
        memset(&server_sockaddr, 0, sizeof(struct sockaddr_un));
        server_sockaddr.sun_family = AF_UNIX;
        strcpy(server_sockaddr.sun_path, SOCK_PATH);
        len = sizeof(server_sockaddr);
        unlink(SOCK_PATH);
        rc = bind(server_sock, (struct sockaddr*)&server_sockaddr, len);
        if (rc == -1)
        {
            printf("BIND ERROR = %d", errno);
            close(server_sock);
            return;
        }
    }

    template<size_t NBytes>
    void receive()
    {
        char buf[NBytes];
        /****************************************/
        /* Read data on the server from clients */
        /* and print the data that was read.    */
        /****************************************/
        // printf("waiting to recvfrom...\n");
        int bytes_rec = static_cast<int>(recv(server_sock, buf, NBytes, 0));
        if (bytes_rec == -1)
        {
            printf("RECVFROM ERROR = %d", errno);
        }
    }

    ~ServerSocket()
    {
        /*****************************/
        /* Close the socket and exit */
        /*****************************/
        close(server_sock);
    }

private:
    int server_sock, len, rc;
    struct sockaddr_un server_sockaddr;
};

#endif // UDS_SERVER_HPP