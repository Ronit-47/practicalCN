#include <iostream>
#include <winsock2.h> // Windows socket library
using namespace std;

int main() {
    char ch;
    cout << "Enter a single ASCII character (e.g., A): ";
    cin >> ch;

    int val = (int)ch; // Get ASCII integer value
    int d[7]; // Array to hold 7 binary bits
    for (int i = 6; i >= 0; i--) { // Convert decimal ASCII to 7-bit binary
        d[i] = val % 2;
        val /= 2;
    }

    int b[12]; // 1-indexed array for 11-bit Hamming codeword
    b[3] = d[0]; b[5] = d[1]; b[6] = d[2]; b[7] = d[3]; // Place data bits
    b[9] = d[4]; b[10] = d[5]; b[11] = d[6];

    // Calculate 4 even parity bits at powers of 2 (1, 2, 4, 8)
    b[1] = b[3] ^ b[5] ^ b[7] ^ b[9] ^ b[11];
    b[2] = b[3] ^ b[6] ^ b[7] ^ b[10] ^ b[11];
    b[4] = b[5] ^ b[6] ^ b[7];
    b[8] = b[9] ^ b[10] ^ b[11];

    cout << "Encoded 11-bit Hamming Code: ";
    for (int i = 1; i <= 11; i++) cout << b[i];
    cout << endl;

    int err;
    cout << "Enter bit position to flip (1-11), or 0 for no error: ";
    cin >> err;
    if (err >= 1 && err <= 11) b[err] = 1 - b[err]; // Simulate 1-bit error

    char code[12]; // Convert int array to char array for socket transmission
    for (int i = 1; i <= 11; i++) code[i - 1] = b[i] + '0';
    code[11] = '\0';
    cout << "Transmitting: " << code << endl;

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0); // Create TCP socket
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000); // Receiver's port
    addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost IP

    connect(sock, (sockaddr*)&addr, sizeof(addr)); // Connect to receiver
    send(sock, code, 11, 0); // Send 11-bit codeword over TCP

    closesocket(sock); // Close socket
    WSACleanup(); // Clean up Winsock
    return 0;
}
