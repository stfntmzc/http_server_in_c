#define _POSIX_C_SOURCE 200112L  // to get rid of posix warnings

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "server.h"

#define MYPORT "8080"  // the port users will be connecting to
#define BACKLOG 5  // queue size

int main() {

    // create socket file descriptor
    int socket_fd = server_create_socket_fd(MYPORT);
    /*int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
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
    */
    printf("socket binded\n");

    while (1) {

        // listen for connections
        if (listen(socket_fd, BACKLOG) == -1) {
            perror("listen");
            return 1;
        }
        printf("listening, ready to accept\n");

        // accept incoming connectionsudo lsof -i :9323
        struct sockaddr_storage client_addr;
        socklen_t client_addr_size = sizeof(client_addr);
        int client_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_size);
        if (client_socket_fd == -1) {
            perror("accept");
            return 1;
        }
        printf("accepted connection\n");

        // recv request (tisto gor je baje samo vspostavljanje povezave)
        int max_len = 1000;
        char* http_request_buff = (char*) malloc(max_len * sizeof(char));
        int num_bytes = recv(client_socket_fd, http_request_buff, max_len, 0);
        if (num_bytes == -1) {
            perror("recv");
            return 1;
        } else if (num_bytes == 0) {
            perror("0 bytes received from socket");
            return 1;
        }
        printf("received http request\n");

        if (strncmp(http_request_buff, "GET", 3) == 0) {
            
            printf("received http GET request\n");

            // respond to request

            // create response parts
            char* response_status = "HTTP/1.1 200 OK\r\n";
            char* response_header = "Content-Type: text/html\r\n"
                                    //"Content-Length: 48\r\n"
                                    "\r\n";
            //char* response_body = "<html><body><h1>hello world</h1></body></html>\r\n";
            
            // open index.html
            FILE *index_file = fopen("my_index.html", "r");

            // send response
            int num_bytes_sent = send(client_socket_fd, response_status, strlen(response_status), 0);
            if (num_bytes_sent == -1) {
                perror("send status");
                return 1;
            }
            num_bytes_sent = send(client_socket_fd, response_header, strlen(response_header), 0);
            if (num_bytes_sent == -1) {
                perror("send header");
                return 1;
            }
            /*num_bytes_sent = send(client_socket_fd, response_body, strlen(response_body), 0);
            if (num_bytes_sent == -1) {
                perror("send body");
                return 1;
            }*/
            char c;
            while((c = getc(index_file)) != EOF) {
                num_bytes_sent = send(client_socket_fd, &c, 1, 0);
                if (num_bytes_sent == -1) {
                    perror("send index file");
                    return 1;
                }
            }
            fclose(index_file);
            printf("sent response\n");

            // header (minimal)
            
            /*int res_len = 100000;
            char response = (char*) malloc(res_len * sizeof(char));
            int bytes_sent = send(client_socket_fd, response, res_len, unsigned int flags, const struct sockaddr *to, socklen_t tolen);*/ 

        } else {
            printf("received http non GET request\n");
        }

        close(client_socket_fd);

    }

    close(socket_fd);

    return 0;
}