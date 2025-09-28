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
public:
 static  void ShowDeleteUserScreen() {
      _DrawScreenHeader("\tDelete User Screen ");
      cout << "\033[1;33m\nEnter User Name : \033[0m" << endl;
      string Username = clsInputValidate::ReadString();
      while (!clsUser::IsUserExist(Username)) {
          cout << "\033[0;31m";
          cout << "\nUser Is Already Is Not found , Choose another one again: ";
          string Username = clsInputValidate::ReadString();
      }
      clsUser User = clsUser::Find(Username);
      
      _PrintUser(User);
      cout << "\033[0;33m";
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

