#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

SOCKET clients[10];  // Array to store up to 10 connected clients
int clientCount = 0; // Current number of connected clients

// Thread function: runs independently for each connected client
DWORD WINAPI handleClient(LPVOID param) {
    SOCKET mySock = *(SOCKET*)param;
    char msg[512];

    while (true) {
        memset(msg, 0, sizeof(msg));
        int bytes = recv(mySock, msg, sizeof(msg) - 1, 0); // Wait for message from this client
        if (bytes <= 0) break; // Client disconnected

        cout << msg << endl; // Display message on server console

        // Broadcast message to all OTHER connected clients
        for (int i = 0; i < clientCount; i++) {
            if (clients[i] != mySock) {
                send(clients[i], msg, bytes, 0);
            }
        }
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5018); // Port 5018 for Exp 18
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);
    cout << "TCP Multithreaded Chat Server running on port 5018...\n";

    while (true) {
        SOCKET newClient = accept(server, NULL, NULL); // Accept new chat user
        clients[clientCount] = newClient;
        cout << "Client " << clientCount + 1 << " joined the chat!\n";

        // Spawn a new thread for this client
        CreateThread(NULL, 0, handleClient, &clients[clientCount], 0, NULL);
        clientCount++;
    }

    closesocket(server);
    WSACleanup();
    return 0;
}
