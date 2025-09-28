#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsUser.h"
#include "clsDate.h"
#include "clsScreen.h"
#include <vector>
#include <iomanip>


class clsLoginRegister :protected clsScreen
{
private:
    static void _PrintUserRegister(clsUser::stLoginRegisterRecord UserRegister)
    {
        cout << setw(8) << left << "" << "| " << setw(35) << left << UserRegister._Data;
        cout << "| " << setw(20) << left << UserRegister._Username;
        cout << "| " << setw(20) << left << UserRegister._Password;
        cout << "| " << setw(20) << left << UserRegister._Permissions;
    }
public:
    static  void ShowRegisterUsersList()
    {
        if (!CheckAccessRight(clsUser::enPermissions::pListRegisterUser))
        {
            return;
        }

        vector <clsUser::stLoginRegisterRecord> vRegisterUsers = clsUser::GetRegisterUserList();
        string Title = "\t Register User List Screen ";
        string SubTitle = "\t  (" + to_string(vRegisterUsers.size()) + ")";
        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << ""
            << "\n\t_______________________________________________________"
            << "_____________________________________________\n" << endl;

        // العناوين (Headers)
        cout << setw(8) << left << "" << "| " << left << setw(35) << "Date ";
        cout << "| " << left << setw(20) << "User Name";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(20) << "Permissions";

        cout << setw(8) << left << ""
            << "\n\t_______________________________________________________"
            << "_____________________________________________\n" << endl;

        if (vRegisterUsers.size() == 0)
        {
            cout << "\033[31m" << "\t\t\t\tNo User Available In the System!" << "\033[0m";
        }
        else
        {
            for (clsUser::stLoginRegisterRecord& UserRegister : vRegisterUsers)
            {
                _PrintUserRegister(UserRegister);
                cout << endl;
            }

            cout << "\033[32m" << "\n\t\tUsers Loaded Successfully :-)\n" << "\033[0m";
        }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_____________________________________________\n" << endl;
    }
};
