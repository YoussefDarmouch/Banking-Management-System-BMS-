#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"

using namespace std;
class clsTransactionsScreen:protected clsScreen
{ 
private:
	enum enMainMenuOption {
		eDeposit=1,eWithdraw=2,eShowTotalBalance=3,eShowMainMenue=4
	};
	static int _ReadMainMenueOption() {
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 4]? ";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 4, "Enter Number between 1 to 4? ");
		return Choice;
	}
    static void _ShowDepositScreen() {
        clsDepositScreen::ShowDepositScreen();
	}
    static void _ShowWithdrawtScreen() {
        clsWithdrawScreen::ShowWithdrawScreen();
	}
    static void _ShowTotalBalanceScreen() {
        clsTotalBalancesScreen::ShowClientsTotalBalance();
	}
    static void _ShowMainMenuScreen() {
		cout << "Deposit screnn will be here ...";
	}
    static  void _GoBackToTransactionsMenue() {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";
        system("pause>0");
        ShowTransactionsMenue();
    }
    static void _PerformTransactionsMenueOption(enMainMenuOption MainMenueOption) {
        switch (MainMenueOption) {
        case enMainMenuOption::eDeposit: {
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enMainMenuOption::eWithdraw: {
            system("cls");
            _ShowWithdrawtScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enMainMenuOption::eShowTotalBalance: {
            system("cls");

            _ShowTotalBalanceScreen();
            _GoBackToTransactionsMenue(); 
            break;
        }
        case enMainMenuOption::eShowMainMenue: {
            
        }
        default:

            cout << "Invalid Option!" << endl;
            break;


        }
    }
public:
    static void ShowTransactionsMenue() {
        if (!CheckAccessRight(clsUser::enPermissions::pTranactions))
        {
            return;
        }
        system("cls");
        system("color 2F");

        _DrawScreenHeader("\t\tTransaction Screen ");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balance.\n";
        cout << setw(37) << left << "" << "\t[4] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformTransactionsMenueOption((enMainMenuOption)_ReadMainMenueOption());
    }
    

};

