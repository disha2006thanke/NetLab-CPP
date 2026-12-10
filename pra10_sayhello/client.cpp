#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    char msg[100] = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    send(s, "Hello server", 13, 0);

    cout << "Message sent to server";

    int n = recv(s, msg, sizeof(msg)-1, 0);

    if(n > 0)
    {
        msg[n] = '\0';
        cout << "\nServer: " << msg;
    }

    closesocket(s);

    WSACleanup();

    return 0;
}




//
//.\server.exe
//g++ client.cpp -o client.exe -lws2_32
