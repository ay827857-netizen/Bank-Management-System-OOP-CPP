#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
class clsFindClientScreen : protected clsScreen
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
	static void ShowFindClientScreen()
	{
		if (!CheckAccessRights(clsUser::eFindClient))
			return;

		_DrawScreenHeader("\t\tFind Client Screen");

		cout << "Please enter the client account number: ";
		string AccountNumber = clsInputValidate::Readstring();

		while (!clsBankClient::IsClientExsit(AccountNumber))
		{
			cout << "\nAccount number not found, choose another one: ";
			AccountNumber = clsInputValidate::Readstring();
		}

		clsBankClient Client = clsBankClient::FindClient(AccountNumber);

		cout << "\nClient Found :-)\n\n";

		_Print(Client);

	}
};

