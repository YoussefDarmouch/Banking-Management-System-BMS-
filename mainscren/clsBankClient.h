#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"
#include <vector>
#include <fstream>

using namespace std;
class clsBankClient : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddMode = 2 };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkClient = false;
    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#") {
        vector<string>Vclient = clsString::Split(Line, Seperator);
        return clsBankClient(enMode::UpdateMode, Vclient[0], Vclient[1], Vclient[2], Vclient[3], Vclient[4], Vclient[5], stod(Vclient[6]));
    }
    static string _ConverClientObjecttoLine(clsBankClient clinet, string Seperator = "#//#") {
        string ClientRecordLine = "";
        ClientRecordLine += clinet.FirstName + Seperator;
        ClientRecordLine += clinet.LastName + Seperator;
        ClientRecordLine += clinet.Email + Seperator;
        ClientRecordLine += clinet.Phone + Seperator;
        ClientRecordLine += clinet._AccountNumber + Seperator;
        ClientRecordLine += clinet._PinCode + Seperator;
        ClientRecordLine += to_string(clinet._AccountBalance);
        return ClientRecordLine;
    }
    static vector<clsBankClient>_LoadClientDataFromFile() {
        vector<clsBankClient>Vclient;
        fstream Myfile;
        Myfile.open("Clients.txt", ios::in);
        if (Myfile.is_open())
        {
            string Line;

            while (getline(Myfile, Line)) {
                clsBankClient Client = _ConvertLinetoClientObject(Line);

                Vclient.push_back(Client);
            }
            Myfile.close();
        }
        return Vclient;

    }
    void _SaveClientDataToFile(vector<clsBankClient>& Vclient) {
        fstream Myfile;
        Myfile.open("Clients.txt", ios::out);
        if (Myfile.is_open())
        {

            string Line;
            for (clsBankClient C : Vclient)
            {
                if (C._MarkClient == false)
                {
                    Line = _ConverClientObjecttoLine(C);
                    Myfile << Line << endl;
                }
            }

            Myfile.close();
        }

    }
    void _AddDataLineToFile(string DataLine) {
        fstream Myfile;
        Myfile.open("Clients.txt", ios::out | ios::app);
        if (Myfile.is_open())
        {

            Myfile << DataLine;
            Myfile.close();
        }
    }
    void _Update()
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }

        }
        _SaveClientDataToFile(_vClients);

    }
    void _AddNew() {

        string DataLine;
        DataLine = _ConverClientObjecttoLine(*this);
        _AddDataLineToFile(DataLine);


    }
    static clsBankClient  _GetEmptyClientObject() {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }


public:


    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        float AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }
    bool IsEmpty() {
        return  _Mode == enMode::EmptyMode;
    }
    string AccountNumber()
    {
        return _AccountNumber;
    }
    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }
    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;
    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }
    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;
    static clsBankClient Find(string AccountNumber, string PinCode)
    {



        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }
    static clsBankClient Find(string AccountNumber)
    {


        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }

        return _GetEmptyClientObject();
    }
 
    static clsBankClient GetAddClinet(string AccountNumber) {
        return  clsBankClient(enMode::AddMode, "", "", "", "", AccountNumber, "", 0);
    }
    static bool IsClientExist(string AccountNumber)
    {

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        return (!Client1.IsEmpty());
    }
    enum enSaveResult {
        svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExist = 2
    };
    enSaveResult Save() {
        switch (_Mode) {
        case enMode::EmptyMode:
            return enSaveResult::svFaildEmptyObject;

        case enMode::UpdateMode:
            _Update();
            return enSaveResult::svSucceeded;
        case enMode::AddMode:
            if (IsClientExist(_AccountNumber))
            {
                return enSaveResult::svFaildAccountNumberExist;
            }
            _AddNew();
            _Mode = enMode::UpdateMode;
            return enSaveResult::svSucceeded;

        }

    }
    bool Delete() {

        vector<clsBankClient>_vClients = _LoadClientDataFromFile();

        for (clsBankClient& C : _vClients) {
            if (C.AccountNumber() == AccountNumber())
            {
                C._MarkClient = true;
                break;

            }

        }
        _SaveClientDataToFile(_vClients);
        *this = _GetEmptyClientObject();

        return true;
    }
    static vector<clsBankClient>GetClientsList() {
        return _LoadClientDataFromFile();
    }
     void Deposit(double Amount) {
        _AccountBalance += Amount;
        Save();
    }
     bool Withdraw(double Amount) {
         if (Amount> _AccountBalance)
         {
             return false;
         }
         else {
             _AccountBalance -= Amount;
             Save();
            
         }
     }
    static double GetTotalBalnce() {
        double TotalBalance = 0;
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        for (clsBankClient& Client : vClients)
        {
            TotalBalance += Client.AccountBalance;

        }
        return TotalBalance;

    }
   
};
