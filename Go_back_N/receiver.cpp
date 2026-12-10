#include<iostream>
#include<winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a = {}, b = {};

    a.sin_family = AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = INADDR_ANY;

    if(bind(s, (sockaddr*)&a, sizeof(a)) < 0)
    {
        cout << "Bind failed";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int frame, len = sizeof(b);
    int expected = 0;

    bool lost = false;

    cout << "Waiting for frames...\n";

    while(expected < 5)
    {
        if(recvfrom(s, (char*)&frame, sizeof(frame),
                   0, (sockaddr*)&b, &len) != sizeof(frame))
            continue;

        // Simulate frame loss
        if(frame == 2 && !lost)
        {
            cout << "Frame 2 lost\n";
            lost = true;
            continue;
        }

        if(frame == expected)
        {
            cout << "Frame " << frame << " received\n";

            sendto(s, (char*)&frame, sizeof(frame),
                   0, (sockaddr*)&b, len);

            cout << "ACK " << frame << " sent\n";

            expected++;
        }
        else
        {
            cout << "Frame " << frame << " discarded\n";
        }
    }

    cout << "All frames received successfully";

    closesocket(s);
    WSACleanup();

    return 0;
}

//udp && !icmp && udp.port == 5000