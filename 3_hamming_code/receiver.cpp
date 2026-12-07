#include <iostream>
#include <winsock2.h> // Windows socket library
using namespace std;

int main() {
    WSADATA wsa; // Holds Winsock initialization info
    WSAStartup(MAKEWORD(2, 2), &wsa); // Start Winsock v2.2

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0); // Create TCP socket
    sockaddr_in addr; // Server address structure
    addr.sin_family = AF_INET; // IPv4
    addr.sin_port = htons(5000); // Port 5000 (network byte order)
    addr.sin_addr.s_addr = INADDR_ANY; // Accept connections on any local IP

    bind(server, (sockaddr*)&addr, sizeof(addr)); // Bind socket to port 5000
    listen(server, 1); // Listen for 1 incoming connection
    cout << "Receiver waiting on port 5000...\n";

    SOCKET client = accept(server, NULL, NULL); // Accept sender connection

    char code[12] = {0}; // Buffer for 11-bit Hamming code + null terminator
    recv(client, code, 11, 0); // Receive 11 bytes from sender
    cout << "Received 11-bit code: " << code << endl;

    int b[12]; // 1-indexed array for Hamming bit positions 1..11
    for (int i = 1; i <= 11; i++) {
        b[i] = code[i - 1] - '0'; // Convert char '0'/'1' to int 0/1
    }

    // Recalculate even parity checks (syndrome bits)
    int c1 = b[1] ^ b[3] ^ b[5] ^ b[7] ^ b[9] ^ b[11];
    int c2 = b[2] ^ b[3] ^ b[6] ^ b[7] ^ b[10] ^ b[11];
    int c4 = b[4] ^ b[5] ^ b[6] ^ b[7];
    int c8 = b[8] ^ b[9] ^ b[10] ^ b[11];

    // Convert binary syndrome (c8 c4 c2 c1) to decimal error position
    int pos = c1 * 1 + c2 * 2 + c4 * 4 + c8 * 8;

    if (pos == 0) {
        cout << "No error detected.\n";
    } else {
        cout << "Error detected at position: " << pos << endl;
        b[pos] = 1 - b[pos]; // Flip the corrupted bit to correct it
        cout << "Corrected code: ";
        for (int i = 1; i <= 11; i++) cout << b[i];
        cout << endl;
    }

    // Reconstruct 7-bit ASCII value from data bit positions (3,5,6,7,9,10,11)
    int ascii = b[3]*64 + b[5]*32 + b[6]*16 + b[7]*8 + b[9]*4 + b[10]*2 + b[11];
    cout << "Decoded Character: " << (char)ascii << endl;

    closesocket(client); // Close client socket
    closesocket(server); // Close server socket
    WSACleanup(); // Clean up Winsock
    return 0;
}
