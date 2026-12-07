#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5012); // Port 5012 for Exp 12
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);
    cout << "Media Server waiting on port 5012...\n";

    SOCKET client = accept(server, NULL, NULL);

    char outName[100];
    cout << "Enter output filename to save as (e.g., recv_audio.mp3 or recv_video.mp4): ";
    cin >> outName;

    // Open in binary mode so audio/video bytes are NOT altered
    ofstream outFile(outName, ios::binary);

    char buffer[4096]; // 4 KB buffer for faster media transfer
    int bytesRead;
    long totalBytes = 0;

    while ((bytesRead = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        outFile.write(buffer, bytesRead); // Write raw binary chunk
        totalBytes += bytesRead;
    }

    cout << "Media file saved as '" << outName << "' (" << totalBytes << " bytes).\n";

    outFile.close();
    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
