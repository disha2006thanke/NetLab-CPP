#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s, c;
    int choice;
    float angle, result;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    listen(s, 1);

    cout << "Waiting for client...";

    c = accept(s, NULL, NULL);

    recv(c, (char*)&choice, sizeof(choice), 0);
    recv(c, (char*)&angle, sizeof(angle), 0);

    float rad = angle * 3.14159 / 180;

    switch(choice)
    {
        case 1:
            result = sin(rad);
            break;

        case 2:
            result = cos(rad);
            break;

        case 3:
            result = tan(rad);
            break;

        default:
            result = 0;
    }

    send(c, (char*)&result, sizeof(result), 0);

    cout << "\nResult = " << result;

    closesocket(c);
    closesocket(s);

    WSACleanup();

    return 0;
}