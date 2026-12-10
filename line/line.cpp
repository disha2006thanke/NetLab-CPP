#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<cstdlib>
using namespace std;

void wave(string name, vector<int> v, string data)
{
    ofstream out("waveform.svg");

    int w = 150 + data.size()*60;
    double step = (double)data.size()*60/v.size();

    out << "<svg xmlns='http://www.w3.org/2000/svg'"
        << " width='" << w << "' height='250'>";

    out << "<rect width='100%' height='100%'"
        << " fill='white'/>";

    out << "<text x='20' y='30' font-size='22'>"
        << name << "</text>";

    // Voltage levels
    for(int l=1; l>=-1; l--)
    {
        int y = 130-l*40;

        out << "<text x='20' y='" << y+5 << "'>"
            << (l==1?"+V":l==0?"0":"-V")
            << "</text>";

        out << "<line x1='60' y1='" << y
            << "' x2='" << 60+data.size()*60
            << "' y2='" << y
            << "' stroke='lightgray'/>";
    }

    // Display binary bits
    for(int i=0; i<data.size(); i++)
    {
        int x = 60+i*60;

        out << "<text x='" << x+25
            << "' y='65'>" << data[i] << "</text>";

        out << "<line x1='" << x
            << "' y1='75' x2='" << x
            << "' y2='190' stroke='gray'"
            << " stroke-dasharray='4'/>";
    }

    // Draw waveform
    out << "<path d='M 60 " << 130-v[0]*40;

    for(int i=0; i<v.size(); i++)
    {
        out << " V " << 130-v[i]*40;
        out << " H " << 60+(i+1)*step;
    }

    out << "' fill='none' stroke='blue'"
        << " stroke-width='3'/>";

    out << "</svg>";
    out.close();

    cout << "Waveform generated successfully!\n";

    system("start \"\" \"waveform.svg\"");
}

int main()
{
    string data;
    int ch;

    cout << "Enter binary data: ";
    cin >> data;

    if(data.empty() ||
       data.find_first_not_of("01") != string::npos)
    {
        cout << "Invalid binary data";
        return 1;
    }

    do
    {
        cout << "\n--- LINE ENCODING MENU ---\n";
        cout << "1. Unipolar NRZ\n";
        cout << "2. Polar NRZ\n";
        cout << "3. NRZ Inverted\n";
        cout << "4. Bipolar AMI\n";
        cout << "5. Manchester\n";
        cout << "6. Differential Manchester\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        if(!cin)
            break;

        vector<int> v;

        int level = -1;
        int ami = 1;

        switch(ch)
        {
            case 1:
                for(char b:data)
                    v.push_back(b=='1'?1:0);

                wave("Unipolar NRZ",v,data);
                break;

            case 2:
                for(char b:data)
                    v.push_back(b=='1'?1:-1);

                wave("Polar NRZ",v,data);
                break;

            case 3:
                for(char b:data)
                {
                    if(b=='1')
                        level=-level;

                    v.push_back(level);
                }

                wave("NRZ Inverted",v,data);
                break;

            case 4:
                for(char b:data)
                {
                    if(b=='1')
                    {
                        v.push_back(ami);
                        ami=-ami;
                    }
                    else
                        v.push_back(0);
                }

                wave("Bipolar AMI",v,data);
                break;

            case 5:
                for(char b:data)
                {
                    if(b=='1')
                    {
                        v.push_back(-1);
                        v.push_back(1);
                    }
                    else
                    {
                        v.push_back(1);
                        v.push_back(-1);
                    }
                }

                wave("Manchester",v,data);
                break;

            case 6:
                for(char b:data)
                {
                    if(b=='0')
                        level=-level;

                    v.push_back(level);

                    level=-level;
                    v.push_back(level);
                }

                wave("Differential Manchester",v,data);
                break;

            case 7:
                cout << "Program terminated\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    }while(ch!=7);

    return 0;
}