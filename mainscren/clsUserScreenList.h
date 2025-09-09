#pragma once
#include <iostream>
#include <string>
#include"clsScreen.h"

#include "clsDate.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsPerson.h"
#include <iomanip>
class clsUserScreenList:protected clsScreen
{
private:
    static void PrintClientRecordLine(clsUser User)
    {

        cout << setw(8) << left << "" << "| " << setw(15) << left << User.UserName;
        cout << "| " << setw(20) << left << User.FullName();
        cout << "| " << setw(12) << left << User.Phone;
        cout << "| " << setw(20) << left << User.Email;
        cout << "| " << setw(10) << left << User.Password;
        cout << "| " << setw(10) << left << User.Permissions << endl;;

    }
public:
    static  void ShowUsersList()
    {
        vector <clsUser> vUser = clsUser::GetUsersList();
        cout << vUser.size();
        string Title = "\t User List Screen ";
        string SubTitle = "\t  (" + to_string(vUser.size()) + ")";
        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << ""
            << "\n\t_______________________________________________________"
            << "_____________________________________________\n" << endl;

        // 2 - العناوين (Headers)
        cout << setw(8) << left << "" << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(10) << "Permissions"; 

       
        cout << setw(8) << left << ""
            << "\n\t_______________________________________________________"
            << "_____________________________________________\n" << endl;

        if (vUser.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsUser &user : vUser)
            {

                PrintClientRecordLine(user);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_____________________________________________\n" << endl;




    }
};

