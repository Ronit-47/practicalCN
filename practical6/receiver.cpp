#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5003); // Port 5003 for Exp 6
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);
    cout << "Go-Back-N Receiver waiting on port 5003...\n";

    SOCKET client = accept(server, NULL, NULL);

    int expected = 0;      // Next frame number expected in order
    int totalFrames = 6;   // Frames 0 to 5
    bool simulatedDrop = false; // Drop frame 2 once to demonstrate Go-Back-N
    int frameNum;

    while (expected < totalFrames) {
        int bytes = recv(client, (char*)&frameNum, sizeof(frameNum), 0); // Receive frame number
        if (bytes <= 0) break;

        // Simulate frame 2 getting lost the first time it arrives
        if (frameNum == 2 && !simulatedDrop) {
            cout << "Frame 2 LOST! Discarding it and requesting retransmission from 2.\n";
            simulatedDrop = true;
            int ack = -expected; // Negative value signals NAK for 'expected'
            send(client, (char*)&ack, sizeof(ack), 0);
            continue;
        }

        if (frameNum == expected) {
            cout << "Received Frame " << frameNum << " -> Accepted! Sending ACK " << expected << endl;
            send(client, (char*)&expected, sizeof(expected), 0); // Send positive ACK
            expected++; // Expect next sequential frame
        } else {
            // Go-Back-N discards out-of-order frames
            cout << "Received Frame " << frameNum << " (Out of order, expected " << expected << ") -> Discarded!\n";
            int ack = -expected; // Request retransmission starting from 'expected'
            send(client, (char*)&ack, sizeof(ack), 0);
        }
    }

    cout << "\nAll frames received in order!\n";
    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
