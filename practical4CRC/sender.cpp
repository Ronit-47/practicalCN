#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

// Performs modulo-2 (XOR) division
void crcDivision(char temp[], const char gen[], int dataLen, int genLen) {
    for (int i = 0; i < dataLen; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < genLen; j++) {
                temp[i + j] = (temp[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }
}

int main() {
    char data[100];
    const char gen[] = "1101"; // Shared generator polynomial
    cout << "Enter binary data (e.g., 100100): ";
    cin >> data;

    int dataLen = strlen(data);
    int genLen = strlen(gen);

    char temp[100];
    strcpy(temp, data);
    for (int i = 0; i < genLen - 1; i++) temp[dataLen + i] = '0'; // Append (genLen-1) zeros
    temp[dataLen + genLen - 1] = '\0';

    crcDivision(temp, gen, dataLen, genLen); // Compute CRC remainder

    char frame[100];
    strcpy(frame, data); // Start frame with original data
    for (int i = 0; i < genLen - 1; i++) {
        frame[dataLen + i] = temp[dataLen + i]; // Append CRC remainder
    }
    frame[dataLen + genLen - 1] = '\0';
    cout << "Transmitted Frame (Data + CRC): " << frame << endl;

    int err;
    cout << "Enter bit position to flip (1-" << strlen(frame) << "), or 0 for no error: ";
    cin >> err;
    if (err >= 1 && err <= (int)strlen(frame)) {
        frame[err - 1] = (frame[err - 1] == '0') ? '1' : '0'; // Corrupt chosen bit
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5001);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr));
    send(sock, frame, strlen(frame), 0); // Send frame over TCP
    cout << "Sent: " << frame << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}
