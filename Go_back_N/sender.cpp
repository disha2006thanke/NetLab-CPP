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

    int frame, ack, base = 0;

    while(base < 5)
    {
        // Send frames
        for(int i=base; i<5; i++)
        {
            frame = i;

            sendto(s, (char*)&frame, sizeof(frame),
                   0, (sockaddr*)&a, sizeof(a));

            cout << "Frame " << frame << " sent\n";
        }

        // Receive ACKs
        while(base < 5)
        {
            int n = recvfrom(s, (char*)&ack,
                    sizeof(ack), 0, NULL, NULL);

            if(n != sizeof(ack))
                break;

            if(ack >= base && ack < 5)
            {
                cout << "ACK " << ack << " received\n";
                base = ack + 1;
            }
        }

        if(base < 5)
            cout << "Timeout! Resending from frame "
                 << base << endl;
    }

    cout << "All frames sent successfully";

    closesocket(s);
    WSACleanup();

    return 0;
}