#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int server_create_socket_fd(char *port) {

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
    getaddrinfo(NULL, port, &hints, &res);

    // set socket opt (to fix address already in use)
    int yes = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // bind
    //int bind_res = bind(socket_fd, res->ai_addr, res->ai_addrlen);
    if (bind(socket_fd, res->ai_addr, res->ai_addrlen) == -1) {
        perror("bind");
        return 1;
    }

    return socket_fd;
}