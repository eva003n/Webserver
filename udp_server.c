#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080
#define BUFF_SIZE 10000

typedef struct
{
    char message[BUFF_SIZE];
    struct sockaddr_in client_addr;
    int sockfd;
    socklen_t addr_len;
} client_data_t;

void strreverse(char *str)
{
    int start = 0, end = strlen(str) - 2; /* end(zero-based and excludes the null terminator)  */

    for (start; start < end; start++, end--)
    {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
    }
};

void *handle_client(void *arg)
{
    client_data_t *data = (client_data_t *)arg;
    printf("[INFO]: CLIENT MESSAGE: %s", data->message);

    /* reverse the string */
    strreverse(data->message);
    /* Send message to client */
    sendto(data->sockfd, data->message, strlen(data->message), 0, (struct sockaddr *)&data->client_addr, data->addr_len);

    /* free allocated memory */
    free(data);
    /* Return control to main thread */
    pthread_exit(NULL);
}

int main(void)
{
    /* Set up UDP socket */
    int listen_sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    char buff[BUFF_SIZE];
    char server_ip[INET6_ADDRSTRLEN], client_ip[INET6_ADDRSTRLEN];
    struct sockaddr_in server_addr, client_addr;
    pthread_t thread_id;

    /* Set up server address */
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    /* Bind socket to addresss and port */
    bind(listen_sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    inet_ntop(AF_INET, &server_addr.sin_addr, server_ip, sizeof(server_ip));
    printf("[INFO]: Server listening on %s:%d\n", server_ip, PORT);

    /* receive-send loop*/
    while (1)
    {
        socklen_t socklen = sizeof(client_addr);
        ssize_t read_n = recvfrom(listen_sock_fd, &buff, BUFF_SIZE, 0, (struct sockaddr *)&client_addr, &socklen);
        buff[read_n] = '\0';

        client_data_t *data = (client_data_t *)malloc(sizeof(client_data_t));
        strcpy(data->message, buff);
        data->client_addr = client_addr;
        data->sockfd = listen_sock_fd;
        data->addr_len = socklen;

        /* Multithreading to handle multiple clients */
        if (pthread_create(&thread_id, NULL, handle_client, (void *)data) != 0)
        {
            perror("pthread_create() failed");
            free(data);
            exit(EXIT_FAILURE);
        }

        /* Detach thread to allow independent execution */
        pthread_detach(thread_id);
    }
    /* close listening socket */
    close(listen_sock_fd);
    return 0;
}