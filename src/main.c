#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main() {

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        return 1;
    }
    printf("created socket\n");

    // address object for binding ?
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, "8080", &hints, &res);

    int bind_res = bind(socket_fd, res->ai_addr, res->ai_addrlen);
    if (bind_res == -1) {
        perror("bind");
        return 1;
    }
    printf("socket binded\n");

    while (1) {
        printf("waiting for request...\n");
        // recieve request here

        // temp
        sleep(1);
    }

    close(socket_fd);

    return 0;
}