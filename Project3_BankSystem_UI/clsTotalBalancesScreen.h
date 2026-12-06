#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"

class clsTotalBalancesScreen : protected clsScreen
{
private:
	static void PrintClientBalanceRecord(clsBankClient Client)
	{
		cout << setw(15) << left << "" << "| " << left << setw(15) << Client.AccountNumbr();
		cout << "| " << setw(40) << left << Client.FullName();
		cout << "| " << setw(12) << left << Client.AccountBalance();
	}


public:
	static void ShowTotalBalancesScreen()
	{
		vector <clsBankClient> vClientsList = clsBankClient::GetClientsList();
		string Title = "\t\tBalances List Screen";
		string Subtitle = "\t\t(" + to_string(vClientsList.size()) + ") Client(s).";

		_DrawScreenHeader(Title, Subtitle);

		cout << setw(15) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(15) << left << "" << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(40) << "Client Name";
		cout << "| " << left << setw(12) << "Balance";
		cout << setw(15) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;


		if (vClientsList.empty())
			cout << "\t\t\t\tNo clients available in the list.\n";

		else
		{
			for (clsBankClient& Client : vClientsList)
			{
				PrintClientBalanceRecord(Client);
				cout << endl;
			}
		}
		cout << setw(15) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		double TotalBalance = clsBankClient::GetTotalBalance();
		cout << "\t\t\t\t\t Total Balances = " << TotalBalance << endl;
		cout << "\t\t\t\t\t(" << clsString::NumberToText(TotalBalance) << ")\n";


	}
};

