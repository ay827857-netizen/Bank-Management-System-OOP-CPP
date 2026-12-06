#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "Global.h"


class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFailed = false;
		string Username, Password;
		short NumOfTrials = 3;

		do
		{

			if (LoginFailed)
			{
				NumOfTrials--;
				cout << "\nInvalid Username/Password!\n";
				printf("You have %d trial(s) to login\n", NumOfTrials);
			}


			if (NumOfTrials == 0)
			{
				cout << "\nYou are locked after 3 trial(s).\a\n";
				system("color 4F");
				return false;
			}


			cout << "\nEnter username: ";
			Username = clsInputValidate::Readstring();
			cout << "\nEnter Password: ";
			Password = clsInputValidate::Readstring();

			CurrentUser = clsUser::FindUser(Username, Password);

			LoginFailed = CurrentUser.IsEmpty();

		} while (LoginFailed);

		CurrentUser.RegisterLogin();
		clsMainScreen::ShowMainMenu();
		
		return true;
	}

public:
	static bool ShowLoginScreen()
	{
		system("cls");
		system("color 07");
		_DrawScreenHeader("\t  Login Screen");

		return _Login();
	}
};

