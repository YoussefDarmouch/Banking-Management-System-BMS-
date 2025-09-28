#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsers.h"
#include "clsLoginRegister.h"
#include "Global.h"


using namespace std;


class clsMainScreen :protected clsScreen
{
private:
    enum enMainMenuOption
    {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7,eRegisterLogin=8, eExit = 9

    };
    static int _ReadMainMenueOption() {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 9]? ";
        int Choice = clsInputValidate::ReadIntNumberBetween(1, 9, "Enter Number between 1 to 9? ");
        return Choice;
    }

    static void _ShowAllClientsScreen()
    {
      /*  cout << "\nClient List Screen Will be here...\n";*/
        clsClientListScreen::ShowClientsList();

    }

    static void _ShowAddNewClientsScreen()
    {
     
        clsAddNewClientScreen::AddClient();

    }

    static void _ShowDeleteClientScreen()
    {
      /*  cout << "\nDelete Client Screen Will be here...\n";*/
        clsDeleteClientScreen::ShowDeleteClientScreen();

    }

    static void _ShowUpdateClientScreen()
    {
        /*cout << "\nUpdate Client Screen Will be here...\n";*/
        clsUpdateClientScreen::ShowUpdateClientScreen();

    }

    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();

    }

    static void _ShowTransactionsMenue()
    {
        clsTransactionsScreen::ShowTransactionsMenue();

    }

    static void _ShowManageUsersMenue()
    {
        clsManageUsers::ShowManageUsersMenue();

    }
    static void _ShowRegisterUsersListScreen()
    {
        clsLoginRegister::ShowRegisterUsersList();

    }

    static void _Logout()
    {
        CurrentUser = clsUser::Find("", "");

    }

    static  void _GoBackToMainMenue() {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
        system("pause>0");
        ShowMainMenu();
    }
  
   
    static void _PerfromMainMenueOption(enMainMenuOption MainMenueOption) {
        switch (MainMenueOption) {
        case enMainMenuOption::eListClients: {
             system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eAddNewClient: {
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eDeleteClient: {
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eUpdateClient: {
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eFindClient: {
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eShowTransactionsMenue: {
            system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eManageUsers: {
            system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eRegisterLogin: {
            system("cls");
            _ShowRegisterUsersListScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenuOption::eExit: {
            system("cls");
            _Logout();
           
            break;
        }
        default:

            cout << "Invalid Option!" << endl;
            break;


        }
    }
public:
    static void ShowMainMenu() {
        system("cls");
        

        _DrawScreenHeader("\t\tMain Screen ");
        cout << "\033[0;34m";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << "\033[0;34m";
        cout << setw(37) << left << "" << "\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << "\033[0;32m"; // أخضر
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << "\033[0;36m"; // سماوي
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << "\033[0;31m"; // أحمر
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << "\033[0;33m"; // أصفر
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << "\033[0;35m"; // بنفسجي
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << "\033[0;36m"; // سماوي
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << "\033[0;32m"; // أخضر
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << "\033[0;34m"; // أزرق
        cout << setw(37) << left << "" << "\t[8] Register Users.\n";
        cout << "\033[0;31m"; // أحمر
        cout << setw(37) << left << "" << "\t[9] Logout\n";
        cout << "\033[0m";
        cout << "\033[0;34m";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerfromMainMenueOption((enMainMenuOption)_ReadMainMenueOption());
    }
   

};

