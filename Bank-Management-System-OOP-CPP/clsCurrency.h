#pragma once
#include <iostream>
#include <fstream>
#include "clsString.h"

class clsCurrency
{
private:
	enum enMode {EmptyMode = 0, UpdateMode = 1};

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;
	enMode _Mode;


	static clsCurrency _ConvertLineToObject(string Line, string sipilt = "#//#")
	{
		vector<string> vString = clsString::Split(Line,sipilt);

		return clsCurrency(enMode::UpdateMode, vString[0], vString[1],
			vString[2], stof(vString[3]));
	}

	static string ConvertCurrencyObjToLine(clsCurrency Currency, string sipilt = "#//#")
	{
		string Line = Currency.Country() + sipilt;
		Line += Currency.CurrencyCode() + sipilt;
		Line += Currency.CurrencyName() + sipilt;
		Line += to_string(Currency.Rate());
		return Line;
	}


	static clsCurrency _GetEmptyCurrencyObj()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}


	static vector<clsCurrency> _LoadCurrenciesDataFromFile(string sipilt = "#//#")
	{
		vector<clsCurrency> vCurrencies;
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLineToObject(Line);
				vCurrencies.push_back(Currency);
			}

			MyFile.close();
		}
		return vCurrencies;
	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency> vCurrencies)
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);

		if (MyFile.is_open())
		{
			string Line;
			for (clsCurrency Currency : vCurrencies)
			{
				Line = ConvertCurrencyObjToLine(Currency);
				MyFile << Line << endl;
			}

			MyFile.close();
		}
	}

	 void _Update()
	{
		vector<clsCurrency> vCurrencies = _LoadCurrenciesDataFromFile();

		for (clsCurrency & Currency : vCurrencies)
		{
			if (Currency.CurrencyCode() == _CurrencyCode)
			{
				Currency = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(vCurrencies);
	}



public:
	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName,
		float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	string Country() { return _Country; }

	string CurrencyCode() { return _CurrencyCode; }

	string CurrencyName() { return _CurrencyName; }

	bool IsEmpty() { return _Mode == enMode::EmptyMode; }

	bool UpdateRate(float Rate)
	{
		if (Rate > 0)
		{
			_Rate = Rate;
			_Update();
			return true;
		}
		return false;
	}

	float Rate() { return _Rate; }


	static clsCurrency FindByCode(string Code)
	{
		Code = clsString::UpperAllLetters(Code);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency CurrencyRecord = _ConvertLineToObject(Line);

				if (CurrencyRecord.CurrencyCode() == Code)
				{
					MyFile.close();
					return CurrencyRecord;
				}
			}
			MyFile.close();
			
		}
		return _GetEmptyCurrencyObj();
	}


	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperAllLetters(Country);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency CurrencyRecord = _ConvertLineToObject(Line);

				if ((clsString::UpperAllLetters(CurrencyRecord.Country())) == Country)
				{
					MyFile.close();
					return CurrencyRecord;

				}
			}

			MyFile.close();
		}
		return _GetEmptyCurrencyObj();
	}

	static bool IsCurrencyExsits(string CurrencyCode)
	{
		clsCurrency Currency = FindByCode(CurrencyCode);

		return !Currency.IsEmpty();
	}


	static vector<clsCurrency> GetCurrenciesList()
	{
		vector<clsCurrency>vCurrenciesList = _LoadCurrenciesDataFromFile();
		return vCurrenciesList;
	}

	static vector <clsCurrency> GetAllUSDRates()
	{

		return _LoadCurrenciesDataFromFile();

	}


	float ConvertToUSD(float amount)
	{
		return amount / _Rate;
	}


	float ConvertToOtherCurrency(clsCurrency OtherCurrency, float amount)
	{
		return ConvertToUSD(amount) * OtherCurrency.Rate();
	}

};

