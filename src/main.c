#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

int main() {

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        return 1;
    }
    printf("created socket\n");

    struct sockaddr addr;
    int bind_res = bind(socket_fd, &addr, sizeof(addr));
    if (bind_res == -1) {
        perror("bind");
        return 1;
    }

    /*if (write(socket_fd, "hello\n", 6) == -1) {
        perror("write");
        return 1;
    }*/

    while (1) {
        printf("waiting for request...\n");
        // recieve request here

        // temp
        sleep(1);
    }

    close(socket_fd);

    return 0;
}