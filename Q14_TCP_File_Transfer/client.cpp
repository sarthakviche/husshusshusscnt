#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

// send() may send fewer bytes than asked, so keep sending until all 'len' bytes are out
bool sendAll(int fd, const void* data, size_t len) {
    const char* p = (const char*)data;
    while (len > 0) {
        ssize_t n = send(fd, p, len, 0);
        if (n <= 0) return false;
        p += n;
        len -= n;
    }
    return true;
}

// Convert a 64-bit number from this computer's byte order to network byte order
uint64_t htonll(uint64_t x) {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    return ((uint64_t)htonl(x & 0xffffffff) << 32) | htonl(x >> 32);
#else
    return x;
#endif
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file>\n";
        return 1;
    }

    // Open the file and find its size
    std::ifstream in(argv[1], std::ios::binary | std::ios::ate);
    if (!in) {
        std::cerr << "Cannot open file\n";
        return 1;
    }
    uint64_t size = (uint64_t)in.tellg();
    in.seekg(0);

    std::string name = argv[1];
    if (name.size() > 200) {
        std::cerr << "Filename too long\n";
        return 1;
    }

    // Connect to the server on this computer, port 5002
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5002);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(fd, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the header: filename length, filename, file size
    uint16_t nameLenNet = htons((uint16_t)name.size());
    uint64_t sizeNet = htonll(size);
    if (!sendAll(fd, &nameLenNet, sizeof(nameLenNet)) ||
        !sendAll(fd, name.data(), name.size()) ||
        !sendAll(fd, &sizeNet, sizeof(sizeNet))) {
        std::cerr << "Header send failed\n";
        return 1;
    }

    // Send the file data, one piece at a time
    char buffer[8192];
    while (in) {
        in.read(buffer, sizeof(buffer));
        std::streamsize n = in.gcount();
        if (n > 0 && !sendAll(fd, buffer, (size_t)n)) {
            std::cerr << "Send failed\n";
            return 1;
        }
    }

    std::cout << "Sent " << size << " bytes.\n";
    shutdown(fd, SHUT_WR);
    close(fd);
}
