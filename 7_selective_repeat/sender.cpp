#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5004);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    int totalFrames = 6;
    bool acked[6] = {false}; // Tracks which frames have been acknowledged
    int ackedCount = 0;

    while (ackedCount < totalFrames) {
        for (int i = 0; i < totalFrames; i++) {
            if (!acked[i]) { // Only send frames that haven't been ACKed yet
                cout << "Sending Frame " << i << endl;
                send(sock, (char*)&i, sizeof(i), 0);

                int reply;
                recv(sock, (char*)&reply, sizeof(reply), 0);

                if (reply == i) {
                    cout << "-> ACK received for Frame " << i << endl;
                    acked[i] = true;
                    ackedCount++;
                } else {
                    // Notice: we do NOT stop or discard frames 3, 4, 5!
                    cout << "-> NAK for Frame " << i << "! Will selectively retransmit Frame " << i << " next.\n";
                }
            }
        }
    }

    cout << "\nAll frames selectively acknowledged!\n";
    closesocket(sock);
    WSACleanup();
    return 0;
}
