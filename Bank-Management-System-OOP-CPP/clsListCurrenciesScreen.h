#pragma once
#include <iostream>
#include <iomanip>
#include "clsCurrency.h"
#include "clsScreen.h"

class clsListCurrenciesScreen : protected clsScreen
{
private:
	static void _PrintCurrencyRecord(clsCurrency Currency)
	{
		cout << setw(8) << left << "" << "| " << setw(30) << left  << Currency.Country();
		cout << "| " << setw(8) << left << Currency.CurrencyCode();
		cout << "| " << setw(40) << left << Currency.CurrencyName();
		cout << "| " << setw(10) << left << Currency.Rate() << endl;
	}


public:
	static void ShowListCurrenciesScreen()
	{
		vector<clsCurrency>vCurrencies = clsCurrency::GetCurrenciesList();


		string Title = "\t\tCurrencies List Screen";
		string Subtitle = " \t\t(" + to_string(vCurrencies.size()) + ") Currency.";

		_DrawScreenHeader(Title, Subtitle);

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << setw(30) << left  << "Country";
		cout << "| " << setw(8) << left << "Code";
		cout << "| " << setw(40) << left << "Name";
		cout << "| " << setw(10) << left << "Rate/(1$)" << endl;
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_______________________________________________\n" << endl;

		if (vCurrencies.empty())
		{
			cout << "No Currencies Available In The System\n";
		}

		else
		{
			for (clsCurrency Currency : vCurrencies)
			{
				_PrintCurrencyRecord(Currency);
			}
			cout << setw(8) << left << "" << "\n\t_______________________________________________________";
			cout << "_______________________________________________\n" << endl;
		}
	}
};

