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
	static void ShowManageUsersMenue(){
		if (!CheckAccessRight(clsUser::enPermissions::pManageUsers))
		{
			return;
		}
		system("cls");
		system("color 1E");
		_DrawScreenHeader("\t Manage Users Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Manage Users Menue\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Users.\n";
		cout << setw(37) << left << "" << "\t[2] Add New User.\n";
		cout << setw(37) << left << "" << "\t[3] Delete User.\n";
		cout << setw(37) << left << "" << "\t[4] Update User.\n";
		cout << setw(37) << left << "" << "\t[5] Find User.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
	}
	

};

