#include<iostream>
#include<fstream>
#include<cstdio>
using namespace std;

int main()
{
    unsigned char p[65536];

    ifstream file("packet2.bin", ios::binary);

    if(!file)
    {
        cout << "File not found";
        return 0;
    }

    file.read((char*)p, sizeof(p));
    int n = file.gcount();
    file.close();

    if(n < 14)
    {
        cout << "Invalid packet";
        return 0;
    }

    cout << "\n--- Ethernet Header ---\n";

    cout << "Destination MAC: ";
    for(int i = 0; i < 6; i++)
        printf("%02X ", p[i]);

    cout << "\nSource MAC: ";
    for(int i = 6; i < 12; i++)
        printf("%02X ", p[i]);

    int type = p[12]*256 + p[13];

    printf("\nEtherType: 0x%04X\n", type);

    if(type != 0x0800 || n < 34)
    {
        cout << "Not an IPv4 packet";
        return 0;
    }

    cout << "\n--- IP Header ---\n";

    int version = p[14] >> 4;
    int ihl = (p[14] & 15)*4;
    int protocol = p[23];

    cout << "Version: " << version << endl;
    cout << "Header Length: " << ihl << endl;
    cout << "TTL: " << (int)p[22] << endl;
    cout << "Protocol: " << protocol << endl;

    printf("Source IP: %d.%d.%d.%d\n",
           p[26], p[27], p[28], p[29]);

    printf("Destination IP: %d.%d.%d.%d\n",
           p[30], p[31], p[32], p[33]);

    int pos = 14 + ihl;

    if(ihl < 20 || n < pos + 4)
        return 0;

    if(protocol == 6 && n >= pos + 20)
    {
        cout << "\n--- TCP Header ---\n";

        cout << "Source Port: "
             << p[pos]*256 + p[pos+1] << endl;

        cout << "Destination Port: "
             << p[pos+2]*256 + p[pos+3] << endl;

        cout << "Header Length: "
             << (p[pos+12] >> 4)*4 << endl;
    }

    else if(protocol == 17 && n >= pos + 8)
    {
        cout << "\n--- UDP Header ---\n";

        cout << "Source Port: "
             << p[pos]*256 + p[pos+1] << endl;

        cout << "Destination Port: "
             << p[pos+2]*256 + p[pos+3] << endl;

        cout << "Length: "
             << p[pos+4]*256 + p[pos+5] << endl;

        cout << "Checksum: "
             << p[pos+6]*256 + p[pos+7] << endl;
    }

    else
        cout << "\nOther or incomplete Protocol";

    return 0;
}