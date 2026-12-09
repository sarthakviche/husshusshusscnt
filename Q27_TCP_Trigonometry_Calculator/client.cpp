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

    // 2. Connect to the server on this computer, port 5005
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5005);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(fd, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        close(fd);
        return 1;
    }

    // 3. Ask the user for a function and an angle, and send it
    std::string request;
    std::cout << "Enter function and angle in degrees (e.g. sin 30): ";
    std::getline(std::cin, request);
    if (request.empty()) {
        std::cout << "Nothing entered.\n";
        close(fd);
        return 1;
    }
    send(fd, request.data(), request.size(), 0);

    // 4. Print the server's answer
    char buffer[512] = {};
    int n = recv(fd, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) std::cout << "Result: " << std::string(buffer, n) << '\n';

    close(fd);
}
