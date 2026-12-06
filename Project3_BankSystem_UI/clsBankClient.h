#pragma once
#include <iostream>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
#include "clsInputValidate.h"

class clsBankClient : public clsPerson
{
private:
	string _AccountNumber;
	string _PinCode;
	double _AccountBalance;
	bool _MarkForDelete = false;

	enum enMode { Empty = 0, Updated = 1, AddNew = 2 };

	enMode _Mode;

	bool _CheckBalance(double AccBalance)
	{
		return AccBalance >= 0;
	}


	void _SetAccountBalance(double AccBalance)
	{
		if (_CheckBalance(AccBalance))
			_AccountBalance = AccBalance;
	}


	static clsBankClient _ConvertLineToClientObject(string Line, string Delim = "#//#")
	{
		vector<string>vLines = clsString::Split(Line, Delim);
		return clsBankClient(Updated, vLines[0], vLines[1], vLines[2], vLines[3],
			vLines[4], vLines[5], stod(vLines[6]));
	}


	void _AddDataClientToFile(string FileName)
	{
		string DateLine = _ConvertClientObjectToLine(*this);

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
		_AddDataClientToFile("Clients.txt");
	}

	string _ConvertClientObjectToLine(clsBankClient Client, string sipilt = "#//#")
	{
		string Line;

		Line = Client.FirstName + sipilt;
		Line += Client.LastName + sipilt;
		Line += Client.Email + sipilt;
		Line += Client.Phone + sipilt;
		Line += Client.AccountNumbr() + sipilt;
		Line += Client.PinCode + sipilt;
		Line += to_string(Client.AccountBalance());

		return Line;
	}

	static vector<clsBankClient> _LoadClientDateFromFile(string FileName)
	{
		vector<clsBankClient> vClients;
		fstream File;
		File.open(FileName, ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				vClients.push_back(Client);
			}

			File.close();

		}
		return vClients;
	}

	void _SaveClientsDateToFile(vector<clsBankClient>& vClients)
	{
		fstream File;
		File.open("Clients.txt", ios::out);

		if (File.is_open())
		{
			string DataLine;

			for (clsBankClient& Client : vClients)
			{
				if (Client._MarkForDelete == false)
				{
					DataLine = _ConvertClientObjectToLine(Client);
					File << DataLine << endl;
				}
			}

			File.close();
		}
	}

	static clsBankClient _GetEmptyObject()
	{
		return clsBankClient(Empty, "", "", "", "", "", "", 0);
	}

	void _Update()
	{
		vector<clsBankClient> vClients = _LoadClientDateFromFile("Clients.txt");

		for (clsBankClient& Client : vClients)
		{
			if (Client.AccountNumbr() == AccountNumbr())
			{
				Client = *this;
				break;
			}
		}
		_SaveClientsDateToFile(vClients);
	}



	string _PrepareTransferLogRecord(double amount, clsBankClient DestinationClient, 
		string UserName, string sipit = "#//#")
	{
		string Line = clsDate::GetSystemDateTimeString() + sipit;
		Line += _AccountNumber + sipit;
		Line += DestinationClient.AccountNumbr() + sipit;
		Line += to_string(amount) + sipit;
		Line += to_string(_AccountBalance) + sipit;
		Line += to_string(DestinationClient.AccountBalance()) + sipit;
		Line += UserName;

		return Line;
	}


	void _RegisterTransferLog(double amount, clsBankClient DestinationClient, string Username)
	{
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			string Line = _PrepareTransferLogRecord(amount, DestinationClient, Username);
			MyFile << Line << endl;
			MyFile.close();
		}
	}


	struct stRegisterTransferLogRecord;

	static stRegisterTransferLogRecord _ConvertLineToTransferLog(string Line, string sipilt = "#//#")
	{
		vector<string>vLines = clsString::Split(Line, sipilt);
		stRegisterTransferLogRecord Record;
		Record.DateTime = vLines[0];
		Record.SrcAccNum = vLines[1];
		Record.DesAccNum = vLines[2];
		Record.Amount = stod(vLines[3]);
		Record.SrcBalance = stod(vLines[4]);
		Record.DesBalance = stod(vLines[5]);
		Record.Username = vLines[6];
		return Record;
	}

public:

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email,
		string PhoneNumber, string AccountNumber, string Pincode,
		double AccountBalance)
		:clsPerson(FirstName, LastName, Email, PhoneNumber)
	{
		_AccountNumber = AccountNumber;
		_PinCode = Pincode;
		_SetAccountBalance(AccountBalance);
		_Mode = Mode;
	}



	struct stRegisterTransferLogRecord
	{
		string DateTime;
		string SrcAccNum;
		string DesAccNum;
		string Username;
		double Amount = 0;
		double SrcBalance = 0;
		double DesBalance = 0;
	};

	string AccountNumbr() { return _AccountNumber; }



	void SetPinCode(string PinCode) { _PinCode = PinCode; }

	string GetPinCode() { return _PinCode; }

	__declspec(property(get = GetPinCode, put = SetPinCode))
		string PinCode;





	double AccountBalance() { return _AccountBalance; }



	static clsBankClient FindClient(string AccountNum)
	{
		fstream File;
		File.open("Clients.txt", ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line, "#//#");
				if (Client.AccountNumbr() == AccountNum)
				{
					return Client;
				}
			}

			File.close();
		}

		return _GetEmptyObject();
	}


	static clsBankClient FindClient(string AccountNum, string Pincode)
	{
		fstream File;
		File.open("Clients.txt", ios::in);
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if ((Client.AccountNumbr() == AccountNum)
					&& (Client.GetPinCode() == Pincode))
				{
					return Client;
				}
			}

			File.close();
		}

		return _GetEmptyObject();
	}

	bool IsEmpty()
	{
		return _Mode == Empty;
	}


	void Deposit(double amount)
	{
		_AccountBalance += amount;
		Save();
	}


	bool CheckBalance(double amount)
	{
		return _AccountBalance >= amount;
	}

	bool Withdraw(double amount)
	{
		if (CheckBalance(amount))
		{
			_AccountBalance -= amount;
			Save();
			return true;
			
		}
		
		return false;
	}


	bool Transfer(double amount, clsBankClient& ClientTo, string Username)
	{
		if (Withdraw(amount))
		{
			ClientTo.Deposit(amount);
			_RegisterTransferLog(amount, ClientTo, Username);
			return true;
			
		}
		
		return false;
	}

	static bool IsClientExsit(string AccountNum)
	{
		clsBankClient Client = FindClient(AccountNum);
		return !Client.IsEmpty();
	}

	enum enSaveResult {
		svFailedEmptyObject = 0, svSuccesseded = 1,
		svFailedAccountNumberExsits = 2
	};


	void Delete()
	{

		vector<clsBankClient> vClients = _LoadClientDateFromFile("Clients.txt");

		for (clsBankClient& Client : vClients)
		{
			if (Client.AccountNumbr() == AccountNumbr())
			{
				Client._MarkForDelete = true;
				break;
			}
		}
		_SaveClientsDateToFile(vClients);
		*this = _GetEmptyObject();
	}


	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::Empty:
		{
			return enSaveResult::svFailedEmptyObject;
			break;
		}

		case enMode::Updated:
		{
			_Update();

			return enSaveResult::svSuccesseded;
			break;

		}

		case enMode::AddNew:
		{
			if (IsClientExsit(AccountNumbr()))
				return svFailedAccountNumberExsits;
			else
			{
				_Mode = enMode::Updated;
				_AddNew();
				return enSaveResult::svSuccesseded;
				break;
			}
		}

		}
	}


	static clsBankClient GetAddNewClientObject(string AccNum)
	{
		return clsBankClient(AddNew, "", "", "", "", AccNum, "", 0.0);
	}

	static vector<clsBankClient> GetClientsList()
	{
		vector<clsBankClient> vClients = _LoadClientDateFromFile("Clients.txt");
		return vClients;
	}

	static double GetTotalBalance()
	{
		double TotalBalance = 0.0;
		vector<clsBankClient> vClient = GetClientsList();

		if (vClient.empty())
			return TotalBalance;
		else
		{
			for (clsBankClient& Client : vClient)
			{
				TotalBalance += Client.AccountBalance();
			}

		}
		return TotalBalance;

	}


	static vector< stRegisterTransferLogRecord> GetTransferRegisterList()
	{
		vector< stRegisterTransferLogRecord> vRecords;
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);
		string Line;
		stRegisterTransferLogRecord Record;

		if (MyFile.is_open())
		{
			while (getline(MyFile, Line))
			{
				Record = _ConvertLineToTransferLog(Line);
				vRecords.push_back(Record);
			}
			MyFile.close();
		}

		return vRecords;
	}

};
