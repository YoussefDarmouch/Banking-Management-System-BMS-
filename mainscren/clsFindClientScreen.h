#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"
#include "clsScreen.h"
class clsFindClientScreen:clsScreen
{
private:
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
   static  void ShowFindClientScreen() {
       if (!CheckAccessRight(clsUser::enPermissions::pFindClient))
       {
          
                return;
               

       }
        _DrawScreenHeader("\tUpdate  Client Screen ");
        cout << "\nRead Account Number : ";
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\nAccount Number is Not found , choose another one again ." << endl;
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
        if (Client.IsEmpty())
        {
            cout << "\nClient Was Not Found :-)\n";
           
        }
        else {
            cout << "\nClient Found :-)\n";

        }


    }
};

