#pragma once
#include<iostream>
#include<string>
using namespace std;
class clsPerson
{
private:
	string _FirstName;
	string _LastName;
	string _Email;
	string _Phone;
public:
	clsPerson(string FirstName, string LastName, string Email, string Phone) {
		_FirstName = FirstName;
		_LastName = LastName;
		_Email = Email;
		_Phone = Phone;

	}
	//set 
	void SetFirstName(string FirstName) {
		_FirstName = FirstName;
	}
	void SetLastName(string LastName) {
		_LastName = LastName;
	}
	void SetEmail(string Email) {
		_Email = Email;

	}
	void SetPhone(string Phone) {
		_Phone = Phone;
	}
	//get
	string GetFirstName() {
		return _FirstName;
	}
	__declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;
	string GetLastName() {
		return _LastName;
	}
	__declspec(property(get = GetLastName, put = SetLastName)) string LastName;
	string GetEmail() {
		return _Email;
	}
	__declspec(property(get = GetEmail, put = SetEmail)) string Email;
	string GetPhone() {
		return _Phone;
	}
	__declspec(property(get = GetPhone, put = SetPhone)) string Phone;
	string FullName() {
		return _FirstName + " " + _LastName;
	}






};

