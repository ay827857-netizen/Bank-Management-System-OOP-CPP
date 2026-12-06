#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"

class clsTransferLogScreen : protected clsScreen
{
private:
	static void PrintRecord(clsBankClient::stRegisterTransferLogRecord Record)
	{
		cout << setw(8) << left << "" << "| " << left << setw(25) << Record.DateTime;
		cout << "| " << setw(9) << left << Record.SrcAccNum;
		cout << "| " << setw(9) << left << Record.DesAccNum;
		cout << "| " << setw(7) << left << Record.Amount;
		cout << "| " << setw(10) << left << Record.SrcBalance;
		cout << "| " << setw(10) << left << Record.DesBalance;
		cout << "| " << setw(7) << left << Record.Username;
		cout << endl;
	}



public:
	static void ShowTransferLogScreen()
	{
		vector<clsBankClient::stRegisterTransferLogRecord> RegisterList;
		RegisterList = clsBankClient::GetTransferRegisterList();

		string Title = "\t Transfer Log List Screen";
		string Subtitle = " \t\t(" + to_string(RegisterList.size()) + ") Record (s).";

		_DrawScreenHeader(Title, Subtitle);

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(25) << "Date/Time";
		cout << "| " << setw(9) << left << "s.Acc";
		cout << "| " << setw(9) << left << "d.Acc";
		cout << "| " << setw(7) << left << "Amount";
		cout << "| " << setw(10) << left << "s.Balance";
		cout << "| " << setw(10) << left << "d.Balance";
		cout << "| " << setw(7) << left << "Username";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;


		if (RegisterList.empty())
			cout << "\t\t\t\tNo Records available in the list.\n";

		else
		{
			for (clsBankClient::stRegisterTransferLogRecord& Record : RegisterList)
			{
				PrintRecord(Record);
			}
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

	}
};

