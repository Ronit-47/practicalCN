#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0); // Create TCP socket
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5002); // Port 5002 for Exp 5
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);
    cout << "One-Bit ARQ Receiver waiting on port 5002...\n";

    SOCKET client = accept(server, NULL, NULL); // Accept sender

    int expectedSeq = 0; // Alternating 1-bit sequence number (0 or 1)
    char buf[50];

    while (true) {
        memset(buf, 0, sizeof(buf)); // Clear buffer
        int bytes = recv(client, buf, sizeof(buf) - 1, 0); // Receive frame
        if (bytes <= 0 || strcmp(buf, "END") == 0) break; // Stop if sender is done

        cout << "\nReceived: " << buf << " (Expected Seq: " << expectedSeq << ")";

        // Ask user whether to simulate a lost/corrupted frame
        char drop;
        cout << "\nSimulate frame loss/error? (y/n): ";
        cin >> drop;

        if (drop == 'y' || drop == 'Y') {
            cout << "-> Frame dropped! Sending NAK (Timeout simulation)...\n";
            send(client, "NAK", 3, 0); // Tell sender to retransmit
        } else {
            cout << "-> Frame accepted! Sending ACK " << expectedSeq << "\n";
            send(client, "ACK", 3, 0); // Acknowledge valid frame
            expectedSeq = 1 - expectedSeq; // Flip 1-bit sequence (0 -> 1, 1 -> 0)
        }
    }

    cout << "\nAll frames received. Closing connection.\n";
    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
