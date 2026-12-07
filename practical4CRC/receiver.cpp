#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

// Performs modulo-2 (XOR) division and leaves remainder in 'temp'
void crcDivision(char temp[], const char gen[], int dataLen, int genLen) {
    for (int i = 0; i < dataLen; i++) {
        if (temp[i] == '1') { // Only XOR when leading bit is '1'
            for (int j = 0; j < genLen; j++) {
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1'; // XOR bit by bit
            }
        }
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5001);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);
    cout << "CRC Receiver waiting on port 5001...\n";

    SOCKET client = accept(server, NULL, NULL);

    char frame[100] = {0}; // Buffer for received codeword
    recv(client, frame, sizeof(frame) - 1, 0);
    cout << "Received Frame: " << frame << endl;

    const char gen[] = "1101"; // Generator polynomial (x^3 + x^2 + 1)
    int genLen = strlen(gen);
    int frameLen = strlen(frame);
    int dataLen = frameLen - (genLen - 1);

    char temp[100];
    strcpy(temp, frame); // Copy frame so we don't overwrite original
    crcDivision(temp, gen, dataLen, genLen); // Divide received frame by generator

    bool error = false;
    for (int i = dataLen; i < frameLen; i++) { // Check remainder bits
        if (temp[i] == '1') error = true; // Non-zero remainder means error
    }

    if (error) cout << "Result: ERROR detected in received frame!\n";
    else cout << "Result: NO error detected (Remainder is 000).\n";

    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
