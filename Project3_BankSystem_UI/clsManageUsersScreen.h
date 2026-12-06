#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersScreen : protected clsScreen
{
private:
	enum enManageUsersMenuOptions
	{
		eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
		eUpdateUser = 4, eFindUser = 5, eMainMenu = 6
	};


	static short _ReadManageUsersMenuOption()
	{
		cout << setw(37) << left << " " << "Choose what do you want [1 - 6] ? ";
		short Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter number between 1 to 6? ");
		return Choice;
	}


	static void _GoBackToManageUsersMenu()
	{
		cout << setw(37) << left << " "
			<< "\n\tPress any key to go back to Manage Users Menu ... \n";
		system("pause>0");
		ShowManageUsersScreen();
	}

	static void _PerformManageUsersMenuOptions(enManageUsersMenuOptions Option)
	{
		switch (Option)
		{
		case enManageUsersMenuOptions::eListUsers:
		{
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenu();
			break;
		}

		case enManageUsersMenuOptions::eAddNewUser:
		{
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}



		case enManageUsersMenuOptions::eDeleteUser:
		{
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}


		case enManageUsersMenuOptions::eUpdateUser:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}



		case enManageUsersMenuOptions::eFindUser:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}


		case enManageUsersMenuOptions::eMainMenu:
		{
			return;
		}

		}
	}

	static void _ShowListUsersScreen()
	{
		clsUsersListScreen::ShowListUsers();
	}


	static void _ShowAddNewUserScreen()
	{
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteUserScreen()
	{
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}


	static void _ShowUpdateUserScreen()
	{
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}

	static void _ShowFindUserScreen()
	{
		clsFindUserScreen::ShowFindUserScreen();
	}

public:
	static void ShowManageUsersScreen()
	{
		if (!CheckAccessRights(clsUser::eManageUsers))
			return;

		system("cls");
		_DrawScreenHeader("\t\tManage Users Screen");

		cout << setw(37) << left << " " << "============================================\n";
		cout << setw(37) << left << " " << "\t\tManage Users Menu \n";
		cout << setw(37) << left << " " << "============================================\n";
		cout << setw(37) << left << " " << "[1] List Users.\n";
		cout << setw(37) << left << " " << "[2] Add New User.\n";
		cout << setw(37) << left << " " << "[3] Delete User.\n";
		cout << setw(37) << left << " " << "[4] Update User.\n";
		cout << setw(37) << left << " " << "[5] Find User.\n";
		cout << setw(37) << left << " " << "[6] Main Menu.\n";
		cout << setw(37) << left << " " << "============================================\n";
		_PerformManageUsersMenuOptions((enManageUsersMenuOptions)_ReadManageUsersMenuOption());
	}
};


