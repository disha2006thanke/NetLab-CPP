#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    char msg[1024];

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    ifstream file("video.mp4", ios::binary);

    if(!file)
    {
        cout << "Audio file not found!";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    while(file.read(msg, sizeof(msg)) || file.gcount() > 0)
    {
        send(s, msg, (int)file.gcount(), 0);
        
    }
    
    file.close();

    shutdown(s, SD_SEND);

    cout << "video sent successfully!";

    closesocket(s);

    WSACleanup();

    return 0;
}