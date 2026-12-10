#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s, c;
    char msg[100] = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    listen(s, 1);

    cout << "Waiting for client";

    c = accept(s, NULL, NULL);

    int n = recv(c, msg, sizeof(msg)-1, 0);

    if(n > 0)
    {
        msg[n] = '\0';
        cout << "\nClient: " << msg;
    }

    send(c, "Hello client", 13, 0);

    closesocket(c);
    closesocket(s);

    WSACleanup();

    return 0;
}