#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsUtil.h"
#include "Global.h"
#include "clsMainScreen.h"
using namespace std;

class clsLoginScreen:protected clsScreen
{
private:
	static bool _Login() {
		string Username, Password;
		bool LoginFaild = false;
		int FailedAttempts = 0;
		do
		{
			
				if (LoginFaild)
				{
					FailedAttempts++;
					cout << "\033[1;31m\nInvalid Username/Password\033[0m" << endl;
					cout << "\033[1;33m\nYou have " << 3 - FailedAttempts << " Trial(s) to login\033[0m" << endl;
				}
				if (FailedAttempts == 3)
				{
					cout << "\033[0;31m\n\nYou are Locked after 3 failed trials. Program will exit.\033[0m" << endl;
					return false;
					
				}
				cout << "\033[1;36m\nEnter User Name: \033[0m";
				cin >> Username;

				cout << "\033[1;36m\nEnter Password: \033[0m";
				cin >> Password;
				
				CurrentUser = clsUser::Find(Username, Password);
				LoginFaild = CurrentUser.IsEmpty();
				
			

		} while (LoginFaild&&FailedAttempts<3);
		
		CurrentUser.RegisterLogins();
		clsMainScreen::ShowMainMenu();
		
		return true;
	}
public :
	static bool ShowLoginScreen() {
			system("cls");
			
			_DrawScreenHeader("\t\tLogin Screen ");
			return _Login();
			
	    }
};

