#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsString.h"
#include "clsDate.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"
#include <iomanip>
using namespace std;

class clsClientListScreen : protected clsScreen
{
private:
    static void PrintClientRecordLine(clsBankClient Client)
    {
        cout << setw(8) << left << ""
            << "| \033[1;97m" << setw(15) << left << Client.AccountNumber() << "\033[0m"; // White
        cout << "| \033[1;97m" << setw(20) << left << Client.FullName() << "\033[0m";        // White
        cout << "| \033[1;97m" << setw(12) << left << Client.Phone << "\033[0m";            // White
        cout << "| \033[1;97m" << setw(20) << left << Client.Email << "\033[0m";            // White
        cout << "| \033[1;97m" << setw(10) << left << Client.PinCode << "\033[0m";          // White
        cout << "| \033[1;92m" << setw(12) << left << Client.AccountBalance << "\033[0m";   // Green (Balance)
    }

public:
    static void ShowClientsList()
    {
        if (!CheckAccessRight(clsUser::enPermissions::pListClients))
            return;

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "\t Client List Screen ";
        string SubTitle = "\t  (" + to_string(vClients.size()) + ")";
        _DrawScreenHeader("\033[1;36m" + Title + "\033[0m", SubTitle); // Cyan title

        cout << setw(8) << left << ""
            << "\n\t\033[0;37m_______________________________________________________";
        cout << "_________________________________________\033[0m\n" << endl;

        // Header row
        cout << setw(8) << left << ""
            << "| \033[1;93m" << setw(15) << "Account Number"
            << "| " << setw(20) << "Client Name"
            << "| " << setw(12) << "Phone"
            << "| " << setw(20) << "Email"
            << "| " << setw(10) << "Pin Code"
            << "| " << setw(12) << "Balance\033[0m";

        cout << setw(8) << left << ""
            << "\n\t\033[0;37m_______________________________________________________";
        cout << "_________________________________________\033[0m\n" << endl;

        if (vClients.size() == 0)
        {
            cout << "\t\t\033[1;31mNo Clients Available In the System!\033[0m\n"; // Red warning
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                PrintClientRecordLine(Client);
                cout << endl;
            }
        }

        cout << setw(8) << left << ""
            << "\n\t\033[0;37m_______________________________________________________";
        cout << "_________________________________________\033[0m\n" << endl;
    }
};
