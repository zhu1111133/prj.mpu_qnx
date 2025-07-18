#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUF_SIZE 1024


int main(int argc, char *argv[]) {
	int server_sock, send_bytes;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_addr_size;
	char buf[BUF_SIZE];

	//create a UDP socket
	server_sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (server_sock < 0) {
		printf("socket() error");
		return -1;
	}

	//initialize the server address
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	server_addr.sin_port = htons(PORT);

	//binding server address
	if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
		printf("bind() error");
	}

	while(1) {
		//receiving a message from a client
		client_addr_size = sizeof(client_addr);
		int recv_len = recvfrom(server_sock, buf, BUF_SIZE, 0, (struct sockaddr*)&client_addr, &client_addr_size);
		if (recv_len == -1) {
			printf("recvfrom() error");
			return -1;
		}
		if (recv_len >=0 && recv_len <BUF_SIZE) {
			buf[recv_len] = '\0';
			printf("[Client] %s\n", buf);
		} else {
			printf("recv_len error, please checkout\n");
			return -1;
		}

		//receives user input and sends it to the client
		printf("[Server] Enter message: ");
		fgets(buf, BUF_SIZE, stdin);
		send_bytes = sendto(server_sock, buf, strlen(buf), 0, (struct sockaddr*)&client_addr, client_addr_size);
		if(send_bytes < 0) {
			printf("sendto failed");
			return -1;
		}
	}

	close(server_sock);

	return 0;
}
