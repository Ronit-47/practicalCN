#include <iostream>
#include <cstdio>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5002);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr)); // Connect to receiver

    int totalFrames = 4; // Total frames to send
    int seq = 0;         // 1-bit sequence number (0 or 1)
    char frame[50], reply[10];

    for (int i = 0; i < totalFrames; ) {
        // Format frame message: e.g., "Frame 0 [Seq:0]"
        sprintf(frame, "Frame %d [Seq:%d]", i, seq);
        cout << "\nSending: " << frame << endl;
        send(sock, frame, strlen(frame), 0); // Transmit frame

        memset(reply, 0, sizeof(reply));
        recv(sock, reply, sizeof(reply) - 1, 0); // Wait for ACK or NAK

        if (strcmp(reply, "ACK") == 0) {
            cout << "-> Received ACK! Moving to next frame.\n";
            seq = 1 - seq; // Flip 1-bit sequence number
            i++;           // Advance to next frame
        } else {
            cout << "-> Timeout / NAK received! Retransmitting same frame...\n";
            // Notice 'i' and 'seq' do NOT change, so it resends the same frame
        }
    }

    send(sock, "END", 3, 0); // Signal end of transmission
    cout << "\nTransmission complete.\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}
