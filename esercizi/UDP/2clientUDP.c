#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAXLINE 4096

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
	int sockfd;
	int portno, n;
	struct sockaddr_in local_addr, serv_addr;
	socklen_t local_len = sizeof(local_addr);
	char local_ip[INET_ADDRSTRLEN];
	struct hostent *server;
	
	char sendline[MAXLINE], recvline[MAXLINE+1];
	
    if (argc < 3) {
       fprintf(stderr,"usage %s hostname port\n", argv[0]);
       exit(0);
    }
	
	portno = atoi(argv[2]);	
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");

    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host\n");
        exit(0);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(portno); 

	for (;;) {
		

        if (getsockname(sockfd, (struct sockaddr *)&local_addr, &local_len) < 0)
			error("getsockname");

		if (inet_ntop(AF_INET, &local_addr.sin_addr, local_ip, sizeof(local_ip)) == NULL)
			error("inet_ntop");

		printf("Client locale: %s:%d\n", local_ip, ntohs(local_addr.sin_port));
    }

	return 0;
}
