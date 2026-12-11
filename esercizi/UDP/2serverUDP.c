#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAXLINE 4096

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd;
    int portno, ip;
    struct sockaddr_in serv_addr, cli_addr;
	char buffer[MAXLINE];

    if (argc < 2) {
        fprintf(stderr, "ERROR, no port provided\n");
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));
    portno = atoi(argv[1]);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR on binding");
    }

	int clilen = sizeof(cli_addr);
    for (;;) {
        printf("Server in ascolto, %d:%d\n", INADDR_ANY, portno);

		recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&cli_addr, clilen);

		inet_ntop(AF_INET, &cli_addr.sin_addr, ip, sizeof(ip));
		printf("Client: %s:%d\n", ip, ntohs(cli_addr.sin_port));
    }
}
