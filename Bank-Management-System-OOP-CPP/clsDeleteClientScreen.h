#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
class clsDeleteClientScreen : protected clsScreen
{
private:
	static 	void _Print(clsBankClient Client)
	{
		cout << "\nClient Card\n";
		cout << "_____________________________________________________\n\n";
		cout << "FirstName                     : " << Client.FirstName << endl;
		cout << "LastName                      : " << Client.LastName << endl;
		cout << "Fullname                      : " << Client.FullName() << endl;
		cout << "Email                         : " << Client.Email << endl;
		cout << "Phone                         : " << Client.Phone << endl;
		cout << "Account Number                : " << Client.AccountNumbr() << endl;
		cout << "Password                      : " << Client.PinCode << endl;
		cout << "Balance                       : " << Client.AccountBalance() << endl;
		cout << "_____________________________________________________\n";
	}

public:
	static void ShowDeleteClientScreen()
	{
		if (!CheckAccessRights(clsUser::eDeleteClient))
			return;


		_DrawScreenHeader("\t\tDelete Client Screen");

		cout << "Please enter the Client Account Number: ";
		string AccountNumber = clsInputValidate::Readstring();

		while (!clsBankClient::IsClientExsit(AccountNumber))
		{
			cout << "\nAccount number not found, choose another one: ";
			AccountNumber = clsInputValidate::Readstring();
		}

		clsBankClient Client = clsBankClient::FindClient(AccountNumber);

		_Print(Client);
		cout << "\nAre you sure you want to delete this account? Y/N? ";
		char answer = 'n';
		cin >> answer;
		if (answer == 'Y' || answer == 'y')
		{
			Client.Delete();
			cout << "\nAccount Deleted Successfully :-)\n";
		}
		else
		{
			cout << "\nAccount was not deleted.\n";
			return;
		}

		_Print(Client);

	}
};

