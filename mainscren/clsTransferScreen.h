#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
class clsTransferScreen :protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\033[1;32m\nClient Card:\033[0m"; // أخضر داكن
        cout << "\n\033[0;37m___________________\033[0m"; // رمادي
        cout << "\nFull Name   : \033[0;97m" << Client.FullName() << "\033[0m";
        cout << "\nAcc. Number : \033[0;97m" << Client.AccountNumber() << "\033[0m";
        cout << "\nBalance     : \033[0;97m" << Client.AccountBalance << "\033[0m";
        cout << "\n\033[0;37m___________________\033[0m\n";
    }

    static string _ReadAccountNumber() {
        cout << "\033[1;34m\nRead Account Number: \033[0m"; // أزرق داكن
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\033[1;31m\nAccount Number is Not found, choose another one again.\033[0m" << endl; // أحمر
            AccountNumber = clsInputValidate::ReadString();
        }
        return AccountNumber;
    }

    static double _ReadAmount() {
        double Amount;
        cout << "\033[1;34m\nPlease enter Transfer amount: \033[0m"; // أزرق
        Amount = clsInputValidate::ReadDblNumber();
        return Amount;
    }

public:
    static void ShowTransferScreen() {
        _DrawScreenHeader("\033[1;34m\tTransfer Screen\033[0m"); // أزرق داكن

        string AccountNumber = _ReadAccountNumber();
        clsBankClient SourceClient = clsBankClient::Find(AccountNumber);
        _PrintClient(SourceClient);

        AccountNumber = _ReadAccountNumber();
        clsBankClient DestinationClient = clsBankClient::Find(AccountNumber);
        _PrintClient(DestinationClient);

        double Amount = _ReadAmount();

        cout << "\033[1;33m\nAre you sure you want to perform this transaction? (y/n): \033[0m"; // أصفر
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient))
            {
                cout << "\033[1;32m\nTransfer done Successfully!\033[0m\n"; // أخضر
                _PrintClient(SourceClient);
                _PrintClient(DestinationClient);
            }
            else {
                cout << "\033[1;31m\nTransfer Failed!\033[0m\n"; // أحمر
                cout << "\a";
            }
        }
    }
};
