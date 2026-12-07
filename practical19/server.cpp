#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

SOCKET sock;
sockaddr_in peerAddr;
int peerLen = sizeof(peerAddr);
bool peerConnected = false; // Becomes true once client sends first message

// Background thread: receives UDP datagrams asynchronously
DWORD WINAPI receiveUDP(LPVOID param) {
    char msg[512];
    while (true) {
        memset(msg, 0, sizeof(msg));
        int bytes = recvfrom(sock, msg, sizeof(msg) - 1, 0, (sockaddr*)&peerAddr, &peerLen);
        if (bytes > 0) {
            peerConnected = true; // Save sender's IP & port so we can reply
            cout << "\n[Peer]: " << msg << "\nYou: ";
        }
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0); // Create UDP socket
    sockaddr_in myAddr;
    myAddr.sin_family = AF_INET;
    myAddr.sin_port = htons(5019); // Port 5019 for Exp 19
    myAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&myAddr, sizeof(myAddr));
    cout << "UDP Chat Server waiting on port 5019...\n";

    CreateThread(NULL, 0, receiveUDP, NULL, 0, NULL); // Start receiver thread

    char text[512];
    while (true) {
        cout << "You: ";
        cin.getline(text, 512);
        if (strcmp(text, "exit") == 0) break;

        if (peerConnected) {
            sendto(sock, text, strlen(text), 0, (sockaddr*)&peerAddr, peerLen);
        } else {
            cout << "Wait for client to send the first message!\n";
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
