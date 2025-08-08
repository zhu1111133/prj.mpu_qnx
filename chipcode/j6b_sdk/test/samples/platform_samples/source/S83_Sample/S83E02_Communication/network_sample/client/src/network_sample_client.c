#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8888
#define BUF_SIZE 1024

int main() {
	int client_sock;
	int send_bytes, recv_len;
	struct sockaddr_in server_addr;
	char buf[BUF_SIZE];
	char server_ip[20];

	// create a UDP socket
	client_sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (-1 == client_sock) {
		printf("socket() error");
		return -1;
	}

	printf("Enter server IP address: ");
	fgets(server_ip, 20, stdin);
	server_ip[strlen(server_ip)-1] = '\0';  // remove the newline

	// initialize the server address
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr(server_ip);
	server_addr.sin_port = htons(PORT);

	while (1) {
		// receives user input and sends it to the server
		printf("[Client] Enter message: ");
		fgets(buf, BUF_SIZE, stdin);
		send_bytes = sendto(client_sock, buf, strlen(buf), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
		if (send_bytes < 0) {
			printf("sendto failed\n");
			return -1;
		}
		// receive server messages
		recv_len = recvfrom(client_sock, buf, BUF_SIZE, 0, NULL, NULL);
		if (recv_len >=0 && recv_len < BUF_SIZE ) {
			buf[recv_len] = '\0';
			printf("[Server] %s\n", buf);
		} else {
			printf("recv_len error, please checkout\n");
			return -1;
		}
	}

	close(client_sock);

	return 0;
}
