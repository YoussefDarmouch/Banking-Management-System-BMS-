#pragma once
#include <iostream>
#include <string>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsPerson.h"
class clsFindUserScreen:protected clsScreen
{
private:
    static void _PrintUser(clsUser User)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nAcc. Number : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";
    }
public:
    static void ShowFindUsersScreen() {
        _DrawScreenHeader("\tFind User Screen ");
        cout << "\nEnter User Name : ";
        string Username = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(Username)) {
            cout << "\nUser Is Already Is Not found , Choose another one again: ";
            string Username = clsInputValidate::ReadString();
        }
        clsUser User = clsUser::Find(Username);
        _PrintUser(User);
        if (User.IsEmpty())
        {
            cout << "\nUser Was Not Found :-)\n";

        }
        else {
            cout << "\nUser Found :-)\n";

        }
    }
};

