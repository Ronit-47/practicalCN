#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5004); // Port 5004 for Exp 7
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);
    cout << "Selective Repeat Receiver waiting on port 5004...\n";

    SOCKET client = accept(server, NULL, NULL);

    int totalFrames = 6;
    bool received[6] = {false}; // Buffer tracking which frames arrived safely
    bool simulatedDrop = false; // Drop frame 2 once
    int receivedCount = 0;
    int frameNum;

    while (receivedCount < totalFrames) {
        int bytes = recv(client, (char*)&frameNum, sizeof(frameNum), 0);
        if (bytes <= 0) break;

        // Simulate frame 2 getting corrupted the first time
        if (frameNum == 2 && !simulatedDrop) {
            cout << "Frame 2 CORRUPTED! Sending NAK for Frame 2 only.\n";
            simulatedDrop = true;
            int nak = -1; // -1 tells sender to retransmit ONLY this frame later
            send(client, (char*)&nak, sizeof(nak), 0);
            continue;
        }

        // Selective Repeat accepts and buffers valid frames even if earlier ones are missing
        if (!received[frameNum]) {
            received[frameNum] = true;
            receivedCount++;
            cout << "Received Frame " << frameNum << " -> Buffered! Sending ACK " << frameNum << endl;
        }
        send(client, (char*)&frameNum, sizeof(frameNum), 0); // Send positive ACK
    }

    cout << "\nAll 6 frames buffered and reassembled in order!\n";
    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
