#pragma once
#include <iostream>
#include <string>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsPerson.h"
class clsUpdateUsersScreen:protected clsScreen
{
    static void _ReadUserInfo(clsUser& User) {

        cout << "\nClient Card:";
        cout << "\n___________________";

        cout << "\nFirstName   : ";
        User.FirstName = clsInputValidate::ReadString();
        cout << "\nLastName    : ";
        User.LastName = clsInputValidate::ReadString();
        cout << "\nEmail       : ";
        User.Email = clsInputValidate::ReadString();
        cout << "\nPhone       : ";
        User.Phone = clsInputValidate::ReadString();
        cout << "\nPassword    : ";
        User.Password = clsInputValidate::ReadString();
        cout << "\nPermissions   : ";
        User.Permissions = _ReadPermissionsToSet();
        cout << "\n___________________\n";
    }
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
        return Permissions;
    }
public:
    static  void ShowUpdateUserScreen() {
        _DrawScreenHeader("\tUpdate User Screen ");
        cout << "\nEnter User Name : ";
        string Username = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(Username)) {
            cout << "\nUser Is Already Is Not found , Choose another one again: ";
            string Username = clsInputValidate::ReadString();
        }
        clsUser User = clsUser::Find(Username);
        _PrintUser(User);

        _ReadUserInfo(User);
        clsUser::enSaveResults SaveResult = User.Save();


        cout << "\nDo You Want To Delete This User? (y/n): ";
        switch (SaveResult) {
        case   clsUser::enSaveResults::svSucceeded: {
            cout << "\nUser Update Successfully :-)\n";
            _PrintUser(User);
            break;
        }
        case  clsUser::enSaveResults::svFaildEmptyObject: {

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

