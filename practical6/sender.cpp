#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5003);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    int totalFrames = 6; // Frames 0 to 5
    int windowSize = 3;  // Max unacknowledged frames in flight
    int base = 0;        // First unacknowledged frame in window

    while (base < totalFrames) {
        int end = base + windowSize;
        if (end > totalFrames) end = totalFrames;

        cout << "\n--- Sending Window [" << base << " to " << end - 1 << "] ---\n";
        bool errorOccurred = false;

        for (int i = base; i < end; i++) {
            cout << "Sending Frame " << i << endl;
            send(sock, (char*)&i, sizeof(i), 0); // Send frame number

            int ack;
            recv(sock, (char*)&ack, sizeof(ack), 0); // Receive ACK or NAK

            if (ack >= 0) {
                cout << "-> ACK received for Frame " << ack << endl;
            } else {
                cout << "-> NAK! Error at Frame " << -ack << ". Going back to Frame " << -ack << "!\n";
                base = -ack; // Go-Back-N: rewind base to the lost frame
                errorOccurred = true;
                break; // Stop current window and retransmit from lost frame
            }
        }

        if (!errorOccurred) {
            base = end; // Slide window forward
        }
    }

    cout << "\nAll frames sent and acknowledged!\n";
    closesocket(sock);
    WSACleanup();
    return 0;
}
