#include <iostream>
#include <cmath>      // For sin, cos, tan
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5011); // Port 5011 for Exp 11
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);
    cout << "Calculator Server waiting on port 5011...\n";

    SOCKET client = accept(server, NULL, NULL);

    int mode;
    recv(client, (char*)&mode, sizeof(mode), 0); // Receive mode: 1=Arithmetic, 2=Trig

    double result = 0;

    if (mode == 1) {
        // --- PART A: ARITHMETIC CALCULATOR ---
        double a, b;
        char op;
        recv(client, (char*)&a, sizeof(a), 0);   // Receive first number
        recv(client, (char*)&op, sizeof(op), 0); // Receive operator (+, -, *, /)
        recv(client, (char*)&b, sizeof(b), 0);   // Receive second number

        if (op == '+') result = a + b;
        else if (op == '-') result = a - b;
        else if (op == '*') result = a * b;
        else if (op == '/' && b != 0) result = a / b;

        cout << "Computed: " << a << " " << op << " " << b << " = " << result << endl;
    } else if (mode == 2) {
        // --- PART B: TRIGONOMETRY CALCULATOR ---
        int func; // 1=sin, 2=cos, 3=tan
        double deg;
        recv(client, (char*)&func, sizeof(func), 0); // Receive trig function choice
        recv(client, (char*)&deg, sizeof(deg), 0);   // Receive angle in degrees

        double rad = deg * 3.14159265 / 180.0; // Convert degrees to radians
        if (func == 1) result = sin(rad);
        else if (func == 2) result = cos(rad);
        else if (func == 3) result = tan(rad);

        cout << "Computed Trig Result for " << deg << " deg = " << result << endl;
    }

    send(client, (char*)&result, sizeof(result), 0); // Send result back to client

    closesocket(client);
    closesocket(server);
    WSACleanup();
    return 0;
}
