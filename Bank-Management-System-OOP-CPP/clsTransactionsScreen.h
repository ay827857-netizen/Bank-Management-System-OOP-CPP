#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

class clsTransactionsScreen : protected clsScreen
{
private:

    enum enTransactionMenuOption
    {
        eDeposit = 1, eWithdraw = 2, eTotalBalances = 3, eTransfer = 4, 
        eTransferLog = 5, eMainMenu = 6
    };

	static short _ReadTransactionMenuOption()
	{
		cout << setw(37) << left << " " << "Choose what do you want [1 - 6] ? ";
		short Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter number between 1 to 6? ");
		return Choice;
	}

    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _GoBackToTransactionsMenu()
    {
        cout << setw(37) << left << " " 
            << "\n\tPress any key to go back to Transactions Menu ... \n";
        system("pause>0");
        ShowTransactionsScreen();
    }

    static void _ShowWithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _ShowTotalBalances()
    {
        clsTotalBalancesScreen::ShowTotalBalancesScreen();
    }


    static void _ShowTransferScreen()
    {
        clsTransferScreen::ShowTransferScreen();
    }


    static void _ShowTransferLogScreen()
    {
        clsTransferLogScreen::ShowTransferLogScreen();
    }

    static void _PerformTransactionMenuOption(enTransactionMenuOption Transaction)
    {
        switch (Transaction)
        {
        case enTransactionMenuOption::eDeposit:
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenu();
            break;


        case enTransactionMenuOption::eWithdraw:
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenu();
            break;

            

        case enTransactionMenuOption::eTotalBalances:
            system("cls");
            _ShowTotalBalances();
            _GoBackToTransactionsMenu();
            break;



        case enTransactionMenuOption::eTransfer:
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenu();
            break;



        case enTransactionMenuOption::eTransferLog:
            system("cls");
            _ShowTransferLogScreen();
            _GoBackToTransactionsMenu();
            break;


        case enTransactionMenuOption::eMainMenu:
            system("cls");
            return;
        }
    }

public:
    static void ShowTransactionsScreen()
    {
        if (!CheckAccessRights(clsUser::eTransactions))
            return;

        system("cls");
        _DrawScreenHeader("\t\tTransactions Screen");

        cout << setw(37) << left << " " << "============================================\n";
        cout << setw(37) << left << " " << "\t\tTransactions Menu \n";
        cout << setw(37) << left << " " << "============================================\n";
        cout << setw(37) << left << " " << "[1] Deposit.\n";
        cout << setw(37) << left << " " << "[2] Withdraw.\n";
        cout << setw(37) << left << " " << "[3] Total Balances.\n";
        cout << setw(37) << left << " " << "[4] Transfer.\n";
        cout << setw(37) << left << " " << "[5] Transfer Log.\n";
        cout << setw(37) << left << " " << "[6] Main Menu.\n";
        cout << setw(37) << left << " " << "============================================\n";
        _PerformTransactionMenuOption((enTransactionMenuOption)_ReadTransactionMenuOption());

    }
};

