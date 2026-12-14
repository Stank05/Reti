
#include <stdio.h>
#include <stdlib.h>     /* exit() */
#include <string.h>     /* memset(), memcpy() */
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, portno;
    struct sockaddr_in serv_addr, client_addr, peer_addr;
    struct hostent *server;
    socklen_t addrlen;
    char client_ip[INET_ADDRSTRLEN], server_ip[INET_ADDRSTRLEN];

    if (argc < 3) {
       fprintf(stderr,"usage %s hostname port\n", argv[0]);
       exit(0);
    }

    portno = atoi(argv[2]);
    sockfd = socket(AF_INET, SOCK_STREAM, 0);  //crei la socket
    if (sockfd < 0)
        error("ERROR opening socket");

    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host\n");
        exit(0);
    }

    // riempe la struct sockaddr_in con il nome di serv_addr
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR connecting");

    addrlen = sizeof(client_addr);
    if (getsockname(sockfd, (struct sockaddr *)&client_addr, &addrlen) < 0)
        error("ERROR getting client address");

    addrlen = sizeof(peer_addr);
    if (getpeername(sockfd, (struct sockaddr *)&peer_addr, &addrlen) < 0)
        error("ERROR getting server address");

    if (inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip)) == NULL)
        error("ERROR on inet_ntop");
    if (inet_ntop(AF_INET, &peer_addr.sin_addr, server_ip, sizeof(server_ip)) == NULL)
        error("ERROR on inet_ntop");

    printf("Client: %s:%u\n", client_ip, (unsigned)ntohs(client_addr.sin_port));
    printf("Server: %s:%u\n", server_ip, (unsigned)ntohs(peer_addr.sin_port));

    close(sockfd);

    return 0;
}
