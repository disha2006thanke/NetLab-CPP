#include<iostream>
#include<string>
#include<winsock2.h>
using namespace std;

string hamming(int d)
{
    int b[8];

    b[3] = (d>>3)&1;
    b[5] = (d>>2)&1;
    b[6] = (d>>1)&1;
    b[7] = d&1;

    b[1] = b[3]^b[5]^b[7];
    b[2] = b[3]^b[6]^b[7];
    b[4] = b[5]^b[6]^b[7];

    string code = "";

    for(int i=1; i<=7; i++)
        code += char(b[i]+'0');

    return code;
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

    unsigned char ch;

    cout << "Enter character: ";
    cin >> ch;

    string code = hamming(ch>>4) + hamming(ch&15);

    cout << "Hamming code: " << code << endl;

    int pos;

    cout << "Enter error position (0 for no error): ";
    cin >> pos;

    if(pos>=1 && pos<=14)
        code[pos-1] = (code[pos-1]=='1')?'0':'1';

    cout << "Sending code: " << code << endl;

    sendto(s, code.c_str(), code.size(), 0,
           (sockaddr*)&a, sizeof(a));

    closesocket(s);
    WSACleanup();

    return 0;
}