#include<iostream>
#include<string>
#include<winsock2.h>
#include<ws2tcpip.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    int ch;
    string input;
    struct hostent *host;

    do
    {
        cout << "\n1. URL to IP Address";
        cout << "\n2. IP Address to URL";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch(ch)
        {
            case 1:
            {
                cout << "Enter URL: ";
                cin >> input;

                host = gethostbyname(input.c_str());

                if(host != NULL)
                    cout << "IP Address: "
                         << inet_ntoa(*(struct in_addr*)
                            host->h_addr);
                else
                    cout << "Host not found";

                break;
            }

            case 2:
            {
                cout << "Enter IP Address: ";
                cin >> input;

                struct in_addr addr;

                if(inet_pton(AF_INET, input.c_str(), &addr) == 1)
                {
                    host = gethostbyaddr((char*)&addr,
                           sizeof(addr), AF_INET);

                    if(host != NULL)
                        cout << "URL: " << host->h_name;
                    else
                        cout << "URL not found";
                }
                else
                    cout << "Invalid IP Address";

                break;
            }

            case 3:
                cout << "Program Exited";
                break;

            default:
                cout << "Invalid choice";
        }

        cout << endl;

    }while(ch != 3);

    WSACleanup();

    return 0;
}