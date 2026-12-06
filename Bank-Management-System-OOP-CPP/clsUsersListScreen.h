#pragma once
#include <iostream>
#include <iomanip>
#include "clsUser.h"
#include "clsScreen.h"

class clsUsersListScreen : protected clsScreen
{
private:
	static void PrintUserRecord(clsUser User)
	{
		cout << setw(8) << left << "" << "| " << left << setw(15) << User.Username;
		cout << "| " << setw(20) << left << User.FullName();
		cout << "| " << setw(12) << left << User.Phone;
		cout << "| " << setw(20) << left << User.Email;
		cout << "| " << setw(10) << left << User.Password;
		cout << "| " << setw(12) << left << User.Permissions;
		cout << endl;
	}


public:
	static void ShowListUsers()
	{
		vector<clsUser> vUsers = clsUser::GetUsersList();

		string Title = "\t\tUser List Screen";
		string Subtitle = " \t\t(" + to_string(vUsers.size()) + ") User (s).";

		_DrawScreenHeader(Title, Subtitle);

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(15) << "Username";
		cout << "| " << left << setw(20) << "Full Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(12) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;


		if (vUsers.empty())
			cout << "\t\t\t\tNo Users available in the list.\n";

		else
		{
			for (clsUser& User : vUsers)
			{
				PrintUserRecord(User);
			}
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

	}
};

