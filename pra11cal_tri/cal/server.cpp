#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s, c;
    float a, b, result;
    char op;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    listen(s, 1);

    cout << "Waiting for client...";

    c = accept(s, NULL, NULL);

    recv(c, (char*)&a, sizeof(a), 0);
    recv(c, (char*)&b, sizeof(b), 0);
    recv(c, &op, sizeof(op), 0);

    switch(op)
    {
        case '+':
            result = a + b;
            break;

        case '-':
            result = a - b;
            break;

        case '*':
            result = a * b;
            break;

        case '/':
            if(b != 0)
                result = a / b;
            else
                result = 0;
            break;

        default:
            result = 0;
    }

    send(c, (char*)&result, sizeof(result), 0);

    cout << "\nResult: " << result;

    closesocket(c);
    closesocket(s);

    WSACleanup();

    return 0;
}