#pragma once
#include <iostream>
#include "clsCurrency.h"
#include "clsScreen.h"

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:
	static clsCurrency _GetCurrency()
	{
		cout << "\nPlease enter currency code: ";
		string CurrCode;
		cin >> CurrCode;
		while (!clsCurrency::IsCurrencyExsits(CurrCode))
		{
			cout << "\nInvalid currency code, please enter another currency code: ";
			cin >> CurrCode;
		}

		return clsCurrency::FindByCode(CurrCode);
	}


	static void _PrintCurrencyCard(clsCurrency Currency, string Title)
	{
		cout <<"\n"<< Title << endl;
		cout << "__________________________________________\n\n";
		cout << "Country     : " << Currency.Country() << endl;
		cout << "Code        : " << Currency.CurrencyCode() << endl;
		cout << "Name        : " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) =  : " << Currency.Rate() << endl;
		cout << "__________________________________________\n\n";
	}

	static float _ReadAmountRate()
	{
		float amount = 0;
		
		while(amount <= 0)
		{
			cout << "\nEnter amount to exchange: ";
			amount = clsInputValidate::ReadDblNumber("Please enter number larger than 0: ");
		}

		return amount;
	}


	static void _PrintCalculationResult(clsCurrency Currency1, clsCurrency Currency2,
		float amountRate)
	{
		_PrintCurrencyCard(Currency1, "Convert From: ");

		cout << amountRate << " " << Currency1.CurrencyCode() << " = "
			<< Currency1.ConvertToUSD(amountRate) << " USD\n";

		if (Currency2.CurrencyCode() == "USD")
			return;

		cout << "\nConverting From USD to: \n";
		_PrintCurrencyCard(Currency2, "To: ");
		float AmountInUSD = Currency1.ConvertToUSD(amountRate);
		cout << amountRate << " " << Currency1.CurrencyCode() << " = "
			<< AmountInUSD * Currency2.Rate() << " " << Currency2.CurrencyCode() << endl;
	}

public:
	static void ShowCurrencyCalculatorScreen()
	{
		
		char Continue = 'y';
		while (Continue == 'Y' || Continue == 'y')
		{
			system("cls");
			_DrawScreenHeader("\t Currency Calculator Screen");

			clsCurrency CurrencyFrom = _GetCurrency();
			clsCurrency CurrencyTo = _GetCurrency();


			float amountRate = _ReadAmountRate();
			_PrintCalculationResult(CurrencyFrom, CurrencyTo, amountRate);

			cout << "\nDo you want to perform another calculation? y/n? ";
			cin >> Continue;

		}
	}
};

