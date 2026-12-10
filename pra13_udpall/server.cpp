#include<iostream>
#include<fstream>
#include<string>
#include<winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    char buffer[1024];

    s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    int len = sizeof(client);
    int n;

    while(true)
    {
        cout << "\nWaiting for file..." << endl;

        // Receive filename
        n = recvfrom(s, buffer, sizeof(buffer),
                     0, (sockaddr*)&client, &len);

        if(n <= 0)
            break;

        string filename(buffer, n);

        if(filename == "EXIT")
            break;

        ofstream file("received_" + filename,
                      ios::binary);

        cout << "Receiving: " << filename << endl;

        // Receive file data
        while((n = recvfrom(s, buffer, sizeof(buffer),
              0, (sockaddr*)&client, &len)) > 0)
        {
            file.write(buffer, n);
        }

        file.close();

        if(n == 0 && file)
            cout << "File received successfully\n";
        else
            cout << "File receiving error\n";
    }

    closesocket(s);
    WSACleanup();

    return 0;
}