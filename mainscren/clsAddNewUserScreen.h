#pragma once
#include <iostream>
#include <string>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsPerson.h"
class clsAddNewUserScreen : protected clsPerson
{ private:


    static void _ReadUserInfo(clsUser& User) {
        cout << "\033[1;36m\nClient Card:\033[0m";
        cout << "\033[0;90m\n___________________\033[0m";

        cout << "\033[1;33m\nFirstName   : \033[0m";
        User.FirstName = clsInputValidate::ReadString();

        cout << "\033[1;33m\nLastName    : \033[0m";
        User.LastName = clsInputValidate::ReadString();

        cout << "\033[1;33m\nEmail       : \033[0m";
        User.Email = clsInputValidate::ReadString();

        cout << "\033[1;33m\nPhone       : \033[0m";
        User.Phone = clsInputValidate::ReadString();

        cout << "\033[1;33m\nPassword    : \033[0m";
        User.Password = clsInputValidate::ReadString();

        cout << "\033[1;32m\nPermissions : \033[0m";
        User.Permissions = _ReadPermissionsToSet();

        cout << "\033[0;90m\n___________________\n\033[0m";
    }

  
    static void _PrintUser(clsUser User)
    {
        cout << "\033[1;36m\nClient Card:\033[0m";
        cout << "\033[0;90m\n___________________\033[0m";

        cout << "\033[1;33m\nFirstName   : \033[0m" << User.FirstName;
        cout << "\033[1;33m\nLastName    : \033[0m" << User.LastName;
        cout << "\033[1;33m\nFull Name   : \033[0m" << User.FullName();
        cout << "\033[1;33m\nEmail       : \033[0m" << User.Email;
        cout << "\033[1;33m\nPhone       : \033[0m" << User.Phone;
        cout << "\033[1;33m\nUser Name   : \033[0m" << User.UserName;
        cout << "\033[1;31m\nPassword    : \033[0m" << string(User.Password.length(), '*');
        cout << "\033[1;32m\nPermissions : \033[0m" << User.Permissions;

        cout << "\033[0;90m\n___________________\n\033[0m";
    }

    static int _ReadPermissionsToSet()
    {
        int Permissions = 0;
        char Answer = 'n';
        cout << "\nDo you want to give full access? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }
        cout << "\nDo you want to give access to : \n ";
        cout << "\nShow Client List? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pListClients;
        }
        cout << "\nAdd New Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }
        cout << "\nDelete Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }
        cout << "\nUpdate Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }
        cout << "\nFind Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }
        cout << "\nTransactions? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }
        cout << "\nManage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }
        cout << "\nRegister Users ? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pListRegisterUser;
        }
        return Permissions;
    }
public:
    static void ShowAddUser() {
        cout << "\nEnter User Name : ";
        string Username=clsInputValidate::ReadString();
        while (clsUser::IsUserExist(Username)) {
            cout << "\nUser Is Already Used, Choose another one: ";
            string Username = clsInputValidate::ReadString();
        }
        clsUser User = clsUser::GetAddNewUserObject(Username);
        _ReadUserInfo(User);
        clsUser::enSaveResults SaveReasult;
        SaveReasult = User.Save();
        switch (SaveReasult) {
        case   clsUser::enSaveResults::svSucceeded: {
            cout << "\nUser Add Successfully :-)\n";
            _PrintUser(User);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;
        }
        case clsUser::enSaveResults::svFaildUserExists:
        {
            cout << "\nError User was not saved because it's User Exist";
            break;
        }
        




        }
        

    }
};

