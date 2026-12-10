#include<iostream>
#include<winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a = {};

    a.sin_family = AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD tv = 1000;

    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&tv, sizeof(tv));

    int frame = 0, ack, count = 0;

    while(count < 5)
    {
        sendto(s, (char*)&frame, sizeof(frame),
               0, (sockaddr*)&a, sizeof(a));

        cout << "Frame " << frame << " sent\n";

        int n = recvfrom(s, (char*)&ack,
                sizeof(ack), 0, NULL, NULL);

        if(n == sizeof(ack) && ack == frame)
        {
            cout << "ACK " << ack << " received\n";

            frame = 1 - frame;
            count++;
        }
        else
        {
            cout << "Timeout! Resending frame "
                 << frame << endl;
        }
    }

    cout << "All frames sent successfully";

    closesocket(s);
    WSACleanup();

    return 0;
}