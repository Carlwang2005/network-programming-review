#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) return 1;

    struct sockaddr_in serveraddr = {0};
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        close(sockfd);
        return 1;
    }

    const char message[] = "hello world";
    ssize_t len = strlen(message);
    ssize_t sent = 0;
    while (sent < len) {
        ssize_t bytes_sent = write(sockfd, message + sent, len - sent);
        if (bytes_sent <= 0) {
            close(sockfd);
            return 1;
        }
        sent += bytes_sent;
    }

    char buffer[sizeof(message)] = {0};
    ssize_t received = 0;
    while (received < len) {
        ssize_t bytes_read = read(sockfd, buffer + received, len - received);
        if (bytes_read <= 0) {
            close(sockfd);
            return 1;
        }
        received += bytes_read;
    }
    printf("Received: %s\n", buffer);
    close(sockfd);
    return 0;
}
