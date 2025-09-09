#pragma once
#include <iostream>
#include <string>

#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"
class clsAddNewClientScreen:protected clsScreen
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
    static  void AddClient() {
        if (!CheckAccessRight(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }

        _DrawScreenHeader("\t Add New Client Screen  ");
         
        cout << "\nRead Account Number : ";
        string AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber)) {
           cout << "\nAccount Number Is Already Used, Choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient newClinet = clsBankClient::GetAddClinet(AccountNumber);

        _ReadClientInfo(newClinet);

        clsBankClient::enSaveResult SaveResult;
        SaveResult = newClinet.Save();

        switch (SaveResult) {
        case clsBankClient::enSaveResult::svSucceeded:
            cout << "\nAccount Add Successfully :-)\n";
            _PrintClient(newClinet);
            break;
        case clsBankClient::enSaveResult::svFaildEmptyObject:
            cout << "\nError account was not saved because it's Empty";
            break;
        case clsBankClient::enSaveResult::svFaildAccountNumberExist:
            cout << "\nError account was not saved because it's Account Number Exist";
            break;


        }
    }
};
