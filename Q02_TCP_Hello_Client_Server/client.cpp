#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <string>

int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); return 1; }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(fd, reinterpret_cast<sockaddr*>(&server), sizeof(server)) < 0) {
        perror("connect"); close(fd); return 1;
    }

    const std::string msg = "Hello Server!";
    if (send(fd, msg.c_str(), msg.size(), 0) < 0) perror("send");

    char buffer[1024]{};
    ssize_t n = recv(fd, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) { buffer[n] = '\0'; std::cout << "Server says: " << buffer << '\n'; }

    close(fd);
    return 0;
}
