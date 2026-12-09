#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Every UDP packet starts with this header, followed by the file data
struct Header {
    uint32_t seq;    // chunk number (0, 1, 2, ...)
    uint32_t total;  // how many chunks the whole file has
};

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file>\n";
        return 1;
    }
    std::ifstream in(argv[1], std::ios::binary);
    if (!in) {
        std::cerr << "Cannot open file\n";
        return 1;
    }

    // Cut the file into chunks of up to 1000 bytes
    std::vector<std::string> chunks;
    char buffer[1000];
    while (in) {
        in.read(buffer, sizeof(buffer));
        if (in.gcount() > 0) chunks.emplace_back(buffer, in.gcount());
    }
    if (chunks.empty()) chunks.emplace_back("");  // empty file still sends one chunk

    // Create a UDP socket; the server is on this computer, port 5003
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5003);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Wait at most 1 second for each ACK
    timeval timeout{1, 0};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    uint32_t total = chunks.size();
    char packet[1200];

    // Stop-and-wait: send one chunk, wait for its ACK, resend if it does not arrive
    for (uint32_t i = 0; i < total; i++) {
        Header h{htonl(i), htonl(total)};
        memcpy(packet, &h, sizeof(h));
        memcpy(packet + sizeof(h), chunks[i].data(), chunks[i].size());

        bool acked = false;
        for (int attempt = 0; attempt < 10 && !acked; attempt++) {
            sendto(fd, packet, sizeof(h) + chunks[i].size(), 0, (sockaddr*)&server, sizeof(server));

            uint32_t ack;
            ssize_t n = recv(fd, &ack, sizeof(ack), 0);
            if (n == (ssize_t)sizeof(ack) && ntohl(ack) == i + 1) acked = true;
        }

        if (!acked) {
            std::cerr << "Chunk " << i << " not acknowledged; aborting\n";
            close(fd);
            return 1;
        }
    }

    std::cout << "Sent " << total << " UDP chunks.\n";
    close(fd);
}
