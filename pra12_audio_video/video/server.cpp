#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s, c;
    char msg[1024];

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    listen(s, 1);

    cout << "Waiting for client...";

    c = accept(s, NULL, NULL);

    ofstream file("received_video.mp4", ios::binary);

    int n;

    while((n = recv(c, msg, sizeof(msg), 0)) > 0)
    {
        file.write(msg, n);
    }

    file.close();

    cout << "\nvideo received successfully!";

    closesocket(c);
    closesocket(s);

    WSACleanup();

    return 0;
}