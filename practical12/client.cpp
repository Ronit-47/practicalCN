#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    char inName[100];
    cout << "Enter audio/video filename to send (e.g., test.mp3 or test.mp4): ";
    cin >> inName;

    ifstream inFile(inName, ios::binary); // Open media file in binary mode
    if (!inFile) {
        cout << "Error: File '" << inName << "' not found!\n";
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5012);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    char buffer[4096]; // 4 KB chunk buffer
    long totalBytes = 0;

    while (!inFile.eof()) {
        inFile.read(buffer, sizeof(buffer)); // Read binary chunk
        int bytes = inFile.gcount();
        if (bytes > 0) {
            send(sock, buffer, bytes, 0);    // Send chunk over TCP
            totalBytes += bytes;
        }
    }

    cout << "Sent '" << inName << "' (" << totalBytes << " bytes) successfully!\n";

    inFile.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}
