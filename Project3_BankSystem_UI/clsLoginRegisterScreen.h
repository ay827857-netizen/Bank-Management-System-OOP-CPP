#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"


class clsLoginRegisterScreen : protected clsScreen
{
private:
	static void PrintRecord(clsUser::stLoginRegisterRecord Record)
	{
		cout << setw(8) << left << "" << "| " << left << setw(40) << Record.DateTime;
		cout << "| " << setw(20) << left << Record.Username;
		cout << "| " << setw(12) << left << Record.Password;
		cout << "| " << setw(20) << left << Record.Permissions;
		cout << endl;
	}


public:
	static void ShowLoginRegister()
	{
		if (!CheckAccessRights(clsUser::eShowLoginRegister))
			return;

		vector<clsUser::stLoginRegisterRecord> RegisterList;
		RegisterList = clsUser::GetLoginRegisterList();

		string Title = "\t Login Register List Screen";
		string Subtitle = " \t\t(" + to_string(RegisterList.size()) + ") Record (s).";

		_DrawScreenHeader(Title, Subtitle);

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(40) << "Date/Time";
		cout << "| " << left << setw(20) << "Username";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(20) << "Permissions";
		cout << setw(15) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;


		if (RegisterList.empty())
			cout << "\t\t\t\tNo Records available in the list.\n";

		else
		{
			for (clsUser::stLoginRegisterRecord& Record : RegisterList)
			{
				PrintRecord(Record);
			}
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

	}
};

