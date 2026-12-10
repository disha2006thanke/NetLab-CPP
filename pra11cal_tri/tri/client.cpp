#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    int choice;
    float angle, result;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    cout << "1. Sin" << endl;
    cout << "2. Cos" << endl;
    cout << "3. Tan" << endl;

    cout << "Enter choice: ";
    cin >> choice;

    cout << "Enter angle: ";
    cin >> angle;

    send(s, (char*)&choice, sizeof(choice), 0);
    send(s, (char*)&angle, sizeof(angle), 0);

    recv(s, (char*)&result, sizeof(result), 0);

    cout << "\nResult = " << result;

    closesocket(s);

    WSACleanup();

    return 0;
}