#pragma once
#include <iostream>
#include <string>

#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsPerson.h"

class clsAddNewClientScreen :protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client) {

        cout << "\n\033[1;36mClient Card:\033[0m"; // Cyan
        cout << "\n\033[0;37m___________________\033[0m"; // Grey

        Client.AccountNumber(); // just to call the getter, not needed

        cout << "\n\033[1;97mFirstName   : \033[0m";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\n\033[1;97mLastName    : \033[0m";
        Client.LastName = clsInputValidate::ReadString();

        cout << "\n\033[1;97mEmail       : \033[0m";
        Client.Email = clsInputValidate::ReadString();

        cout << "\n\033[1;97mPhone       : \033[0m";
        Client.Phone = clsInputValidate::ReadString();

        cout << "\n\033[1;97mPassword    : \033[0m";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "\n\033[1;97mBalance     : \033[0m";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();

        cout << "\n\033[0;37m___________________\033[0m\n";
    }

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\n\033[1;36mClient Card:\033[0m"; // Cyan
        cout << "\n\033[0;37m___________________\033[0m";
        cout << "\n\033[1;97mFirstName   : \033[0m" << Client.FirstName;
        cout << "\n\033[1;97mLastName    : \033[0m" << Client.LastName;
        cout << "\n\033[1;97mFull Name   : \033[0m" << Client.FullName();
        cout << "\n\033[1;97mEmail       : \033[0m" << Client.Email;
        cout << "\n\033[1;97mPhone       : \033[0m" << Client.Phone;
        cout << "\n\033[1;97mAcc. Number : \033[0m" << Client.AccountNumber();
        cout << "\n\033[1;97mPassword    : \033[0m" << Client.PinCode;
        cout << "\n\033[1;97mBalance     : \033[0m" << Client.AccountBalance;
        cout << "\n\033[0;37m___________________\033[0m\n";
    }

public:
    static void AddClient() {
        if (!CheckAccessRight(clsUser::enPermissions::pAddNewClient))
            return;

        _DrawScreenHeader("\033[1;36m\t Add New Client Screen \033[0m"); // Cyan header

        cout << "\n\033[1;97mRead Account Number : \033[0m";
        string AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\n\033[1;31mAccount Number Is Already Used, choose another one:\033[0m "; // Red warning
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient newClinet = clsBankClient::GetAddClinet(AccountNumber);

        _ReadClientInfo(newClinet);

        clsBankClient::enSaveResult SaveResult = newClinet.Save();

        switch (SaveResult) {
        case clsBankClient::enSaveResult::svSucceeded:
            cout << "\n\033[1;92mAccount Added Successfully :-)\033[0m\n"; // Green success
            _PrintClient(newClinet);
            break;

        case clsBankClient::enSaveResult::svFaildEmptyObject:
            cout << "\n\033[1;31mError: account was not saved because it's Empty\033[0m\n";
            break;

        case clsBankClient::enSaveResult::svFaildAccountNumberExist:
            cout << "\n\033[1;31mError: account was not saved because Account Number already exists\033[0m\n";
            break;
        }
    }
};
