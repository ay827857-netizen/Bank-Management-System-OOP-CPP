#pragma once
#include <iostream>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
#include "clsInputValidate.h"

class clsUser : public clsPerson
{
private:

	enum enMode { EmptyMode = 0, UpdatedMode = 1, AddNewMode = 2 };

	string _Username;
	string _Password;
	int _Permission = 0;
	enMode _Mode;
	bool _MarkForDelete = false;


	static clsUser _ConvertLineToUserObject(string Line, string Delim = "#//#")
	{
		vector<string>vLines = clsString::Split(Line, Delim);
		return clsUser(UpdatedMode, vLines[0], vLines[1], vLines[2], vLines[3],
			vLines[4], clsString::DecryptText(vLines[5]), stoi(vLines[6]));
	}


	string _ConvertUserObjectToLine(clsUser User, string sipilt = "#//#")
	{
		string Line;

		Line = User.FirstName + sipilt;
		Line += User.LastName + sipilt;
		Line += User.Email + sipilt;
		Line += User.Phone + sipilt;
		Line += User.Username + sipilt;
		Line += clsString::EncryptText(User.Password) + sipilt;
		Line += to_string(User.Permissions);

		return Line;
	}


	struct stLoginRegisterRecord;

	static stLoginRegisterRecord _ConvertLineToRecordSt(string Line, string Delim = "#//#")
	{
		stLoginRegisterRecord Record;
		vector<string>vLines = clsString::Split(Line, Delim);
	
		Record.DateTime = vLines[0];
		Record.Username = vLines[1];
		Record.Password = clsString::DecryptText(vLines[2]);
		Record.Permissions = stoi(vLines[3]);
		return Record;
		
	}


	void _AddDataUserToFile(string FileName)
	{
		string DateLine = _ConvertUserObjectToLine(*this);

		fstream File;

		File.open(FileName, ios::out | ios::app);

		if (File.is_open())
		{
			File << DateLine << endl;
			File.close();
		}
	}


	void _AddNew()
	{
		_AddDataUserToFile("Users.txt");
	}

	static vector<clsUser> _LoadUsersDateFromFile(string FileName)
	{
		vector<clsUser> vUsers;
		fstream File;
		File.open(FileName, ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				vUsers.push_back(User);
			}

			File.close();

		}
		return vUsers;
	}


	void _SaveUsersDateToFile(vector<clsUser>& vUsers)
	{
		fstream File;
		File.open("Users.txt", ios::out);

		if (File.is_open())
		{
			string DataLine;

			for (clsUser& User : vUsers)
			{
				if (User._MarkForDelete == false)
				{
					DataLine = _ConvertUserObjectToLine(User);
					File << DataLine << endl;
				}
			}

			File.close();
		}
	}



	static clsUser _GetEmptyUserObject()
	{
		return clsUser(EmptyMode, "", "", "", "", "", "", 0);
	}


	void _Update()
	{
		vector<clsUser> vUsers = _LoadUsersDateFromFile("Users.txt");

		for (clsUser& User : vUsers)
		{
			if (User.Username == Username)
			{
				User = *this;
				break;
			}
		}
		_SaveUsersDateToFile(vUsers);
	}



	string _PrepareLoginRecord(string Sipilt = "#//#")
	{
		string Record = clsDate::GetSystemDateTimeString() + Sipilt;
		Record += Username + Sipilt;
		Record += clsString::EncryptText(Password) + Sipilt;
		Record += to_string(Permissions);
		return Record;
	}

public:


	enum enPermissions
	{
		eAll = -1, eListClient = 1, eAddNewClient = 2, eDeleteClient = 4,
		eUpdateClient = 8, eFindClient = 16, eTransactions = 32,
		eManageUsers = 64, eShowLoginRegister = 128
	};



	struct stLoginRegisterRecord
	{
		string DateTime;
		string Username;
		string Password;
		int Permissions = 0;
	};


	clsUser(enMode Mode, string Firstname, string Lastname, string Email, string Phone,
		string Username, string Password, int Permission):
		clsPerson(Firstname,Lastname,Email,Phone)
	{
		_Mode = Mode;
		_Username = Username;
		_Password = Password;
		_Permission = Permission;
	}

	void SetUsername(string Username) { _Username = Username; }

	string GetUsername() { return _Username; }

	__declspec(property(get = GetUsername, put = SetUsername))
		string Username;


	void SetPassword(string Password) { _Password = Password; }

	string GetPassword() { return _Password; }

	__declspec(property(get = GetPassword, put = SetPassword))
		string Password;

	void SetPermissions(int Permission) { _Permission = Permission; }

	int GetPermissions() { return _Permission; }


	__declspec(property(get = GetPermissions, put = SetPermissions))
		int Permissions;

	static clsUser FindUser(string Username)
	{
		fstream File;
		File.open("Users.txt", ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line, "#//#");
				if (User.Username == Username)
				{
					return User;
				}
			}

			File.close();
		}

		return _GetEmptyUserObject();
	}



	static clsUser FindUser(string Username, string Password)
	{
		fstream File;
		File.open("Users.txt", ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line, "#//#");
				if (User.Username == Username && User.Password == Password)
				{
					return User;
				}
			}

			File.close();
		}

		return _GetEmptyUserObject();
	}


	bool IsEmpty()
	{
		return _Mode == EmptyMode;
	}




	static bool IsUserExsit(string Username)
	{
		clsUser User = FindUser(Username);
		return !User.IsEmpty();
	}


	enum enSaveResult {
		svFailedEmptyUserObject = 0, svSuccesseded = 1,
		svFailedUsernameExsits = 2
	};



	void Delete()
	{

		vector<clsUser> vUsers = _LoadUsersDateFromFile("Users.txt");

		for (clsUser& User : vUsers)
		{
			if (User.Username == Username)
			{
				User._MarkForDelete = true;
				break;
			}
		}
		_SaveUsersDateToFile(vUsers);
		*this = _GetEmptyUserObject();
	}


	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return enSaveResult::svFailedEmptyUserObject;
			break;
		}

		case enMode::UpdatedMode:
		{
			_Update();

			return enSaveResult::svSuccesseded;
			break;

		}

		case enMode::AddNewMode:
		{
			if (IsUserExsit(Username))
				return svFailedUsernameExsits;
			else
			{
				_Mode = enMode::UpdatedMode;
				_AddNew();
				return enSaveResult::svSuccesseded;
				break;
			}
		}

		}
	}




	static clsUser GetAddNewUserObject(string Username)
	{
		return clsUser(AddNewMode, "", "", "", "", Username, "", 0);
	}

	static vector<clsUser> GetUsersList()
	{
		vector<clsUser> vUsers = _LoadUsersDateFromFile("Users.txt");
		return vUsers;
	}


	bool CheckAccessPermissions(enPermissions Permissions)
	{
		if (this->Permissions == enPermissions::eAll)
			return true;
		
		if ((this->Permissions & Permissions) == Permissions)
			return true;

		else
			return false;
	}


	void RegisterLogin()
	{
		fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::out | ios::app);

		string DateLine = _PrepareLoginRecord();

		if (MyFile.is_open())
		{
			MyFile << DateLine << endl;
			MyFile.close();
		}
	}



	static vector<stLoginRegisterRecord> GetLoginRegisterList()
	{
		vector<stLoginRegisterRecord> vLoginRegisterRecords;

		fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::in);
		string Line;
		stLoginRegisterRecord Record;
		if (MyFile.is_open())
		{
			while (getline(MyFile, Line))
			{
				Record = _ConvertLineToRecordSt(Line);
				vLoginRegisterRecords.push_back(Record);
			}
			MyFile.close();
		}
		return vLoginRegisterRecords;
	}
};

