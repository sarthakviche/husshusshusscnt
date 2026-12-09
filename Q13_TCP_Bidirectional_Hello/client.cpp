#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <string>

int main() {
    // 1. Create a TCP socket
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }

    // 2. Connect to the server on this computer, port 5001
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5001);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(fd, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        close(fd);
        return 1;
    }

    // 3. Read the server's hello, then send ours
    char buffer[512] = {};
    int n = recv(fd, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) std::cout << "Server: " << std::string(buffer, n) << '\n';

    std::string hello = "Hello from client";
    send(fd, hello.data(), hello.size(), 0);

    close(fd);
}
