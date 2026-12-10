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

    int ack, frame;
    bool received[5] = {};

    DWORD tv = 1000;

    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&tv, sizeof(tv));

    // Send all frames in window
    for(int i=0; i<5; i++)
    {
        frame = i;

        sendto(s, (char*)&frame, sizeof(frame),
               0, (sockaddr*)&a, sizeof(a));

        cout << "Frame " << frame << " sent\n";
    }

    while(true)
    {
        // Receive acknowledgements
        while(recvfrom(s, (char*)&ack, sizeof(ack),
                       0, NULL, NULL) == sizeof(ack))
        {
            if(ack >= 0 && ack < 5)
            {
                received[ack] = true;
                cout << "ACK " << ack << " received\n";
            }
        }

        bool complete = true;

        // Resend only missing frames
        for(int i=0; i<5; i++)
        {
            if(!received[i])
            {
                complete = false;
                frame = i;

                cout << "Resending frame " << i << endl;

                sendto(s, (char*)&frame, sizeof(frame),
                       0, (sockaddr*)&a, sizeof(a));
            }
        }

        if(complete)
            break;
    }

    cout << "All frames sent successfully";

    closesocket(s);
    WSACleanup();

    return 0;
}