#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUserScreenList.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUsersScreen.h"
#include "clsFindUserScreen.h"


class clsManageUsers:protected clsScreen
{
private:

	enum enManageUsersMenueOptions {
		eListUser=1,eAddNewUser=2,eDeleteUser=3,eUpdateUser=4,eFindUser=5,eMainMenue=6
	};
	static int ReadManageUsersMenueOption() {
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter Number between 1 to 6? ");
		return Choice;
	}
	static  void _GoBackToManageUserMenu() {
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Manger User  Menue...\n";
		system("pause>0");
		ShowManageUsersMenue();

	}
	static void _ShowListUsersScreen() {
		clsUserScreenList::ShowUsersList();
	}
	static void _ShowAddNewUsersScreen() {
		clsAddNewUserScreen::ShowAddUser();
	}
	static void _ShowDeleteUsersScreen() {
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}
	static void _ShowUpdateUsersScreen() {
		clsUpdateUsersScreen::ShowUpdateUserScreen();
	}
	static void _ShowFindUserScreen()
	{
		clsFindUserScreen::ShowFindUsersScreen();

	}
	static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenuOption) {
		switch (ManageUsersMenuOption) {
		case enManageUsersMenueOptions::eListUser: {
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUsersMenueOptions::eAddNewUser: {
			system("cls");
			_ShowAddNewUsersScreen();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUsersMenueOptions::eDeleteUser: {
			system("cls");
			_ShowDeleteUsersScreen();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUsersMenueOptions::eUpdateUser: {
			system("cls");
			_ShowUpdateUsersScreen();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUsersMenueOptions::eFindUser: {
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUserMenu();
			break;
		}
		case enManageUsersMenueOptions::eMainMenue: {	
			break;
		}
		default:

			cout << "Invalid Option!" << endl;
			break;


		}
	}
public:
	static void ShowManageUsersMenue() {
		if (!CheckAccessRight(clsUser::enPermissions::pManageUsers))
		{
			return;
		}
		system("cls");

		_DrawScreenHeader("\033[1;36m\t Manage Users Screen\033[0m");

		cout << setw(37) << left << "" << "\033[0;90m===========================================\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;36m\t\t  Manage Users Menue\033[0m\n";
		cout << setw(37) << left << "" << "\033[0;90m===========================================\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;33m\t[1] List Users.\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;33m\t[2] Add New User.\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;33m\t[3] Delete User.\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;33m\t[4] Update User.\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;33m\t[5] Find User.\033[0m\n";
		cout << setw(37) << left << "" << "\033[1;33m\t[6] Main Menue.\033[0m\n";
		cout << setw(37) << left << "" << "\033[0;90m===========================================\033[0m\n";
		cout << "\033[0;90m";

		_PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
	}


};

