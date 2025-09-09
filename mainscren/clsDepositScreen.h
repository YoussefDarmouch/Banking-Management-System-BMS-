#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
class clsDepositScreen :protected clsScreen
{
private :
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }
    static string _ReadAccountNumber() {
        cout << "\nRead Account Number " << endl;
        string AccountNumber = clsInputValidate::ReadString();
        return AccountNumber;
    }
public:
   static void ShowDepositScreen() {
       _DrawScreenHeader("\t\Deposit Screen ");
       string AccountNumber = _ReadAccountNumber();
       while (!clsBankClient::IsClientExist(AccountNumber)) {
           cout << "\nAccount Number is Not found , choose another one again ." << endl;
           AccountNumber = clsInputValidate::ReadString();
       }
       clsBankClient Client = clsBankClient::Find(AccountNumber);
       _PrintClient(Client);
       double Amount;
       cout << "\nPlease enter deposit amount : ";
       Amount = clsInputValidate::ReadDblNumber();
       cout << "\nAre you sure you want to perform this transaction y/n";
       char Answer = 'n';
       cin >> Answer;
       if (Answer=='y' || Answer=='Y')
       {
           Client.Deposit(Amount);
           cout << "\nAmount Deposited Successfuly " ;
           cout << "\nNew Balance Is :" << Client.AccountBalance << endl;
       }
       


    }
};

