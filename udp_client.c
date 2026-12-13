#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define BUFF_SIZE 10000

int main(void)
{
    int sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in server_addr;
    char buff[BUFF_SIZE], message[BUFF_SIZE];

    if (sock_fd < 0)
    {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    /* Set up server address */
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr.s_addr);
    server_addr.sin_port = htons(SERVER_PORT);

    /* Send receive loop */
    while (1)
    {
        printf("Enter string: ");
        fgets(message, BUFF_SIZE, stdin);

        /* Sehd message to servetr */
        sendto(sock_fd, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        /* Receive message from server */
        ssize_t read_n = recvfrom(sock_fd, buff, BUFF_SIZE, 0, NULL, NULL);
        buff[read_n] = '\0';

        printf("[SERVER MESSAGE]: %s", buff);
    }

    close(sock_fd);
    return 0;
}