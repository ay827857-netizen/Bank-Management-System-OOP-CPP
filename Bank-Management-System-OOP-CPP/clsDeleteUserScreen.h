#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"

class clsDeleteUserScreen : protected clsScreen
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
	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("\t\tDelete User Screen");

		cout << "Please enter the Username: ";
		string Username = clsInputValidate::Readstring();

		while (!clsUser::IsUserExsit(Username))
		{
			cout << "\nUser not found, choose another one: ";
			Username = clsInputValidate::Readstring();
		}

		clsUser User = clsUser::FindUser(Username);

		_PrintUserCard(User);
		cout << "\nAre you sure you want to delete this account? Y/N? ";
		char answer = 'n';
		cin >> answer;
		if (answer == 'Y' || answer == 'y')
		{
			User.Delete();
			cout << "\nThe User Deleted Successfully :-)\n";
		}
		else
		{
			cout << "\nThe User was not deleted.\n";
			return;
		}

		_PrintUserCard(User);

	}
};

