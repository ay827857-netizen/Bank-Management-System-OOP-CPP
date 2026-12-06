#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include <iomanip>

class clsClientListScreen : protected clsScreen
{
private:
	static void PrintClientRecord(clsBankClient Client)
	{
		cout << setw(8) << left << "" << "| " << left << setw(15) << Client.AccountNumbr();
		cout << "| " << setw(20) << left << Client.FirstName + " " + Client.LastName;
		cout << "| " << setw(12) << left << Client.Phone;
		cout << "| " << setw(20) << left << Client.Email;
		cout << "| " << setw(10) << left << Client.PinCode;
		cout << "| " << setw(12) << left << Client.AccountBalance();
		cout << endl;
	}


public:
	static void ShowClientLists()
	{
		if (!CheckAccessRights(clsUser::eListClient))
			return;

		vector<clsBankClient> vClientsList = clsBankClient::GetClientsList();
		_DrawScreenHeader("\t\tClient List Screen",
			" \t\t(" + to_string(vClientsList.size()) + ")Client (s).");

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Pin Code";
		cout << "| " << left << setw(12) << "Balance";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;


		if (vClientsList.empty())
			cout << "\t\t\t\tNo clients available in the list.\n";

		else
		{
			for (clsBankClient& Client : vClientsList)
			{
				PrintClientRecord(Client);
			}
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}


};

