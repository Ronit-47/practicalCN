#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0); // Create TCP socket
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5010);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost IP

    connect(sock, (sockaddr*)&addr, sizeof(addr)); // Connect to server

    // --- PART A: SAY HELLO ---
    const char* hello = "Hello from Client!";
    send(sock, hello, strlen(hello), 0); // Send greeting

    char reply[100] = {0};
    recv(sock, reply, sizeof(reply) - 1, 0); // Receive server's greeting
    cout << "Server says: " << reply << endl;

    // --- PART B: SEND FILE ---
    ifstream inFile("sample.txt", ios::binary); // Open file to send
    if (!inFile) {
        cout << "Error: Create a 'sample.txt' file in this folder first!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    while (!inFile.eof()) {
        inFile.read(buffer, sizeof(buffer)); // Read up to 1024 bytes
        int bytes = inFile.gcount();         // Exact number of bytes read
        if (bytes > 0) {
            send(sock, buffer, bytes, 0);    // Send chunk over TCP
        }
    }

    cout << "File 'sample.txt' sent successfully!\n";

    inFile.close();
    closesocket(sock); // Closing socket signals EOF to server
    WSACleanup();
    return 0;
}
