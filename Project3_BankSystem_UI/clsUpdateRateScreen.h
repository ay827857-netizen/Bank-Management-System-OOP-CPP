#pragma once
#include <iostream>
#include "clsCurrency.h"
#include "clsScreen.h"


class clsUpdateRateScreen : protected clsScreen
{
private:
	static void _PrintCurrencyCard(clsCurrency Currency)
	{
		cout << "\nCurrency Card: \n";
		cout << "__________________________________________\n\n";
		cout << "Country     : " << Currency.Country() << endl;
		cout << "Code        : " << Currency.CurrencyCode() << endl;
		cout << "Name        : " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) =  : " << Currency.Rate() << endl;
		cout << "__________________________________________\n\n";
	}

	static bool _ShowResults(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\n Currency Found :-) \n";
			_PrintCurrencyCard(Currency);
			return true;
		}

		return false;

	}


	static void _UpdateRate(clsCurrency & Currency)
	{
		cout << "\nUpdate Currency Rate: \n";
		cout << "_______________________________________\n";
		cout << "\nEnter New Rate: ";
		float CurrencyRate = (float)clsInputValidate::ReadDblNumber();
		if (Currency.UpdateRate(CurrencyRate))
		{
			cout << "\nCurrency Rate Updated Successfully :-) \n";
			_PrintCurrencyCard(Currency);
		}

		else
		{
			cout << "Invalid Rate!\n";
		}
	}


public:
	static void ShowUpdateRateScreen()
	{
		_DrawScreenHeader("\t Update Currency Screen");
		string Code;
		cout << "\nPlease enter currency code: ";
		cin >> Code;
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		if (_ShowResults(Currency))
		{
			char answer = 'n';
			cout << "\nAre you sure you want to update the rate of this currency? y/n ? ";
			cin >> answer;
			if (answer == 'Y' || answer == 'y')
			{
				_UpdateRate(Currency);
			}

			else
				cout << "\nCurrency rate was not updated.\n";

		}

		else
			cout << "\nCurrency not found!\n";
	}
};

