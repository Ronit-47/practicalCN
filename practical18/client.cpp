#include <iostream>
#include <cstdio>
#include <cstring>
#include <winsock2.h>
using namespace std;

// Background thread: continuously listens for incoming chat messages
DWORD WINAPI receiveMessages(LPVOID param) {
    SOCKET sock = *(SOCKET*)param;
    char msg[512];

    while (true) {
        memset(msg, 0, sizeof(msg));
        int bytes = recv(sock, msg, sizeof(msg) - 1, 0);
        if (bytes <= 0) break;
        cout << "\n" << msg << "\nYou: "; // Print incoming message cleanly
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5018);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    char name[50];
    cout << "Enter your chat username: ";
    cin.getline(name, 50);

    // Start background thread so we can receive while typing
    CreateThread(NULL, 0, receiveMessages, &sock, 0, NULL);

    char text[400], fullMsg[512];
    while (true) {
        cout << "You: ";
        cin.getline(text, 400); // Read full line including spaces
        if (strcmp(text, "exit") == 0) break;

        sprintf(fullMsg, "[%s]: %s", name, text); // Format "[Alice]: Hello"
        send(sock, fullMsg, strlen(fullMsg), 0);   // Send over TCP
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
