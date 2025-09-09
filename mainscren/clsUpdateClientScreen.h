#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"
#include "clsScreen.h"
class clsUpdateClientScreen:protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client) {

        cout << "\nClient Card:";
        cout << "\n___________________";
        Client.AccountNumber();
        cout << "\nFirstName   : ";
        Client.FirstName = clsInputValidate::ReadString();
        cout << "\nLastName    : ";
        Client.LastName = clsInputValidate::ReadString();
        cout << "\nEmail       : ";
        Client.Email = clsInputValidate::ReadString();
        cout << "\nPhone       : ";
        Client.Phone = clsInputValidate::ReadString();
        cout << "\nPassword    : ";
        Client.PinCode = clsInputValidate::ReadString();
        cout << "\nBalance     : ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
        cout << "\n___________________\n";
    }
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
   static  void ShowUpdateClientScreen() {
       if (!CheckAccessRight(clsUser::enPermissions::pUpdateClients))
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
        _ReadClientInfo(Client);
        clsBankClient::enSaveResult SaveResult;
        SaveResult = Client.Save();
        switch (SaveResult) {
        case clsBankClient::enSaveResult::svSucceeded:
            cout << "\nAccount Updated Successfully :-)\n";
            _PrintClient(Client);

            break;
        case clsBankClient::enSaveResult::svFaildEmptyObject:
            cout << "\nError account was not saved because it's Empty";
            break;


        }
    }
};

