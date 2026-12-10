#include<iostream>
#include<fstream>
#include<string>
#include<winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s;
    char buffer[1024];

    s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    int choice;
    string filename;

    do
    {
        cout << "\n===== UDP File Transfer =====\n";
        cout << "1. Script File\n";
        cout << "2. Text File\n";
        cout << "3. Audio File\n";
        cout << "4. Video File\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                filename = "sample.py";
                break;

            case 2:
                filename = "sample.txt";
                break;

            case 3:
                filename = "sample.mp3";
                break;

            case 4:
                filename = "sample.mp4";
                break;

            case 5:
                sendto(s, "EXIT", 4, 0,
                       (sockaddr*)&server, sizeof(server));
                continue;

            default:
                cout << "Invalid choice\n";
                continue;
        }

        ifstream file(filename, ios::binary);

        if(!file)
        {
            cout << "File not found\n";
            continue;
        }

        // Send filename
        sendto(s, filename.c_str(), filename.size(),
               0, (sockaddr*)&server, sizeof(server));

        Sleep(10);

        // Send file data
        while(file.read(buffer, sizeof(buffer))
              || file.gcount() > 0)
        {
            sendto(s, buffer, file.gcount(), 0,
                   (sockaddr*)&server, sizeof(server));

            Sleep(1);
        }

        // Indicate end of file
        sendto(s, "", 0, 0,
               (sockaddr*)&server, sizeof(server));

        file.close();

        cout << "File sent: " << filename << endl;

    }while(choice != 5);

    closesocket(s);
    WSACleanup();

    return 0;
}