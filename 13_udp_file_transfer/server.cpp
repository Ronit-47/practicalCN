#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock

    // Create UDP socket (SOCK_DGRAM = connectionless datagrams)
    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr, clientAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5013); // Port 5013 for Exp 13
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr)); // Bind UDP socket
    cout << "UDP Receiver ready on port 5013...\n";

    char outName[100];
    cout << "Enter filename to save as (e.g., out.py, out.txt, out.mp3, out.mp4): ";
    cin >> outName;

    ofstream outFile(outName, ios::binary); // Open output file in binary mode
    char buffer[1024];
    int clientLen = sizeof(clientAddr);
    long totalBytes = 0;

    while (true) {
        // Receive a UDP datagram packet
        int bytes = recvfrom(server, buffer, sizeof(buffer), 0, (sockaddr*)&clientAddr, &clientLen);
        if (bytes <= 0) break;

        // Check for our custom "EOF" packet signaling transfer completion
        if (bytes == 3 && strncmp(buffer, "EOF", 3) == 0) {
            break;
        }

        outFile.write(buffer, bytes); // Write raw bytes to file
        totalBytes += bytes;
    }

    cout << "Saved '" << outName << "' (" << totalBytes << " bytes) successfully!\n";

    outFile.close();
    closesocket(server);
    WSACleanup();
    return 0;
}
