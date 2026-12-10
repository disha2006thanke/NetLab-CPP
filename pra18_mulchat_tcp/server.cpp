#include<iostream>
#include<string>
#include<thread>
#include<atomic>
#include<winsock2.h>
using namespace std;

atomic<bool> running(true);

void receiveMsg(SOCKET s)
{
    char b[1024];
    int n;

    while((n = recv(s, b, 1023, 0)) > 0)
    {
        b[n] = '\0';
        cout << "\nClient: " << b << endl;
    }

    running = false;
    cout << "\nChat closed\n";
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in a = {};

    a.sin_family = AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = INADDR_ANY;

    int opt = 1;

    setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
               (char*)&opt, sizeof(opt));

    if(bind(s, (sockaddr*)&a, sizeof(a)) < 0)
        return 1;

    listen(s, 1);

    cout << "Waiting for client\n";

    SOCKET c = accept(s, NULL, NULL);

    if(c == INVALID_SOCKET)
        return 1;

    cout << "Client connected\n";
    cout << "Type msg or exit\n";

    thread t(receiveMsg, c);

    string msg;

    while(running && getline(cin, msg))
    {
        if(msg == "exit" || !running)
            break;

        if(send(c, msg.c_str(), msg.size(), 0) < 0)
            break;
    }

    shutdown(c, SD_BOTH);

    t.join();

    closesocket(c);
    closesocket(s);

    WSACleanup();

    cout << "Server closed\n";

    return 0;
}