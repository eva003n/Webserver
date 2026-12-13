#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFF_SIZE 10000
#define MAX_ACCEPT_BACKLOG 5 /* Max pending connections to queue before refusing new connections */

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

int main(void)
{
    /* listening socket */
    int listen_socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket_fd < 0)
    {
        perror("socket() failed!");
        exit(EXIT_FAILURE);
    }

    /* Setting socket option to reuse address, to prevent address in use error while a socket is in TIME_WAIT state */
    int enable = 1; /* true */
    setsockopt(listen_socket_fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int));

    /* Assign server address  */
    struct sockaddr_in server_addr;
    char server_ip[INET_ADDRSTRLEN];

    server_addr.sin_family = AF_INET;                /* IPV4 address */
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY); /* Accept connection o any IP on hosts */
    server_addr.sin_port = htons(PORT);              /* network byte order port */

    /* Binding listening socket to port */
    int bind_state = bind(listen_socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)); /* return 0 on success -1 on error */

    if (bind_state < 0)
    {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    /* Listen for connections to that socket */
    int listen_state = listen(listen_socket_fd, MAX_ACCEPT_BACKLOG); /* returns 0 or -1 */

    if (listen_state < 0)
    {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    inet_ntop(AF_INET, &server_addr.sin_addr, server_ip, sizeof(server_ip));
    printf("[INFO]: Server listening on %s:%d\n", server_ip, PORT);

    /* Accept client connection */
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

   while(1) {
       /* Blocks until a clent coonects then returns a new socket fd specificaly for that connection the original socket fs continues listening for more connections */
       int conn_sock_fd = accept(listen_socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);

       if (conn_sock_fd < 0)
       {
           perror("accept() failed");
           exit(EXIT_FAILURE);
       }
       else
       {
           char client_ip[INET_ADDRSTRLEN];
           inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
           printf("[INFO]: Connection accepted from %s:%d\n", client_ip, client_addr.sin_port);
       }

       while (1)
       {

           /* Create a buffer to store client messages(by efault its initialized to 0) */
           char buff[BUFF_SIZE];
           memset(buff, 0, BUFF_SIZE);

           /* Read message from client  to buffer*/
           ssize_t read_bytes = recv(conn_sock_fd, buff, sizeof(buff), 0);

           /* Client closed connection or an error occured */
           if (read_bytes < 0)
           { /* error while receiving data */
               perror("recv() failed");
               exit(EXIT_FAILURE);
           }
           else if (read_bytes == 0)
           {
               printf("[INFO]: Client disconnected, closing socket\n");
               break;
           }
           else
           {
               /* Print message from client */
               printf("[CLIENT MESSAGE]: %s", buff);
               /* Reverse client message */
               strreverse(buff);

               int sent_bytes = send(conn_sock_fd, buff, read_bytes, 0);
               if (sent_bytes < 0)
               {
                   perror("send() failed");
                   exit(EXIT_FAILURE);
               }
           }
       }
   }
   
}