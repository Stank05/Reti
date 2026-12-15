/* A simple server in the internet domain using TCP
   The port number is passed as an argument
 */

#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <time.h>       /* funzioni time() e ctime() */
#include <unistd.h>
#include <sys/types.h>  /* tipi di dati di sistema */
#include <sys/socket.h> /* definizioni utili per le socket() */
#include <netinet/in.h>
#include <arpa/inet.h>

void error(char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
  int sockfd, portno, clilen, newsockfd, locallen;
  struct sockaddr_in serv_addr, cli_addr, local_addr;
  pid_t pid;

  if(argc < 2){
    error("ERROR, no port provided");
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if(sockfd < 0){
    error("ERROR opening socket");
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  portno = atoi(argv[1]);
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if(bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0){
    error("ERROR on bind");
  }

  listen(sockfd, 5);
  
  do{
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, (socklen_t*)&clilen);
    if(newsockfd<0){
      error("ERROR on accept");
    }

    pid = fork();

    if (pid == 0)
    {
      close(sockfd);

      locallen = sizeof(local_addr);
      if(getsockname(newsockfd, (struct sockaddr*)&local_addr, (socklen_t*)&locallen) < 0){
        error("ERROR in getsockname");
      }

      printf("Client: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
      printf("Server: %s:%d\n", inet_ntoa(local_addr.sin_addr), ntohs(local_addr.sin_port));

      close(newsockfd);

      exit(0);
    }

    close(newsockfd);
  }while(1);
  return 0;
}
