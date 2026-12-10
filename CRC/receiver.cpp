#include<iostream>
#include<string>
#include<winsock2.h>
using namespace std;

string crc(string data, string key)
{
    for(int i=0; i<=int(data.size())-int(key.size()); i++)
    {
        if(data[i]=='1')
        {
            for(int j=0; j<key.size(); j++)
            {
                data[i+j] = (data[i+j]==key[j])?'0':'1';
            }
        }
    }

    return data.substr(data.size()-key.size()+1);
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

    if(bind(s, (sockaddr*)&a, sizeof(a)) < 0)
    {
        cout << "Bind failed";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char b[1024];

    cout << "Waiting for data...\n";

    int n = recvfrom(s, b, 1023, 0, NULL, NULL);

    if(n < 4)
    {
        closesocket(s);
        WSACleanup();
        return 1;
    }

    b[n] = '\0';

    string data = b;
    string key = "1001";

    cout << "Received codeword: " << data << endl;

    string rem = crc(data, key);

    cout << "Remainder: " << rem << endl;

    if(rem == "000")
        cout << "No error detected";
    else
        cout << "Error detected";

    closesocket(s);
    WSACleanup();

    return 0;
}

//udp && !icmp && udp.port == 5000