#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsSave.h"
class clsUpdateClientScreen : protected clsScreen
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


	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "\nEnter FirstName: ";
		Client.FirstName = clsInputValidate::Readstring();

		cout << "\nEnter LastName: ";
		Client.LastName = clsInputValidate::Readstring();

		cout << "\nEnter Email: ";
		Client.Email = clsInputValidate::Readstring();

		cout << "\nEnter Phone: ";
		Client.Phone = clsInputValidate::Readstring();

		cout << "\nEnter Pincode: ";
		Client.PinCode = clsInputValidate::Readstring();

	}

public:
	static void  ShowUpdateClientScreen()
	{
		if (!CheckAccessRights(clsUser::eUpdateClient))
			return;

		_DrawScreenHeader("\t\tUpdate Client Screen");

		cout << "Please enter your Account Number: ";
		string AccountNumber = clsInputValidate::Readstring();

		while (!clsBankClient::IsClientExsit(AccountNumber))
		{
			cout << "\nAccount number not found, choose another one: ";
			AccountNumber = clsInputValidate::Readstring();
		}

		clsBankClient Client = clsBankClient::FindClient(AccountNumber);

		_Print(Client);

		cout << "\nAre you sure you want to update this account? Y/N? ";
		char answer = 'n';
		cin >> answer;
		if (answer == 'Y' || answer == 'y')
		{
			_ReadClientInfo(Client);
			cout << "\nAccount Updated Successfully :-)\n";
		}
		else
		{
			cout << "\nAccount was not updated.\n";
			return;
		}


		clsSave::Save(Client);

	}
};

