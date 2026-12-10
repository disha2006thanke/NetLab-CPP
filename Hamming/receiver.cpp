#include<iostream>
#include<string>
#include<winsock2.h>
using namespace std;

int correct(string code)
{
    int b[8];

    for(int i=1; i<=7; i++)
        b[i] = code[i-1]-'0';

    int p1 = b[1]^b[3]^b[5]^b[7];
    int p2 = b[2]^b[3]^b[6]^b[7];
    int p4 = b[4]^b[5]^b[6]^b[7];

    int error = p1 + 2*p2 + 4*p4;

    if(error!=0)
    {
        cout << "Error at block position: " << error << endl;

        b[error] = b[error]^1;

        cout << "Error corrected\n";
    }
    else
        cout << "No error detected\n";

    cout << "Corrected code: ";

    for(int i=1; i<=7; i++)
        cout << b[i];

    cout << endl;

    return b[3]*8 + b[5]*4 + b[6]*2 + b[7];
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a = {};

    a.sin_family = AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = INADDR_ANY;

    if(bind(s, (sockaddr*)&a, sizeof(a))<0)
    {
        cout << "Bind failed";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char b[1024];

    cout << "Waiting for data...\n";

    int n = recvfrom(s, b, 1023, 0, NULL, NULL);

    if(n!=14)
    {
        cout << "Invalid data";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    b[n] = '\0';

    string code = b;

    cout << "Received code: " << code << endl;

    int high = correct(code.substr(0,7));
    int low = correct(code.substr(7,7));

    char ch = high*16 + low;

    cout << "Original character: " << ch << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}

//udp && !icmp && udp.port == 5000