#pragma once

#include <iostream>
#include <string>
#include "clsUser.h"
#include "Global.h"
#include "clsDate.h"
using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "") {
        
        cout << "\033[0;90m"; 
        cout << "\t\t\t\t\t______________________________________";

     
        cout << "\n\n\t\t\t\t\t\033[0;36m  " << Title; 

       
        if (SubTitle != "") {
            cout << "\n\t\t\t\t\t\033[0;35m  " << SubTitle;
        }

       
        cout << "\033[0;90m";
        cout << "\n\t\t\t\t\t______________________________________\n\n";

      
        cout << "\033[0;32m";
        cout << "\n\t\t\t\t\tUser : " << CurrentUser.UserName;

        
        cout << "\033[0;33m";
        cout << "\n\t\t\t\t\tDate : " << clsDate::DateToString(clsDate()) << endl;

       
        cout << "\033[0m";
    }


		static  bool CheckAccessRight(clsUser::enPermissions Permissions) {
		if (!CurrentUser.CheckAccessPermission(Permissions))
		{

			cout << "\t\t\t\t\t______________________________________";
			cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
			cout << "\n\t\t\t\t\t______________________________________\n\n";
			system("color 0E");
			

			return false;
		}
		else
		{
			return true;
		}

	}
	
	
};

