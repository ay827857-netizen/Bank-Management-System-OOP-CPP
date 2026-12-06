#pragma once
#include <iostream>
#include <iomanip>
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsListCurrenciesScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

class clsCurrencyExchange : protected clsScreen
{
private:
	enum enCurrencyExchangeMenu {eListCurrencies = 1, eFindCurrency = 2,
	eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenu = 5};

	static short _ReadCurrencyExchangeMenuOptions()
	{
		cout << setw(37) << left << " " << "Choose what do you want [1 - 5] ? ";
		short Choice = clsInputValidate::ReadIntNumberBetween(1, 5, "Enter number between 1 to 5? ");
		return Choice;
	}


	static void _ShowListCurrenciesScreen()
	{
		clsListCurrenciesScreen::ShowListCurrenciesScreen();
	}

	static void _ShowFindCurrencyScreen()
	{
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
	}


	static void _ShowUpdateRateScreen()
	{
		clsUpdateRateScreen::ShowUpdateRateScreen();
	}


	static void _ShowCurrencyCalculatorScreen()
	{
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

	
	static void _GoBackToCurrenciesMenu()
	{
		cout << "\n\n\tPress Any Key To Go Back To Currencies Menu ... \n";
		system("pause > 0");
		ShowCurrenciesExchangeMenu();
	}

	static void _PerformCurrencyExchangeMenuOptions(enCurrencyExchangeMenu Choice)
	{
		switch (Choice)
		{
		case enCurrencyExchangeMenu::eListCurrencies:
		{
			system("cls");
			_ShowListCurrenciesScreen();
			_GoBackToCurrenciesMenu();
			break;
		}


		case enCurrencyExchangeMenu::eFindCurrency:
		{
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToCurrenciesMenu();
			break;
		}

		case enCurrencyExchangeMenu::eUpdateRate:
		{
			system("cls");
			_ShowUpdateRateScreen();
			_GoBackToCurrenciesMenu();
			break;
		}

		case enCurrencyExchangeMenu::eCurrencyCalculator:
		{
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrenciesMenu();
			break;
		}

		case enCurrencyExchangeMenu::eMainMenu:
		{
			return;
		}
			
			
		}
	}


public:
	static void ShowCurrenciesExchangeMenu()
	{
		system("cls");
		_DrawScreenHeader("\t Currency Exchange Main Screen");

		cout << setw(37) << left << " " << "============================================\n";
		cout << setw(37) << left << " " << "\t\tCurrency Exchange Menu \n\n";
		cout << setw(37) << left << " " << "============================================\n";
		cout << setw(37) << left << " " << "[1] List Currencies.\n";
		cout << setw(37) << left << " " << "[2] Find Currency.\n";
		cout << setw(37) << left << " " << "[3] Update Rate.\n";
		cout << setw(37) << left << " " << "[4] Currency Calculator.\n";
		cout << setw(37) << left << " " << "[5] Main Menu.\n";
		cout << setw(37) << left << " " << "============================================\n";
		_PerformCurrencyExchangeMenuOptions((enCurrencyExchangeMenu)
			_ReadCurrencyExchangeMenuOptions());
	}
};

