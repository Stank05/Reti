/* Client UDP - codice di base (senza le stampe di IP e porta) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/types.h>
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
    struct sockaddr_in serv_addr, local_addr;
    socklen_t local_len = sizeof(local_addr);
    struct hostent *server;
    char sendline[MAXLINE], recvline[MAXLINE + 1];

    if (argc < 3) {
        fprintf(stderr, "usage %s hostname port\n", argv[0]);
        exit(0);
    }

    portno = atoi(argv[2]);
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr, "ERROR, no such host\n");
        exit(0);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *) server->h_addr, (char *) &serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(portno);

    /* TODO 1: stampa IP e porta del SERVER (da serv_addr) */
    printf("Server: %s:%d\n", inet_ntoa(serv_addr.sin_addr), portno);

    while (fgets(sendline, MAXLINE, stdin)) {
        sendto(sockfd, sendline, strlen(sendline), 0, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

        /* TODO 2: getsockname() + stampa IP e porta del CLIENT (da local_addr) */
        getsockname(sockfd, (struct sockaddr*)&local_addr, (socklen_t*)&local_len);
        printf("Client: %s:%d\n", inet_ntoa(local_addr.sin_addr), ntohs(local_addr.sin_port));

        n = recvfrom(sockfd, recvline, MAXLINE, 0, NULL, NULL);
        if (n < 0)
            error("ERROR in recvfrom");
        recvline[n] = 0;
        fputs(recvline, stdout);
    }

    return 0;
}
