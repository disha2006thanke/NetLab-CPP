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

    while(running)
    {
        int n = recvfrom(s,b,1023,0,NULL,NULL);

        if(n <= 0)
            continue;

        b[n] = '\0';

        if(string(b) == "exit")
        {
            running = false;
            cout << "\nChat closed";
            break;
        }

        cout << "\nClient: " << b << endl;
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int myport = 5000;
    int friendport = 5001;

    SOCKET s = socket(AF_INET,SOCK_DGRAM,0);

    sockaddr_in a = {}, b = {};

    a.sin_family = AF_INET;
    a.sin_port = htons(myport);
    a.sin_addr.s_addr = INADDR_ANY;

    if(bind(s,(sockaddr*)&a,sizeof(a)) < 0)
    {
        cout << "Bind failed";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    b.sin_family = AF_INET;
    b.sin_port = htons(friendport);
    b.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD tv = 1000;

    setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,
               (char*)&tv,sizeof(tv));

    cout << "UDP Server started\n";
    cout << "Type msg or exit\n";

    thread t(receiveMsg,s);

    string msg;

    while(running && getline(cin,msg))
    {
        if(!running)
            break;

        sendto(s,msg.c_str(),msg.size(),0,
               (sockaddr*)&b,sizeof(b));

        if(msg == "exit")
            break;
    }

    running = false;

    t.join();

    closesocket(s);
    WSACleanup();

    cout << "\nChat ended";

    return 0;
}