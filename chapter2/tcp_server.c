#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void) {
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) return 1;

    struct sockaddr_in serveraddr = {0};
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listenfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0 ||
        listen(listenfd, 114514) < 0) {
        close(listenfd);
        return 1;
    }

    struct sockaddr_in clientaddr;
    socklen_t client_len = sizeof(clientaddr);
    int connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &client_len);
    if (connfd < 0) {
        close(listenfd);
        return 1;
    }

    ssize_t n;
    char buffer[1024];
    while ((n = read(connfd, buffer, sizeof(buffer))) > 0) {
        ssize_t sent = 0;
        while (sent < n) {
            ssize_t bytes_sent = write(connfd, buffer + sent, n - sent);
            if (bytes_sent <= 0) {
                close(connfd);
                close(listenfd);
                return 1;
            }
            sent += bytes_sent;
        }
    }
    close(connfd);
    close(listenfd);
    return n < 0;
}
