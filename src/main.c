#define _POSIX_C_SOURCE 200112L  // to get rid of posix warnings

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define MYPORT "8080"  // the port users will be connecting to
#define BACKLOG 5  // queue size

int main() {

    // create socket file descriptor
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        return 1;
    }
    printf("created socket\n");

    // address info for binding
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;
    // get info
    getaddrinfo(NULL, MYPORT, &hints, &res);

    // bind
    //int bind_res = bind(socket_fd, res->ai_addr, res->ai_addrlen);
    if (bind(socket_fd, res->ai_addr, res->ai_addrlen) == -1) {
        perror("bind");
        return 1;
    }
    printf("socket binded\n");

    // listen for connections
    if (listen(socket_fd, BACKLOG) == -1) {
        perror("listen");
        return 1;
    }
    printf("listening, ready to accept\n");

    // accept incoming connection
    struct sockaddr_storage client_addr;
    socklen_t client_addr_size = sizeof(client_addr);
    int client_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_size);
    if (client_socket_fd == -1) {
        perror("accept");
        return 1;
    }
    int bytes_sent = send(client_socket_fd, "hello world", 11, 0);
    printf("%d\n", sizeof("hello world"));
    if (bytes_sent == -1) {
        perror("send");
        return 1;
    }
    printf("message sent\n");

    while (1) {
        printf("waiting for request...\n");
        // recieve request here

        // temp
        sleep(1);
    }

    close(socket_fd);

    return 0;
}