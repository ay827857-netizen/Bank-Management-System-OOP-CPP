#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"

class clsFindUserScreen : protected clsScreen
{
private:
	static 	void _PrintUserCard(clsUser User)
	{
		cout << "\nUser Card\n";
		cout << "_____________________________________________________\n\n";
		cout << "FirstName                     : " << User.FirstName << endl;
		cout << "LastName                      : " << User.LastName << endl;
		cout << "Fullname                      : " << User.FullName() << endl;
		cout << "Email                         : " << User.Email << endl;
		cout << "Phone                         : " << User.Phone << endl;
		cout << "UserName                      : " << User.Username << endl;
		cout << "Password                      : " << User.Password << endl;
		cout << "Permissions                   : " << User.Permissions << endl;
		cout << "_____________________________________________________\n";
	}

public:
	static void ShowFindUserScreen()
	{
		_DrawScreenHeader("\t\tFind User Screen");

		cout << "Please enter Username: ";
		string Username = clsInputValidate::Readstring();

		while (!clsUser::IsUserExsit(Username))
		{
			cout << "\nUser not found, choose another one: ";
			Username = clsInputValidate::Readstring();
		}

		clsUser User = clsUser::FindUser(Username);

		cout << "\nUser Found :-)\n\n";

		_PrintUserCard(User);

	}

};

