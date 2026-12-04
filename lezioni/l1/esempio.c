/*  socket -> bind -> listen -> accept -> fork ->
    figlio=> recv -> send -> recv
    padre => accept -> fork */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]){
    int sockfd, newsockfd; //identificatori socket (socket file descriptor)
    int portno, clilen; //porta su cui il server ascolta
    char buffer[256]; //buffer per leggere e scrivere
    struct sockaddr_in serv_addr, cli_addr; //adress di server e client
    int n, counter;
    pid_t pid; 

    counter = 0;

    if(argc < 2){
        frpintf(stderr, "ERROR, no port provided\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0){
        error("ERROR opening socket");
    }

    // Address structure for the server
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = atoi(argv[1]);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if(bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0){
        error("ERROR on binding");
    }
}