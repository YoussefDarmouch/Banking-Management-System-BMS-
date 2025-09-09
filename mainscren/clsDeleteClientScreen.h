#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"
#include "clsScreen.h"
class clsDeleteClientScreen:protected clsScreen
{
private :
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }
public:
   static void ShowDeleteClientScreen() {
       if (!CheckAccessRight(clsUser::enPermissions::pDeleteClient))
       {
           return;
       }
       _DrawScreenHeader("\tDelete Client Screen ");
        cout << "\nRead Account Number : ";
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\nAccount Number is Not found , choose another one again ." << endl;
            AccountNumber = clsInputValidate::ReadString();

        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\n Do You Want To Delete This Account? (y/n) :";
        char choix = 'n';
        cin >> choix;
        if (choix == 'Y' || choix == 'y')
        {
            if (Client.Delete())
            {
                cout << "\nAccount Deleted Successfully :-)\n";
                _PrintClient(Client);

            }
            else
            {
                cout << "\nAccount Not Deleted  :-)\n";
            }
        }

    }

};

