#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsSave.h"
using namespace std;
class clsAddNewClientScreen : protected clsScreen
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
		cout << "Account Number                : " << Client.AccountNumbr()<< endl;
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
	static void ShowAddNewClientScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::eAddNewClient))
			return;


		_DrawScreenHeader("\t\tAdd New Client Screen");

		cout << "\nPlease enter the client account number: ";
		string AccountNumber = clsInputValidate::Readstring();
		while (clsBankClient::IsClientExsit(AccountNumber))
		{
			cout << "\nThis account is already used, choose another one: ";
			AccountNumber = clsInputValidate::Readstring();
		}

		clsBankClient Client = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClientInfo(Client);

		_Print(Client);

		clsSave:: Save(Client);

	}

	
};

