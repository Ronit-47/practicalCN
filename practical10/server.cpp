#include <iostream>
#include <fstream>   // For reading/writing files
#include <cstring>   // For memset, strlen
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0); // Create TCP socket
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5010); // Port 5010 for Exp 10
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr)); // Bind to port 5010
    listen(server, 1);                            // Listen for 1 client
    cout << "TCP Server waiting on port 5010...\n";

    SOCKET client = accept(server, NULL, NULL);   // Accept client connection
    cout << "Client connected!\n";

    // --- PART A: SAY HELLO ---
    char msg[100] = {0};
    recv(client, msg, sizeof(msg) - 1, 0);        // Receive greeting from client
    cout << "Client says: " << msg << endl;

    const char* reply = "Hello from Server!";
    send(client, reply, strlen(reply), 0);        // Send greeting back to client

    // --- PART B: RECEIVE FILE ---
    ofstream outFile("received.txt", ios::binary); // Create output file
    char buffer[1024];
    int bytesRead;

    // Keep receiving chunks until client closes the connection
    while ((bytesRead = recv(client, buffer, sizeof(buffer), 0)) > 0) {
        outFile.write(buffer, bytesRead); // Write received bytes to file
    }

    cout << "File received and saved as 'received.txt'!\n";

    outFile.close();
    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
