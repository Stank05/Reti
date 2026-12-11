#include <stdio.h>
#include <stdlib.h>
#include <string.h>     
#include <strings.h>    
#include <unistd.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/types.h>  
#include <sys/socket.h> 

#define MAXLINE 4096

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
	int sockfd;
	int portno, n;
	struct sockaddr_in serv_addr;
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

    do{
        printf("Inserisci il comando: ");
        fgets(sendline, MAXLINE, stdin);
        sendto(sockfd, sendline, strlen(sendline), 0, (struct sockaddr*)&serv_addr,sizeof(serv_addr));

        n = recvfrom(sockfd, recvline, MAXLINE, 0, NULL, NULL);
        if(n < 0){
            error("ERROR receive message");
        }

        // fputs(recvline, stdout);
        recvline[n] = '\0';
        printf("MSG:%s", recvline);

        fgets(sendline, MAXLINE, stdin);
        sendto(sockfd, sendline, strlen(sendline), 0, (struct sockaddr*)&serv_addr,sizeof(serv_addr));

    } while(1);
    
    return 0;
}