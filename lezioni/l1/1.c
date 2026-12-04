#include <stdio.h>
#include <sys/socket.h>

int main() {
    int s_listen = socket(AF_INET, SOCK_STREAM, 0);  //sock_stream = TCP, sock_dgram = UDP
    bind(s_listen, (struct sockaddr*)&addr, sizeof(addr));
    int status = listen(s_listen, 5); // -1 = errore

    int s_new = accept(s_listen, (struct sockaddr*)&addr, &len); // -1 = errore

    int send = send(s_new, "Hello", 5, 0); // -1 = errore, send(s_new, buffer, len, 0)

    int recv = recv(s_new, buffer, len, 0); // -1 = errore, recv(s_new, buffer, len, 0)

    

    return 0;
}