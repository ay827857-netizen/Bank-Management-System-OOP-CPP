#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsUser.h"
using namespace std;


class clsSave
{
public:
	static void Save(clsBankClient& Client)
	{
		clsBankClient::enSaveResult SaveResult;
		SaveResult = Client.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::svFailedEmptyObject:
			cout << "\nError account was not saved because it's empty.\n";
			break;

		case clsBankClient::enSaveResult::svSuccesseded:
			cout << "\nSaved successfully.\n";
			break;


		case clsBankClient::enSaveResult::svFailedAccountNumberExsits:
			cout << "\nError account was not saved because account already in use\n";
			break;
		}
	}


	static void Save(clsUser& User)
	{
		clsUser::enSaveResult SaveResult;
		SaveResult = User.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::svFailedEmptyObject:
			cout << "\nError account was not saved because it's empty.\n";
			break;

		case clsBankClient::enSaveResult::svSuccesseded:
			cout << "\nSaved successfully.\n";
			break;


		case clsBankClient::enSaveResult::svFailedAccountNumberExsits:
			cout << "\nError account was not saved because account already in use\n";
			break;
		}
	}
};

