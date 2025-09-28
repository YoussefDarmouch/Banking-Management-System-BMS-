#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen :protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\033[1;32m\nClient Card:\033[0m"; // أخضر داكن
        cout << "\n\033[0;37m___________________\033[0m"; // رمادي
        cout << "\nFirstName   : \033[0;97m" << Client.FirstName << "\033[0m";
        cout << "\nLastName    : \033[0;97m" << Client.LastName << "\033[0m";
        cout << "\nFull Name   : \033[0;97m" << Client.FullName() << "\033[0m";
        cout << "\nEmail       : \033[0;97m" << Client.Email << "\033[0m";
        cout << "\nPhone       : \033[0;97m" << Client.Phone << "\033[0m";
        cout << "\nAcc. Number : \033[0;97m" << Client.AccountNumber() << "\033[0m";
        cout << "\nPassword    : \033[0;97m" << Client.PinCode << "\033[0m";
        cout << "\nBalance     : \033[0;97m" << Client.AccountBalance << "\033[0m";
        cout << "\n\033[0;37m___________________\033[0m\n";
    }

    static string _ReadAccountNumber() {
        cout << "\033[1;34m\nRead Account Number: \033[0m"; // أزرق داكن
        string AccountNumber = clsInputValidate::ReadString();
        return AccountNumber;
    }

public:
    static void ShowWithdrawScreen() {
        _DrawScreenHeader("\033[1;34m\tWithdraw Screen\033[0m"); // أزرق داكن

        string AccountNumber = _ReadAccountNumber();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\033[1;31m\nAccount Number is Not found, choose another one again.\033[0m" << endl; // أحمر
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount;
        cout << "\033[1;34m\nPlease enter Withdraw amount: \033[0m"; // أزرق
        Amount = clsInputValidate::ReadDblNumber();

        while (Amount > Client.AccountBalance) {
            cout << "\033[1;31m\nAmount Not Valid, Enter again: \033[0m" << endl; // أحمر
            Amount = clsInputValidate::ReadDblNumber();
        }

        cout << "\033[1;33m\nAre you sure you want to perform this transaction? (y/n): \033[0m"; // أصفر
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client.Withdraw(Amount))
            {
                cout << "\033[1;32m\nAmount Withdrawn Successfully!\033[0m"; // أخضر
                cout << "\nNew Balance Is: " << Client.AccountBalance << endl;
            }
            else {
                cout << "\033[1;31m\nCannot withdraw, Insufficient Balance!\033[0m" << endl; // أحمر
                cout << "Amount to withdraw: " << Amount << endl;
                cout << "Your Balance is: " << Client.AccountBalance << endl;
            }
        }
    }
};
