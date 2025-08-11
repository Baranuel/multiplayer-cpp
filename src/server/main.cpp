#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstdio>
#include <arpa/inet.h>

#define BUFFER_LENGTH 1024
#define PORT 8888

int main()
{
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0)
    {
        perror("Sock");
        return 1;
    }

    // SERVER NET CODE
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htons(INADDR_ANY);
    addr.sin_port = htons(PORT);

    int bind_res = bind(fd, (sockaddr *)&addr, sizeof(addr));
    if (bind_res < 0)
    {
        perror("bind");
        close(fd);
        return 1;
    }

    printf("Server listening at port %d\n", PORT);

    // LOOP OVER CLIENT
    char buffer[BUFFER_LENGTH];
    sockaddr_in from{};
    socklen_t fromLen = sizeof(from);

    while (true)
    {
        ssize_t bytes = recvfrom(
            fd, buffer, sizeof(buffer), 0,
            (sockaddr *)&from, &fromLen);

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0'; // null-terminate
        std::cout << "Received " << bytes
                  << " bytes from "
                  << inet_ntoa(from.sin_addr) << ":"
                  << ntohs(from.sin_port)
                  << " -> " << buffer << "\n";
        // Sleep ~1ms to prevent busy-looping
        usleep(1000);
    }

    // 5. Cleanup (never reached here)
    close(fd);

    return 0;
}