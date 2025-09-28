#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"
#include "clsScreen.h"

class clsDeleteClientScreen :protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\n\033[1;36mClient Card:\033[0m"; // Cyan
        cout << "\n\033[0;37m___________________\033[0m"; // Grey
        cout << "\n\033[1;97mFirstName   :\033[0m " << Client.FirstName;
        cout << "\n\033[1;97mLastName    :\033[0m " << Client.LastName;
        cout << "\n\033[1;97mFull Name   :\033[0m " << Client.FullName();
        cout << "\n\033[1;97mEmail       :\033[0m " << Client.Email;
        cout << "\n\033[1;97mPhone       :\033[0m " << Client.Phone;
        cout << "\n\033[1;97mAcc. Number :\033[0m " << Client.AccountNumber();
        cout << "\n\033[1;97mPassword    :\033[0m " << Client.PinCode;
        cout << "\n\033[1;97mBalance     :\033[0m " << Client.AccountBalance;
        cout << "\n\033[0;37m___________________\033[0m\n";
    }

public:
    static void ShowDeleteClientScreen() {
        if (!CheckAccessRight(clsUser::enPermissions::pDeleteClient))
            return;

        _DrawScreenHeader("\033[1;36m\tDelete Client Screen\033[0m"); // Cyan title

        cout << "\n\033[1;97mRead Account Number : \033[0m";
        string AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\n\033[1;31mAccount Number is Not found, choose another one again.\033[0m\n"; // Red warning
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\n\033[1;93mDo You Want To Delete This Account? (y/n) :\033[0m"; // Yellow question
        char choix = 'n';
        cin >> choix;

        if (choix == 'Y' || choix == 'y')
        {
            if (Client.Delete())
            {
                cout << "\n\033[1;92mAccount Deleted Successfully :-)\033[0m\n"; // Green success
                _PrintClient(Client);
            }
            else
            {
                cout << "\n\033[1;31mAccount Not Deleted :-(\033[0m\n"; // Red fail
            }
        }
    }
};
