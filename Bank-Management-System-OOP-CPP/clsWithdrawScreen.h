#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"

class clsWithdrawScreen : protected clsScreen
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

	static string _ReadAccountNumber()
	{
		cout << "\nPlease enter the client account number: ";
		string AccountNumber = clsInputValidate::Readstring();
		return AccountNumber;
	}


	static bool _CheckBalance(double AccBalance)
	{
		return AccBalance >= 0;
	}


	static double _ReadBalance()
	{
		cout << "\n\t\tPlease enter the amount to withdraw: ";
		double AccBalance = clsInputValidate::ReadDblNumber("Valid input!, Please enter a valid balance: ");
		while (!_CheckBalance(AccBalance))
		{
			cout << "Valid input!, Please enter a valid balance: ";
			AccBalance = clsInputValidate::ReadDblNumber("Valid input!, Please enter a valid balance: ");
		}

		return AccBalance;
	}


public:

	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\t\tWithdraw Screen");

		string AccountNumber = _ReadAccountNumber();

		while (!clsBankClient::IsClientExsit(AccountNumber))
		{
			cout << "\nAccount number not found, choose another one: ";
			AccountNumber = clsInputValidate::Readstring();
		}

		clsBankClient Client = clsBankClient::FindClient(AccountNumber);

		_Print(Client);

		
		double amount = _ReadBalance();

		if (Client.CheckBalance(amount))
		{
			cout << "\n\t\tAre you sure you want to perform this transaction? Y/N? ";
			char answer = 'n';
			cin >> answer;
			if (answer == 'Y' || answer == 'y')
			{
				Client.Withdraw(amount);
				cout << "\n\t\tAmount Withdrew Successfully :-)\n";
				cout << "\n\t\tNew Balance is: " << Client.AccountBalance() << endl;
			}
			else
			{
				cout << "\nTransaction was cancelled.\n";
				return;
			}

			Client.Save();
		}

		else
		{
			cout << "\nCannot withdraw, insuffecient balance!\n";
			cout << "\nAmount to withdraw: "<< amount << endl;
			cout<<"\nYour Balance is: "<<Client.AccountBalance() << endl;
		}


	}
};

