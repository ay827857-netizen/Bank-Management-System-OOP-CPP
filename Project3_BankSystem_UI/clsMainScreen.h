#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsClientListScreen.h"
#include "clsInputValidate.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"  
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchange.h";
#include "Global.h"

using namespace std;


class clsMainScreen : protected clsScreen
{
private:
	enum enMainMenuOptions
	{
		eListClient = 1, eAddNewClient = 2, eDeleteClient = 3,
		eUpdateClient = 4, eFindClient = 5, eTransactionsMenu = 6,
		eManageUsers = 7, eLoginRegister = 8, eCurrencyExchange = 9,
		eExit = 10
	};

	static short _ReadMainMenuOption()
	{
		cout << setw(37) << left<<" " << "Choose what do you want [1 - 10] ? ";
		short Choice = clsInputValidate::ReadIntNumberBetween(1, 10, "Enter number between 1 to 10? ");
		return Choice;
	}


	static void _PerformMainMenuOption(enMainMenuOptions Option)
	{
		switch (Option)
		{
		case eListClient:
			system("cls");
			_ShowClientListScreen();
			_GoBackToMainMenu();
			break;



		case eAddNewClient:
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMenu();
			break;


		case eDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenu();
			break;



		case eUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenu();
			break;



		case eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenu();
			break;


		case eTransactionsMenu:
			system("cls");
			_ShowTransactionMenuScreen();
			_GoBackToMainMenu();
			break;


		case eManageUsers:
			system("cls");
			_ShowManageUsersMenuScreen();
			_GoBackToMainMenu();
			break;


		case eLoginRegister:
			system("cls");
			_ShowLoginRegisterScreen();
			_GoBackToMainMenu();
			break;



		case eCurrencyExchange:
			system("cls");
			_ShowCurrenciesExchangeScreen();
			_GoBackToMainMenu();
			break;


		case eExit:
			system("cls");
			_Logout();
			break;

		}

		
	}

	static void _ShowClientListScreen()
	{
		clsClientListScreen::ShowClientLists();
	}

	static void _ShowDeleteClientScreen()
	{
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}


	static void _ShowUpdateClientScreen()
	{
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}


	static void _ShowFindClientScreen()
	{
		clsFindClientScreen::ShowFindClientScreen();
	}




	static void _GoBackToMainMenu()
	{
		cout <<setw(37)<<left<<" "<< "\n\tPress any key to go back to Main Menu ... \n";
		system("Pause > 0");
		ShowMainMenu();
	}


	static void _ShowAddNewClientScreen()
	{
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}


	static void _ShowTransactionMenuScreen()
	{
		clsTransactionsScreen::ShowTransactionsScreen();
	}


	static void _ShowManageUsersMenuScreen()
	{
		clsManageUsersScreen::ShowManageUsersScreen();
	}

	static void _Logout()
	{
		CurrentUser = clsUser::FindUser("", "");	
	}



	static void _ShowLoginRegisterScreen()
	{
		clsLoginRegisterScreen::ShowLoginRegister();
	}


	static void _ShowCurrenciesExchangeScreen()
	{
		clsCurrencyExchange::ShowCurrenciesExchangeMenu();
	}

public:

	static void ShowMainMenu()
	{
		system("cls");
		_DrawScreenHeader("\t\tMain Screen");

        cout<<setw(37) << left<<" " <<"============================================\n";
        cout<<	setw(37) << left<<" " <<"\t\tMain Menu \n\n";
        cout<<	setw(37) << left<<" " <<"============================================\n";
        cout<<	setw(37) << left<<" " <<"[1] Show Client List.\n";
        cout<<	setw(37) << left<<" " <<"[2] Add New Client.\n";
        cout<<	setw(37) << left<<" " <<"[3] Delete Client.\n";
        cout<<	setw(37) << left<<" " <<"[4] Update Client.\n";
        cout<<	setw(37) << left<<" " <<"[5] Find Client.\n";
        cout<<	setw(37) << left<<" " <<"[6] Transactions.\n";
        cout<<	setw(37) << left<<" " <<"[7] Manage Users.\n";
		cout<<	setw(37) << left<<" " <<"[8] Login Register.\n";
		cout << setw(37) << left<< " "<<"[9] Currency Exchange.\n";
        cout<<	setw(37) << left<<" " <<"[10] Logout.\n";
        cout<<	setw(37) << left<<" " <<"============================================\n";
       	_PerformMainMenuOption((enMainMenuOptions)_ReadMainMenuOption());
	}
};

