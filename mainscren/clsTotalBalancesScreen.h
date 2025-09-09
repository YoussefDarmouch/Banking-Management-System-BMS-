#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
class clsTotalBalancesScreen :protected clsScreen
{
private:
    static void _PrintClientRecordTotalBalance(clsBankClient Client)
    {
        cout << setw(8) << left << "" << "| " << setw(30) << left << Client.AccountNumber();
        cout << "| " << setw(30) << left << Client.FullName();
        cout << "| " << setw(30) << left << Client.AccountBalance;
    }
public:
   static  void ShowClientsTotalBalance() {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "\t\Total Balance Screen";
        string SubTitle = "\t\t  (" + to_string(vClients.size()) + ")";

        _DrawScreenHeader(Title,SubTitle);
      
        double TotalBalance = clsBankClient::GetTotalBalnce();
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;
       
        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsBankClient Client : vClients)
            {

                _PrintClientRecordTotalBalance(Client);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << "\t\t\t\t\t Total Balance : " << TotalBalance << endl;
        cout << "\t\t\t\t\t(" << clsUtil::NumberToText(TotalBalance) << ")" << endl;
    }
};

