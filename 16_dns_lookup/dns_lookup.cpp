#include <iostream>
#include <winsock2.h> // Provides gethostbyname() and gethostbyaddr()
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Winsock for DNS queries

    int choice;
    cout << "1. URL to IP Address\n";
    cout << "2. IP Address to URL\n";
    cout << "Enter choice (1 or 2): ";
    cin >> choice;

    if (choice == 1) {
        // --- FORWARD DNS LOOKUP (Domain Name -> IP) ---
        char url[100];
        cout << "Enter domain name (e.g., www.google.com): ";
        cin >> url;

        hostent* host = gethostbyname(url); // Query DNS server for hostname
        if (host == NULL) {
            cout << "DNS Lookup failed! Check internet connection or URL.\n";
        } else {
            in_addr addr;
            addr.s_addr = *(u_long*)host->h_addr_list[0]; // Extract first IPv4 address
            cout << "Official Name: " << host->h_name << endl;
            cout << "IP Address   : " << inet_ntoa(addr) << endl; // Convert binary IP to string
        }
    } else if (choice == 2) {
        // --- REVERSE DNS LOOKUP (IP -> Domain Name) ---
        char ip[50];
        cout << "Enter IP address (e.g., 8.8.8.8): ";
        cin >> ip;

        unsigned long rawIP = inet_addr(ip); // Convert IP string to 32-bit binary
        hostent* host = gethostbyaddr((char*)&rawIP, sizeof(rawIP), AF_INET); // Reverse DNS query

        if (host == NULL) {
            cout << "Reverse DNS Lookup failed! No PTR record found.\n";
        } else {
            cout << "Domain Name (URL): " << host->h_name << endl;
        }
    } else {
        cout << "Invalid choice!\n";
    }

    WSACleanup();
    return 0;
}
