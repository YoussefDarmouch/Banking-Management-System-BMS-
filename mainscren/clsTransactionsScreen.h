#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

using namespace std;
class clsTransactionsScreen:protected clsScreen
{ 
private:
	enum enMainMenuOption {
		eDeposit=1,eWithdraw=2,eShowTotalBalance=3,eTransfer=4, eTransferLog = 5,eShowMainMenue=6
	};
	static int _ReadMainMenueOption() {
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter Number between 1 to 6? ");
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
   
    static void _ShowTransferScreen() {
        clsTransferScreen::ShowTransferScreen();
    }
    static void _ShowTransferLogScreen() {
        clsTransferLogScreen::ShowTransferLogScreen();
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
        case enMainMenuOption::eTransfer: {
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enMainMenuOption::eTransferLog: {
            system("cls");
            _ShowTransferLogScreen();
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
            return;

        system("cls");

        _DrawScreenHeader("\033[1;36m\t\tTransaction Screen\033[0m"); 
        cout << setw(37) << left << "" << "\033[0;37m===========================================\033[0m\n"; 
        cout << setw(37) << left << "" << "\033[1;97m\t\t\tMain Menu\033[0m\n"; 
        cout << setw(37) << left << "" << "\033[0;37m===========================================\033[0m\n";

        cout << setw(37) << left << "" << "\033[0;97m\t[1] Deposit.\033[0m\n";
        cout << setw(37) << left << "" << "\033[0;97m\t[2] Withdraw.\033[0m\n";
        cout << setw(37) << left << "" << "\033[0;97m\t[3] Total Balance.\033[0m\n";
        cout << setw(37) << left << "" << "\033[0;97m\t[4] Transfer.\033[0m\n";
        cout << setw(37) << left << "" << "\033[0;97m\t[5] Transfer Log.\033[0m\n";
        cout << setw(37) << left << "" << "\033[0;97m\t[6] Main Menu.\033[0m\n";

        cout << setw(37) << left << "" << "\033[0;37m===========================================\033[0m\n";

        _PerformTransactionsMenueOption((enMainMenuOption)_ReadMainMenueOption());
    }



};

