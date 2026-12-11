#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include <time.h>       
#include <unistd.h>
#include <sys/types.h>  
#include <sys/socket.h>
#include <netinet/in.h>

#define MAXLINE 4096

void error(char* msg){
    perror(msg);
    exit(1);
}

int main(int argc, char* argv[]){
    int sockfd;
    int portno, clilen;
    int bytesread, counter, x, y, q;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAXLINE], readLine[MAXLINE];
    
    if (argc < 2){
        fprintf(stderr, "ERROR, no port provided\n");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
	portno = atoi(argv[1]);
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = INADDR_ANY;
	serv_addr.sin_port = htons(portno);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0){
        error("ERROR opening socket");
    }

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
 		error("ERROR on binding");
	}

    clilen = sizeof(cli_addr);
	counter = 0;
	for (;;) {
        printf("Aspetto istruzioni...\n");
        bzero(buffer, MAXLINE);

        bytesread = recvfrom(sockfd, buffer, MAXLINE, 0, (struct sockaddr *)&cli_addr, (socklen_t *)&clilen);
        printf("Byte received!\n");
        if(!strcmp(buffer, "C\n")){
            printf("Comando C riconosciuto, invio la stringa...\n");
            char s[] = "Ciao sono il server!\n";
            sendto(sockfd, s, strlen(s)+1, 0, (struct sockaddr*)&cli_addr, clilen);
        }
        
        if(!strcmp(buffer, "Q\n")){
            char messaggio[] = "Inserisci i due numeri: ";
            sendto(sockfd, messaggio, strlen(messaggio)+1, 0, (struct sockaddr*)&cli_addr, clilen);

            recvfrom(sockfd, buffer, MAXLINE, 0, (struct sockaddr*)&cli_addr, (socklen_t*)&clilen);

            if(sscanf(buffer, "%d %d", &x, &y) != 2){
                printf("Inserisci due numeri interi separati da spazio\n");
            } else {
                printf("Ho ricevuto %d e %d\n", x, y);
            }

            q = (x*x)+(y*y);
            char risposta[100];
            snprintf(risposta, sizeof(risposta), "Risposta: %d\n", q);

            sendto(sockfd, risposta, strlen(risposta)+1, 0, (struct sockaddr*)&cli_addr, clilen);

        }
    }
}