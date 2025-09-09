#pragma once
#include <iostream>
#include <string>
#include"clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsPerson.h"

class clsDeleteUserScreen : protected clsScreen
{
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
 static  void ShowDeleteUserScreen() {
      _DrawScreenHeader("\tDelete User Screen ");
      cout << "\nEnter User Name : ";
      string Username = clsInputValidate::ReadString();
      while (!clsUser::IsUserExist(Username)) {
          cout << "\nUser Is Already Is Not found , Choose another one again: ";
          string Username = clsInputValidate::ReadString();
      }
      clsUser User = clsUser::Find(Username);
      cout << User.UserName;
      _PrintUser(User);
      cout << "\nDo You Want To Delete This User? (y/n): ";
      char choix;
      cin >> choix;

      if (choix == 'Y' || choix == 'y') {
          if (User.Delete())
          {
              cout << "\nUser Deleted Successfully :-)\n";
              _PrintUser(User);

          }
          else {
              cout << "\nUser Not Deleted  :-)\n";
          }
      }
      
  }
};

