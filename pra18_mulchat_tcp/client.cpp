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
        cout << "\nServer: " << b << endl;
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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(s, (sockaddr*)&a, sizeof(a)) < 0)
        return 1;

    cout << "Connected to server\n";
    cout << "Type msg or exit\n";

    thread t(receiveMsg, s);

    string msg;

    while(running && getline(cin, msg))
    {
        if(msg == "exit" || !running)
            break;

        if(send(s, msg.c_str(), msg.size(), 0) < 0)
            break;
    }

    shutdown(s, SD_BOTH);

    t.join();

    closesocket(s);

    WSACleanup();

    cout << "Client closed\n";

    return 0;
}