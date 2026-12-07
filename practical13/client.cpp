#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    char inName[100];
    cout << "Enter file to send (e.g., script.py, notes.txt, song.mp3, clip.mp4): ";
    cin >> inName;

    ifstream inFile(inName, ios::binary); // Open file in binary mode
    if (!inFile) {
        cout << "Error: File '" << inName << "' not found!\n";
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0); // Create UDP socket

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5013);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Receiver IP

    char buffer[1024];
    long totalBytes = 0;

    while (!inFile.eof()) {
        inFile.read(buffer, sizeof(buffer)); // Read up to 1024 bytes
        int bytes = inFile.gcount();
        if (bytes > 0) {
            // Send datagram directly without connect()
            sendto(sock, buffer, bytes, 0, (sockaddr*)&serverAddr, sizeof(serverAddr));
            totalBytes += bytes;
            Sleep(1); // Small 1ms pause prevents local UDP buffer overflow
        }
    }

    // Send "EOF" marker so receiver knows when to stop waiting
    sendto(sock, "EOF", 3, 0, (sockaddr*)&serverAddr, sizeof(serverAddr));
    cout << "Sent '" << inName << "' (" << totalBytes << " bytes) over UDP!\n";

    inFile.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}
