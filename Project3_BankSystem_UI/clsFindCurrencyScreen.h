#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsCurrency.h"
#include "clsScreen.h"

class clsFindCurrencyScreen : protected clsScreen
{
private:

	enum enFindCurrencyMenuOption {eFindByCode = 1, eFindByCountry = 2};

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

	static short _ReadFindCurrencyOptons()
	{
		cout << " Find By: [1] Code or [2] Country ? ";
		short Choice = clsInputValidate::ReadIntNumberBetween(1, 2, "Enter number between 1 to 2? ");
		return Choice;
	}


	static void _ShowResults(clsCurrency Currency)
	{
		if (Currency.IsEmpty())
			cout << "\nCurrency not found!\n";
		else
		{
			cout << "\n Currency Found :-) \n";
		    _PrintCurrencyCard(Currency);

		}
	}

	static void _FindCurrencyByCode()
	{
		string Code;
		cout << "\nPlease enter country code: ";
		cin >> Code;
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		_ShowResults(Currency);
	}

	static void _FindCurrencyByCountry()
	{
		string Country;
		cout << "\nPlease enter country name: ";
		getline(cin >> ws, Country);
		clsCurrency Currency = clsCurrency::FindByCountry(Country);
		_ShowResults(Currency);
	}

	static void _PerformFindCurrencyMenuOptions(enFindCurrencyMenuOption Choice)
	{
		switch (Choice)
		{
		case enFindCurrencyMenuOption::eFindByCode:
			_FindCurrencyByCode();
			break;

		case enFindCurrencyMenuOption::eFindByCountry:
			_FindCurrencyByCountry();
			break;

		}
	}

public:
	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\t Find Currency Screen");
		_PerformFindCurrencyMenuOptions((enFindCurrencyMenuOption)_ReadFindCurrencyOptons());
	}
};

