#include<arpa/inet.h>
#include<netdb.h>
#include<netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFF_SIZE 10000

int main(void) {

    int client_sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(client_sock_fd < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }
   /* Address of where the client intends to connect to */
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; /* IPV4 address */
    // server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr.s_addr);
    server_addr.sin_port = htons(SERVER_PORT);

    if(connect(client_sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }else {
        printf("[INFO]: Connected to tcp server\n");
    }

    while(1) {

        char *message = NULL;
        size_t message_len = 0, read_n;

        read_n = getline(&message, &message_len, stdin);

        if(read_n < 0) {
            perror("getline() failed");
            free(message);
            exit(EXIT_FAILURE);

        }
        
       /*  message[read_n - 1]; */
      
        ssize_t sent_bytes = send(client_sock_fd, message, strlen(message), 0);

        if(sent_bytes < 0) {
            perror("send() failed");
            
            close(client_sock_fd);
            exit(EXIT_FAILURE);
        }

        char buff[BUFF_SIZE];
        memset(&buff, 0, sizeof(buff));

        ssize_t read_bytes = recv(client_sock_fd, buff, sizeof(buff), 0);

        if(read_bytes < 0) {
            perror("read() failed");

            close(client_sock_fd);
            exit(EXIT_FAILURE);
        }

        printf("[SERVER MESSAGE]: %s", buff);

    }


    return 0;
}