#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
class clsTransferLogScreen :protected clsScreen
{
private:
    static void PrintTransferLogRecordLine(clsBankClient::stTranferlog clientTransfer)
    {
        cout << "\033[0;97m" << setw(8) << left << "" << "| "
            << setw(30) << left << clientTransfer.Date;
        cout << "| " << setw(12) << left << clientTransfer.S_AccountNumber;
        cout << "| " << setw(12) << left << clientTransfer.D_AccountNumber;
        cout << "| " << setw(12) << left << clientTransfer.Amount;
        cout << "| " << setw(12) << left << clientTransfer.S_AccountBalance;
        cout << "| " << setw(12) << left << clientTransfer.D_AccountBalance;
        cout << "| " << setw(10) << left << clientTransfer.UserNmae << "\033[0m";
    }
public:
    static void ShowTransferLogScreen() {
        vector <clsBankClient::stTranferlog> vClients = clsBankClient::GetTransferLogList();
        string Title = "\033[1;34m\tTransfer Log List Screen\033[0m"; // أزرق داكن
        string SubTitle = "\033[1;32m\t  (" + to_string(vClients.size()) + ")\033[0m"; // أخضر

        _DrawScreenHeader(Title, SubTitle);

        cout << "\033[0;37m" << setw(8) << left << ""
            << "\n\t_______________________________________________________";
        cout << "________________________________________________________\033[0m\n" << endl;

        cout << "\033[1;97m" << setw(8) << left << "" << "| " << left << setw(30) << "Date/Time";
        cout << "| " << left << setw(12) << "s.Acct";
        cout << "| " << left << setw(12) << "d.Acct";
        cout << "| " << left << setw(12) << "Amount";
        cout << "| " << left << setw(12) << "s.Balance";
        cout << "| " << left << setw(12) << "d.Balance";
        cout << "| " << left << setw(10) << "User\033[0m\n";

        cout << "\033[0;37m" << setw(8) << left << ""
            << "\n\t_______________________________________________________";
        cout << "________________________________________________________\033[0m\n" << endl;

        if (vClients.size() == 0)
            cout << "\033[1;31m\t\t\t\tNo Clients Available In the System!\033[0m";
        else
            for (clsBankClient::stTranferlog& ClientTransfer : vClients)
            {
                PrintTransferLogRecordLine(ClientTransfer);
                cout << endl;
            }

        cout << "\033[0;37m" << setw(8) << left << ""
            << "\n\t_______________________________________________________";
        cout << "________________________________________________________\033[0m\n" << endl;
    }
};
