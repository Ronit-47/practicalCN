#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5011);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    int mode;
    cout << "1. Arithmetic Calculator\n2. Trigonometry Calculator\nChoose mode (1 or 2): ";
    cin >> mode;
    send(sock, (char*)&mode, sizeof(mode), 0); // Send chosen mode to server

    if (mode == 1) {
        double a, b;
        char op;
        cout << "Enter expression (e.g., 10 + 5): ";
        cin >> a >> op >> b;
        send(sock, (char*)&a, sizeof(a), 0);
        send(sock, (char*)&op, sizeof(op), 0);
        send(sock, (char*)&b, sizeof(b), 0);
    } else if (mode == 2) {
        int func;
        double deg;
        cout << "1. sin  2. cos  3. tan\nChoose function (1-3): ";
        cin >> func;
        cout << "Enter angle in degrees (e.g., 30): ";
        cin >> deg;
        send(sock, (char*)&func, sizeof(func), 0);
        send(sock, (char*)&deg, sizeof(deg), 0);
    }

    double result;
    recv(sock, (char*)&result, sizeof(result), 0); // Receive computed result
    cout << "Result from Server: " << result << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}
