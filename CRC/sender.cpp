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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    string data, key = "1001";

    cout << "Enter binary data: ";
    cin >> data;

    string temp = data + "000";
    string rem = crc(temp, key);
    string code = data + rem;

    cout << "CRC: " << rem << endl;
    cout << "Codeword: " << code << endl;

    sendto(s, code.c_str(), code.size(), 0,
           (sockaddr*)&a, sizeof(a));

    cout << "Data sent successfully";

    closesocket(s);
    WSACleanup();

    return 0;
}