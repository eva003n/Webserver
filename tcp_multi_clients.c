#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define BUFF_SIZE 10000
#define NUM_CLIENTS 3

/* Using pareent-child processese to create multople clients */

void client_process(int client_id)
{
    int client_sock_id;
    struct sockaddr_in server_addr;

    /* create client socket */
    client_sock_id = socket(AF_INET, SOCK_STREAM, 0);

    if (client_sock_id < 0)
    {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }
    /* setup server address*/
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    server_addr.sin_port = htons(SERVER_PORT);

    /* Connect client to server */
    if (connect(client_sock_id, (struct sockaddr *)&server_addr, sizeof(server_addr)) != 0)
    {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }
    else
    {
        printf("[Client %d] [INFO]: Connected to server\n", client_id);
    }

    /* Read-send loop */
    while (1)
    {
        char *message = "Hello\n";
        int message_len = strlen(message);
        char buff[BUFF_SIZE];

        /* Send hardcoded message to tcp server */
        if (
            send(client_sock_id, message, message_len, 0) < 0)
        {
            perror("send() failed");
            exit(EXIT_FAILURE);
        }
        else
        {
            printf("ClientID: %d sent: %s", client_id, message);
        }

        /* Buffer to store server response */
        memset(&buff, 0, BUFF_SIZE);

        /* Read message from server */
        ssize_t read_n = recv(client_sock_id, &buff, sizeof(buff), 0);
        if (read_n <= 0)
        {
            printf("[Client %d] [INFO] Server disconnected, closing client\n", client_id);
            close(client_sock_id);
            exit(EXIT_FAILURE);
        }

        /* Print server message */
        printf("[Clent %d] [INFO] SERVER MESSAGE: %s\n", client_id, buff);

        break;
    }
    close(client_sock_id);
}

int main(void)
{
    pid_t pid;
    int i;

    /* Fork multiple clients */
    for (i = 0; i < NUM_CLIENTS; i++)
    {
        pid = fork();

        if (pid < 0)
        {
            perror("fork() failed");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0)
        {
            /* Child process runs the client */
            client_process(i + 1);
            exit(EXIT_SUCCESS);
        }
    }

    /* parrent process waits for child processes to complete */
    for (i = 0; i < NUM_CLIENTS; i++)
    {
        if (
            wait(NULL) < 0)
        {
            perror("wait() failed");
            break;
        }
    }

    return 0;
}