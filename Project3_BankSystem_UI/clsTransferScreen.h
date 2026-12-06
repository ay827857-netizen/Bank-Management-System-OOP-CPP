#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"

class clsTransferScreen : protected clsScreen
{
private:
	static 	void _Print(clsBankClient Client)
	{
		cout << "\nClient Card\n";
		cout << "_____________________________________________________\n\n";
		cout << "Fullname                      : " << Client.FullName() << endl;
		cout << "Account Number                : " << Client.AccountNumbr() << endl;
		cout << "Balance                       : " << Client.AccountBalance() << endl;
		cout << "_____________________________________________________\n";
	}


	static bool _CheckBalance(double AccBalance)
	{
		return AccBalance >= 0;
	}


	static double _ReadAmount()
	{
		double AccBalance = clsInputValidate::ReadDblNumber("Valid input!, Please enter a valid amount: ");
		while (!_CheckBalance(AccBalance))
		{
			cout << "Valid input!, Please enter a valid amount: ";
			AccBalance = clsInputValidate::ReadDblNumber("Valid input!, Please enter a valid amount: ");
		}

		return AccBalance;
	}



public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader("\t\tTransfer Screen");
		string AccountNumber;
		cout << "Please enter the account number of the client you want to transfer from: ";
		cin >> AccountNumber;

		while (!clsBankClient::IsClientExsit(AccountNumber))
		{
			cout << "\nAccount number not found, choose another one: ";
			AccountNumber = clsInputValidate::Readstring();
		}

		clsBankClient ClientFrom = clsBankClient::FindClient(AccountNumber);

		_Print(ClientFrom);

		string AccountNumber2;
		cout << "\n\nPlease enter the account number of the client you want to transfer to: ";
		cin >> AccountNumber2;

		while (!clsBankClient::IsClientExsit(AccountNumber2) || 
			(AccountNumber2 == ClientFrom.AccountNumbr()))
		{
			if (!clsBankClient::IsClientExsit(AccountNumber2))
				cout << "\nAccount number not found, choose another one: ";
			else
				cout << "Error: The sender and recipient accounts cannot be the same.";

			cout << "\nPlease enter the account number of the client you want to transfer to : ";
			AccountNumber2 = clsInputValidate::Readstring();
		}

		clsBankClient ClientTo = clsBankClient::FindClient(AccountNumber2);

		_Print(ClientTo);

		cout << "\nPlease enter transfer amount: ";
		double amount = _ReadAmount();


		while (!ClientFrom.CheckBalance(amount))
		{
			cout << "\nAmount exceeds the available balance, please enter another amount: ";
			amount = _ReadAmount();
		}

		
		cout << "\nAre you sure you want to perform this transaction? Y/N? ";
		char answer = 'n';
		cin >> answer;
		if (answer == 'Y' || answer == 'y')
		{
			ClientFrom.Transfer(amount, ClientTo, CurrentUser.Username);
			cout << "\nTransfer Done Successfully.\n";
			_Print(ClientFrom);
			_Print(ClientTo);
		}
		else
		{
			cout << "\nTransaction was cancelled.\n";
			return;
		}
	}
};

