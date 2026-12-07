#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

SOCKET sock;
sockaddr_in serverAddr;
int serverLen = sizeof(serverAddr);

// Background thread: continuously listens for UDP replies
DWORD WINAPI receiveUDP(LPVOID param) {
    char msg[512];
    sockaddr_in fromAddr;
    int fromLen = sizeof(fromAddr);

    while (true) {
        memset(msg, 0, sizeof(msg));
        int bytes = recvfrom(sock, msg, sizeof(msg) - 1, 0, (sockaddr*)&fromAddr, &fromLen);
        if (bytes > 0) {
            cout << "\n[Server]: " << msg << "\nYou: ";
        }
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0); // Create UDP socket
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5019);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send initial packet so the OS assigns us a port and server learns our address
    const char* joinMsg = "Client joined the UDP chat!";
    sendto(sock, joinMsg, strlen(joinMsg), 0, (sockaddr*)&serverAddr, serverLen);

    CreateThread(NULL, 0, receiveUDP, NULL, 0, NULL); // Start receiver thread

    char text[512];
    while (true) {
        cout << "You: ";
        cin.getline(text, 512);
        if (strcmp(text, "exit") == 0) break;

        sendto(sock, text, strlen(text), 0, (sockaddr*)&serverAddr, serverLen);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
