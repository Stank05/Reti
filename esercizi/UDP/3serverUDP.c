#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define MAXLINE 4096

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int socketfd, portno, bytesread;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[MAXLINE];

    if (argc < 2) {
        fprintf(stderr, "uso: %s porta\n", argv[0]);
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));
    portno = atoi(argv[1]);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    socketfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(socketfd < 0) error("ERROR opening socket");

    if(bind(socketfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))<0){
        error("ERROR binding");
    }

    do{
        clilen = sizeof(cli_addr);
        bytesread = recvfrom(socketfd, buffer, MAXLINE-1, 0, (struct sockaddr*)&cli_addr, &clilen);
        if(bytesread < 0) error("ERROR in bytesread");
        
        for(int i = 0; i<bytesread; i++){
            buffer[i] = toupper((unsigned char)buffer[i]);
        }

        sendto(socketfd, buffer, bytesread, 0, (struct sockaddr*)&cli_addr, clilen);

    }while(1);

}