#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

// recv() may return fewer bytes than asked, so keep reading until we have 'len' bytes
bool recvAll(int fd, void* data, size_t len) {
    char* p = (char*)data;
    while (len > 0) {
        ssize_t n = recv(fd, p, len, 0);
        if (n <= 0) return false;
        p += n;
        len -= n;
    }
    return true;
}

// Convert a 64-bit number from network byte order to this computer's byte order
uint64_t ntohll(uint64_t x) {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    return ((uint64_t)ntohl(x & 0xffffffff) << 32) | ntohl(x >> 32);
#else
    return x;
#endif
}

int main() {
    // Create the socket, bind to port 5002 and listen
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        perror("socket");
        return 1;
    }
    int yes = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5002);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(serverFd, (sockaddr*)&addr, sizeof(addr)) < 0 || listen(serverFd, 1) < 0) {
        perror("bind/listen");
        return 1;
    }

    std::cout << "Waiting for file on port 5002...\n";
    int clientFd = accept(serverFd, nullptr, nullptr);
    if (clientFd < 0) {
        perror("accept");
        return 1;
    }

    // The client first sends: filename length, filename, file size
    uint16_t nameLenNet;
    uint64_t sizeNet;
    if (!recvAll(clientFd, &nameLenNet, sizeof(nameLenNet))) {
        std::cerr << "Header error\n";
        return 1;
    }
    uint16_t nameLen = ntohs(nameLenNet);
    if (nameLen == 0 || nameLen > 200) {
        std::cerr << "Invalid filename length\n";
        return 1;
    }

    std::string name(nameLen, '\0');
    if (!recvAll(clientFd, &name[0], nameLen) || !recvAll(clientFd, &sizeNet, sizeof(sizeNet))) {
        std::cerr << "Header error\n";
        return 1;
    }
    uint64_t size = ntohll(sizeNet);

    // Save as "received_<name>", dropping any folder part of the name
    size_t slash = name.find_last_of("/\\");
    if (slash != std::string::npos) name = name.substr(slash + 1);
    std::string outName = "received_" + name;

    std::ofstream out(outName, std::ios::binary);
    if (!out) {
        std::cerr << "Cannot create output\n";
        return 1;
    }

    // Then the file data arrives in pieces until 'size' bytes are received
    char buffer[8192];
    uint64_t left = size;
    while (left > 0) {
        size_t want = left > sizeof(buffer) ? sizeof(buffer) : (size_t)left;
        ssize_t n = recv(clientFd, buffer, want, 0);
        if (n <= 0) {
            std::cerr << "Transfer interrupted\n";
            return 1;
        }
        out.write(buffer, n);
        left -= n;
    }
    out.close();

    std::cout << "Saved " << size << " bytes to " << outName << '\n';
    close(clientFd);
    close(serverFd);
}
