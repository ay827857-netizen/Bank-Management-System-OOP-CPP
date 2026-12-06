#pragma once
#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsSave.h"

class clsUpdateUserScreen : protected clsScreen
{
private:
	static 	void _PrintUserCard(clsUser User)
	{
		cout << "\nUser Card\n";
		cout << "_____________________________________________________\n\n";
		cout << "FirstName                     : " << User.FirstName << endl;
		cout << "LastName                      : " << User.LastName << endl;
		cout << "Fullname                      : " << User.FullName() << endl;
		cout << "Email                         : " << User.Email << endl;
		cout << "Phone                         : " << User.Phone << endl;
		cout << "UserName                      : " << User.Username << endl;
		cout << "Password                      : " << User.Password << endl;
		cout << "Permissions                   : " << User.Permissions << endl;
		cout << "_____________________________________________________\n";
	}

	static short _SetPermissions()
	{
		short Permission = 0;

		char PermissionChoice = 'N';


		cout << "\n\nDo you want to give full access? Y/N? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			return clsUser::eAll;

		cout << "\n\nDo you want to give access to: \n";


		cout << "\nShow Client List? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eListClient;

		cout << "\n\nAdd New Client? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eAddNewClient;


		cout << "\n\nDelete Client? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eDeleteClient;


		cout << "\n\nUpdate Client? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eUpdateClient;


		cout << "\n\nFind Client? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eFindClient;



		cout << "\n\nTrasactions? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eTransactions;


		cout << "\n\nManage Users? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eManageUsers;



		cout << "\n\nShow Login Register? Y/N ? ";
		cin >> PermissionChoice;
		if (toupper(PermissionChoice) == 'Y')
			Permission += clsUser::eShowLoginRegister;

		return Permission;
	}

	static void _ReadUserInfo(clsUser& User)
	{
		cout << "\nEnter FirstName: ";
		User.FirstName = clsInputValidate::Readstring();

		cout << "\nEnter LastName: ";
		User.LastName = clsInputValidate::Readstring();

		cout << "\nEnter Email: ";
		User.Email = clsInputValidate::Readstring();

		cout << "\nEnter Phone: ";
		User.Phone = clsInputValidate::Readstring();

		cout << "\nEnter Password: ";
		User.Password = clsInputValidate::Readstring();

		User.Permissions = _SetPermissions();

	}



public:
	static void ShowUpdateUserScreen()
	{
		_DrawScreenHeader("\t\tUpdate User Screen");

		cout << "\nPlease enter Username: ";
		string Username = clsInputValidate::Readstring();
		while (!clsUser::IsUserExsit(Username))
		{
			cout << "\nUser not found, choose another one: ";
			Username = clsInputValidate::Readstring();
		}

		clsUser User = clsUser::FindUser(Username);

		_PrintUserCard(User);
		cout << "\nAre you sure you want to update this user? Y/N? ";
		char answer = 'n';
		cin >> answer;
		if (answer == 'Y' || answer == 'y')
		{
			cout << "\nUpdate User Info\n";
			cout << "________________________\n";
			_ReadUserInfo(User);
			cout << "\nUser Updated Successfully :-)\n";
		}
		else
		{
			cout << "\nUser was not updated.\n";
			return;
		}

		_PrintUserCard(User);
		clsSave::Save(User);


	}
};

