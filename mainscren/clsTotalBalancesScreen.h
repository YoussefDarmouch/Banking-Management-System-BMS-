#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:
    static void _PrintClientRecordTotalBalance(clsBankClient Client)
    {
        cout << setw(8) << left << "" << "| "
            << setw(30) << left << Client.AccountNumber()
            << "| " << setw(30) << left << Client.FullName()
            << "| " << setw(30) << left << Client.AccountBalance;
    }

public:
    static void ShowClientsTotalBalance()
    {
        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "\033[1;34m\tTotal Balance Screen\033[0m"; 
        string SubTitle = "\033[1;32m\t\t  (" + to_string(vClients.size()) + ")\033[0m"; 

        _DrawScreenHeader(Title, SubTitle);

        double TotalBalance = clsBankClient::GetTotalBalnce();

        
        cout << "\033[0;37m" << setw(8) << left << ""
            << "\n\t_____________________________________________________________________________\033[0m\n" << endl;

       
        cout << "\033[1;97m" << setw(8) << left << "" << "| "
            << setw(30) << left << "Account Number"
            << "| " << setw(30) << left << "Client Name"
            << "| " << setw(30) << left << "Balance\033[0m\n";

        cout << "\033[0;37m" << setw(8) << left << ""
            << "\n\t_____________________________________________________________________________\033[0m\n" << endl;

        if (vClients.size() == 0)
        {
            cout << "\033[1;31m\t\t\t\tNo Clients Available In the System!\033[0m" << endl;
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                _PrintClientRecordTotalBalance(Client);
                cout << endl;
            }
        }

        cout << "\033[0;37m" << setw(8) << left << ""
            << "\n\t_____________________________________________________________________________\033[0m\n" << endl;

        cout << "\033[1;32m\t\t\t\t\t Total Balance : " << TotalBalance << "\033[0m" << endl;
        cout << "\033[1;32m\t\t\t\t\t(" << clsUtil::NumberToText(TotalBalance) << ")\033[0m" << endl;
    }
};
