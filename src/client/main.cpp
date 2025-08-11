#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstdio>
#include <arpa/inet.h>
#include <cstring>
#include <vector>

#define BUFFER_LENGTH 2048
#define PORT 8888

int main()
{
    int sockfd;
    const char message[BUFFER_LENGTH] = "Hello from client";
    struct sockaddr_in servaddr;

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket creation fail( ed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    // Filling server information
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htons(INADDR_ANY);

    sendto(sockfd, (const char *)message, BUFFER_LENGTH,
           MSG_CONFIRM, (const struct sockaddr *)&servaddr,
           sizeof(servaddr));

    close(sockfd);
    return 0;
}