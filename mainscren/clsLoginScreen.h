#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "Global.h"
#include "clsMainScreen.h"
using namespace std;

class clsLoginScreen:protected clsScreen
{
private:
	static void _Login() {
		string Username, Password;
		bool LoginFaild = false;
		do
		{
			
			if (LoginFaild)
			{
				
				cout << "Invalid Username/Password" << endl;
			}
			cout << "Enter User Name :" << endl;
			cin >> Username;

			cout << "Enter Password " << endl;
			cin >> Password;
			CurrentUser = clsUser::Find(Username, Password);
			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);
		clsMainScreen::ShowMainMenu();
	}
public :
	static void ShowLoginScreen() {
			system("cls");
			system("color 1E");
			_DrawScreenHeader("\t\tLogin Screen ");
			_Login();
	    }
};

