
#include <iostream>
#include "clsMainScreen.h";
#include "clsBankClient.h";
#include "clsLoginScreen.h";

#include "clsUser.h";



using namespace std;

int main()
{
	/*clsMainScreen::ShowMainMenu();*/
	while (true) {
		clsLoginScreen::ShowLoginScreen();
	}
  
}

