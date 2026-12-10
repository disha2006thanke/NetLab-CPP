#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    float a, b, result;
    char op;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    cout << "Enter two numbers: ";
    cin >> a >> b;

    cout << "Enter operator (+,-,*,/): ";
    cin >> op;

    send(s, (char*)&a, sizeof(a), 0);
    send(s, (char*)&b, sizeof(b), 0);
    send(s, &op, sizeof(op), 0);

    recv(s, (char*)&result, sizeof(result), 0);

    cout << "\nResult = " << result;

    closesocket(s);

    WSACleanup();

    return 0;
}