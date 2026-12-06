#pragma once
#pragma warning(disable: 4996)
#include <iostream>
#include <string>
#include "clsString.h"
#include <ctime>
using namespace std;
class clsDate
{
	short _Day;
	short _Month;
	short _Year;


	clsDate GetSystemDate()
	{
		time_t TIME = time(0);

		tm* LocalTime = localtime(&TIME);

		_Year = LocalTime->tm_year + 1900;
		_Month = LocalTime->tm_mon + 1;
		_Day = LocalTime->tm_mday;

		return *this;
	}


public:

	clsDate()
	{
		*this = GetSystemDate();
	}


	static string GetSystemDateTimeString()
	{
		time_t TIME = time(0);

		tm* LocalTime = localtime(&TIME);

		return to_string(LocalTime->tm_mday) + "/"
			+ to_string(LocalTime->tm_mon + 1) + "/" +
			 to_string(LocalTime->tm_year + 1900) + 
			" - " + to_string(LocalTime->tm_hour) + ":" + to_string(LocalTime->tm_min)
			+ ":" + to_string(LocalTime->tm_sec);
	}

	clsDate(string Date)
	{
		*this = ConvertStringDateToDate(Date);
	}


	clsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}

	void SetDay(short Day) { _Day = Day; }

	short GetDay() { return _Day; }


	void SetMonth(short Month) { _Month = Month; }

	short GetMonth() { return _Month; }


	void SetYear(short Year) { _Year = Year; }

	short GetYear() { return _Year; }

	__declspec(property(get = GetDay, put = SetDay)) short Day;

	__declspec(property(get = GetMonth, put = SetMonth)) short Month;


	__declspec(property(get = GetYear, put = SetYear)) short Year;


	void Print()
	{
		cout << _Day << "/" << _Month << "/" << _Year << endl;
	}



	clsDate ConvertStringDateToDate(string StringDate)
	{
		vector<string>vDate = clsString::Split(StringDate, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);

		return *this;
	}


	static bool IsLeapYear(short Year)
	{
		return ((Year % 400 == 0) || ((Year % 4 == 0) && (Year % 100 != 0)));
	}

	bool IsLeapYear()
	{
		return IsLeapYear(_Year);
	}

	static short HowManyDaysInMonth(short Year, short Month)
	{
		if (Month < 1 || Month > 12)
			return 0;

		short NumOfDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return (Month == 2) ? (IsLeapYear(Year) ? 29 : 28) : NumOfDays[Month - 1];
	}

	short HowManyDaysInMonth()
	{
		return HowManyDaysInMonth(_Year, _Month);
	}


	static short HowManyHoursInMonth(short Year, short Month)
	{
		return HowManyDaysInMonth(Year, Month) * 24;
	}


	short HowManyHoursInMonth()
	{
		return HowManyHoursInMonth(_Year, _Month);
	}


	static int HowManyMinutesInMonth(short Year, short Month)
	{
		return HowManyHoursInMonth(Year, Month) * 60;
	}

	int HowManyMinutesInMonth()
	{
		return HowManyMinutesInMonth(_Year, _Month);
	}


	static int HowManySecondsInMonth(short Year, short Month)
	{
		return HowManyMinutesInMonth(Year, Month) * 60;
	}


	int HowManySecondsInMonth()
	{
		return HowManySecondsInMonth(_Year, _Month);
	}

	static short HowManyDaysInYear(short Year)
	{
		return (IsLeapYear(Year)) ? 366 : 365;
	}

	short HowManyDaysInYear()
	{
		return HowManyDaysInYear(_Year);
	}

	static short HowManyHoursInYear(short Year)
	{
		return HowManyDaysInYear(Year) * 24;
	}

	short HowManyHoursInYear()
	{
		return HowManyHoursInYear(_Year);
	}


	static int HowManyMinutesInYear(short Year)
	{
		return HowManyHoursInYear(Year) * 60;
	}


	int HowManyMinutesInYear()
	{
		return HowManyMinutesInYear(_Year);
	}


	static int HowManySecondsInYear(short Year)
	{
		return HowManyMinutesInYear(Year) * 60;
	}


	int HowManySecondsInYear()
	{
		return HowManySecondsInYear(_Year);
	}


	static string DateInString(short day, short Month, short Year)
	{
		return to_string(day) + "/" + to_string(Month) + "/" + to_string(Year);
	}

	string DateInString()
	{
		return DateInString(_Day, _Month, _Year);
	}

	static string DateToString(clsDate Date)
	{
		return DateInString(Date.Day, Date.Month, Date.Year);
	}

	static short DayOfWeekOrder(short Day, short Month, short Year)
	{
		if (Day < 1 || Day > 31)
			return 0;

		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month + 12 * a - 2;

		return  (Day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;

	}


	short DayOfWeekOrder()
	{
		return DayOfWeekOrder(_Day, _Month, _Year);
	}


	static short DayOfWeekOrder(clsDate Date)
	{
		return DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
	}


	static bool IsLastDayInMonth(clsDate Date)
	{
		return Date.Day == HowManyDaysInMonth(Date.Year, Date.Month);
	}


	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(short Month)
	{
		return Month == 12;
	}


	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(_Month);
	}


	static clsDate AddOneDay(clsDate& Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date.Month))
			{
				Date.Month = 1;
				Date.Year++;
			}

			else
			{
				Date.Month++;
			}

			Date.Day = 1;
		}

		else
			Date.Day++;


		return Date;
	}


	void AddOneDay()
	{
		AddOneDay(*this);
	}

	static  clsDate IncreaseDateByXDays(clsDate& Date, short NumOfDays)
	{
		for (short i = 0; i < NumOfDays; i++)
		{
			Date = AddOneDay(Date);
		}
		return Date;
	}


	void IncreaseDateByXDays(short NumofDays)
	{
		IncreaseDateByXDays(*this, NumofDays);
	}


	static clsDate AddOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
		{
			Date = AddOneDay(Date);
		}
		return Date;
	}


	void AddOneWeek()
	{
		AddOneWeek(*this);
	}


	static clsDate IncreaseDateByXWeeks(clsDate& Date, short NumOfWeeks)
	{
		for (short i = 0; i < NumOfWeeks; i++)
		{
			Date = AddOneWeek(Date);
		}

		return Date;
	}


	void IncreaseDateByXWeeks(short NumOfWeeks)
	{
		IncreaseDateByXWeeks(*this, NumOfWeeks);
	}


	static clsDate AddOneMonth(clsDate& Date)
	{

		if (Date.Month == 12)
		{
			Date.Month = 1;
			Date.Year++;
		}

		else
			Date.Month++;

		short NumOfDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumOfDays < Date.Day)
		{
			Date.Day = NumOfDays;
		}


		return Date;
	}


	void AddOneMonth()
	{
		AddOneMonth(*this);
	}


	static  clsDate IncreaseDateByXMonths(clsDate& Date, short NumofMonths)
	{
		for (short i = 0; i < NumofMonths; i++)
		{
			Date = AddOneMonth(Date);
		}

		return Date;
	}


	void IncreaseDateByXMonths(short NumofMonths)
	{
		IncreaseDateByXMonths(*this, NumofMonths);
	}


	static clsDate AddOneYear(clsDate& Date)
	{
		Date.Year++;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void AddOneYear()
	{
		AddOneYear(*this);
	}


	static clsDate IncreaseDateByXYears(clsDate& Date, short NumofYears)
	{
		Date.Year += NumofYears;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void IncreaseDateByXYears(short NumofYears)
	{
		IncreaseDateByXYears(*this, NumofYears);
	}


	static clsDate AddOneDecade(clsDate& Date)
	{
		Date.Year += 10;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void AddOneDecade()
	{
		AddOneDecade(*this);
	}


	static clsDate IncreaseDateByXDecades(clsDate& Date, short NumofDecades)
	{
		Date.Year += NumofDecades * 10;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}
		return Date;
	}


	void IncreaseDateByXDecades(short NumofDecades)
	{
		IncreaseDateByXDecades(*this, NumofDecades);
	}


	static  clsDate AddOneCentury(clsDate& Date)
	{
		Date.Year += 100;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}
		return Date;
	}


	void AddOneCentury()
	{
		AddOneCentury(*this);
	}


	static  clsDate AddOneMillennium(clsDate& Date)
	{
		Date.Year += 1000;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void AddOneMillennium()
	{
		AddOneMillennium(*this);
	}


	static clsDate DecreaseOneDay(clsDate& Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Month = 12;
				Date.Year--;
				Date.Day = 31;
			}

			else
			{
				Date.Month--;
				Date.Day = HowManyDaysInMonth(Date.Year, Date.Month);
			}


		}

		else
			Date.Day--;

		return Date;
	}


	void DecreaseOneDay()
	{
		DecreaseOneDay(*this);
	}


	static clsDate DecreaseDateByXDays(clsDate& Date, short NumOfDays)
	{
		for (short i = 0; i < NumOfDays; i++)
		{
			Date = DecreaseOneDay(Date);
		}
		return Date;
	}


	void DecreaseDateByXDays(short NumOfDays)
	{
		DecreaseDateByXDays(*this, NumOfDays);
	}


	static  clsDate DecreaseOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
		{
			Date = DecreaseOneDay(Date);
		}
		return Date;
	}

	void DecreaseOneWeek()
	{
		DecreaseOneWeek(*this);
	}


	static  clsDate DecreaseDateByXWeeks(clsDate& Date, short NumOfWeeks)
	{
		for (short i = 0; i < NumOfWeeks; i++)
		{
			Date = DecreaseOneWeek(Date);
		}

		return Date;
	}


	void DecreaseDateByXWeeks(short NumOfWeeks)
	{
		DecreaseDateByXWeeks(*this, NumOfWeeks);
	}


	static clsDate DecreaseOneMonth(clsDate& Date)
	{

		if (Date.Month == 1)
		{
			Date.Month = 12;
			Date.Year--;
		}

		else
			Date.Month--;

		short NumOfDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumOfDays < Date.Day)
		{
			Date.Day = NumOfDays;
		}


		return Date;
	}

	void DecreaseOneMonth()
	{
		DecreaseOneMonth(*this);
	}


	static   clsDate DecreaseDateByXMonths(clsDate& Date, short NumofMonths)
	{
		for (short i = 0; i < NumofMonths; i++)
		{
			Date = DecreaseOneMonth(Date);
		}

		return Date;
	}


	void DecreaseDateByXMonths(short NumofMonths)
	{
		DecreaseDateByXMonths(*this, NumofMonths);
	}


	static  clsDate DecreaseOneYear(clsDate& Date)
	{
		Date.Year--;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void DecreaseOneYear()
	{
		DecreaseOneYear(*this);
	}


	static clsDate DecreaseDateByXYears(clsDate& Date, short NumofYears)
	{
		Date.Year -= NumofYears;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void DecreaseDateByXYears(short NumofYears)
	{
		DecreaseDateByXYears(*this, NumofYears);
	}

	static clsDate DecreaseOneDecade(clsDate& Date)
	{
		Date.Year -= 10;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void DecreaseOneDecade()
	{
		DecreaseOneDecade(*this);
	}


	static clsDate DecreaseDateByXDecades(clsDate& Date, short NumofDecades)
	{
		Date.Year -= NumofDecades * 10;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}
		return Date;
	}

	void DecreaseDateByXDecades(short NumofDecades)
	{
		DecreaseDateByXDecades(*this, NumofDecades);
	}


	static  clsDate DecreaseOneCentury(clsDate& Date)
	{
		Date.Year -= 100;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}
		return Date;
	}

	void DecreaseOneCentury()
	{
		DecreaseOneCentury(*this);
	}



	static clsDate DecreaseOneMillennium(clsDate& Date)
	{
		Date.Year -= 1000;

		short NumofDays = HowManyDaysInMonth(Date.Year, Date.Month);

		if (NumofDays < Date.Day)
		{
			Date.Day = NumofDays;
		}

		return Date;
	}


	void DecreaseOneMillennium()
	{
		DecreaseOneMillennium(*this);
	}


	static void SwapDates(clsDate& Date1, clsDate& Date2)
	{
		clsDate TempDate;

		TempDate.Day = Date1.Day;
		TempDate.Month = Date1.Month;
		TempDate.Year = Date1.Year;

		Date1.Day = Date2.Day;
		Date1.Month = Date2.Month;
		Date1.Year = Date2.Year;



		Date2.Day = TempDate.Day;
		Date2.Month = TempDate.Month;
		Date2.Year = TempDate.Year;

	}

	static bool IsDateBeforeDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1.Year < Date2.Year) ? true : ((Date1.Year ==
			Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month ==
				Date2.Month ? Date1.Day < Date2.Day : false)) : false);
	}


	bool IsDateBeforeDate2(clsDate Date2)
	{
		return IsDateBeforeDate2(*this, Date2);
	}


	static int GetDifferenceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
	{
		int NumOfDays = 0;
		short SwapFlag = 1;

		if (!IsDateBeforeDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			SwapFlag = -1;
		}


		while (IsDateBeforeDate2(Date1, Date2))
		{
			NumOfDays++;
			Date1 = AddOneDay(Date1);
		}

		return IncludeEndDay ? ++NumOfDays * SwapFlag : NumOfDays * SwapFlag;
	}


	int GetDifferenceInDays(clsDate Date2, bool IncludeEndDay = false)
	{
		return GetDifferenceInDays(*this, Date2);
	}


	static bool IsDateEqualDate2(clsDate Date1, clsDate Date2)
	{
		return Date1.Day == Date2.Day && Date1.Month == Date2.Month && Date1.Year == Date2.Year;
	}


	bool IsDateEqualDate2(clsDate Date2)
	{
		return IsDateEqualDate2(*this, Date2);
	}

	static bool IsValidDate(clsDate Date)
	{
		short MonthDays = HowManyDaysInMonth(Date.Year, Date.Month);

		return (Date.Year >= 1000) &&
			(Date.Month >= 1 && Date.Month <= 12) &&
			(Date.Day >= 1 && Date.Day <= MonthDays);
	}


	bool IsValidDate()
	{
		return IsValidDate(*this);
	}


	static bool IsEndOfWeek(clsDate Date)
	{
		return DayOfWeekOrder(Date) == 6;
	}

	bool IsEndOfWeek()
	{
		return IsEndOfWeek(*this);

	}


	static  bool IsWeekEnd(clsDate Date)
	{
		short DayIndex = DayOfWeekOrder(Date);
		return (DayIndex == 5 || DayIndex == 6);
	}

	bool IsWeekEnd()
	{
		return IsWeekEnd(*this);
	}


	static bool IsBusinessDay(clsDate Date)
	{
		return  !IsWeekEnd(Date);
	}


	bool IsBusinessDay()
	{
		return IsBusinessDay(*this);
	}


	static bool IsDateAfterDate2(clsDate Date1, clsDate Date2)
	{
		return !(IsDateBeforeDate2(Date1, Date2))
			&& !IsDateEqualDate2(Date1, Date2);
	}


	bool IsDateAfterDate2(clsDate Date2)
	{
		return IsDateAfterDate2(*this, Date2);
	}


	static short DaysUntilTheEndOfWeek(clsDate Date)
	{
		return 6 - DayOfWeekOrder(Date);
	}


	short DaysUntilTheEndOfWeek()
	{
		return DaysUntilTheEndOfWeek(*this);
	}


	static short DaysUntillTheEndOfMonth(clsDate Date)
	{
		return HowManyDaysInMonth(Date.Year, Date.Month) - Date.Day + 1;
	}


	short DaysUntillTheEndOfMonth()
	{
		return DaysUntillTheEndOfMonth(*this);
	}

	static short DaysUntillTheEndOfYear(clsDate Date)
	{
		clsDate EndOfYearDate;

		EndOfYearDate.Year = Date.Year;
		EndOfYearDate.Day = 31;
		EndOfYearDate.Month = 12;

		return GetDifferenceInDays(Date, EndOfYearDate, true);
	}


	short DaysUntillTheEndOfYear()
	{
		return DaysUntillTheEndOfYear(*this);
	}



	static  short CalculateVacationDays(clsDate Date1, clsDate Date2)
	{
		short VDays = 0;

		while (IsDateBeforeDate2(Date1, Date2))
		{
			if (IsBusinessDay(Date1))
				VDays++;

			Date1 = AddOneDay(Date1);
		}

		return VDays;
	}

	short CalculateVacationDays(clsDate Date2)
	{
		return CalculateVacationDays(*this, Date2);
	}


	static clsDate CalculateVacations(clsDate& DateFrom, short NumofVacation)
	{
		short Days = 1;

		while (IsWeekEnd(DateFrom))
			DateFrom = AddOneDay(DateFrom);

		while (Days <= NumofVacation)
		{
			if (IsBusinessDay(DateFrom))
				Days++;

			DateFrom = AddOneDay(DateFrom);
		}

		while (IsWeekEnd(DateFrom))
			DateFrom = AddOneDay(DateFrom);


		return DateFrom;

	}


	void CalculateVacations(short NumofVacation)
	{
		CalculateVacations(*this, NumofVacation);
	}


	static short NumOfDaysFromTheBeginningOfTheYear(short Year, short Month, short Day)
	{
		short TotalDays = 0;

		for (short i = 1; i < Month; i++)
		{
			TotalDays += HowManyDaysInMonth(Year, i);
		}

		return TotalDays += Day;
	}


	short NumOfDaysFromTheBeginningOfTheYear()
	{
		return NumOfDaysFromTheBeginningOfTheYear(_Year, _Month, _Day);
	}


	static string MonthName(short Month)
	{
		string monthNames[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug"
		,"Sep","Oct","Nov","Dec" };

		return monthNames[Month - 1];
	}


	static void PrintCalendar(short Year, short Month)
	{
		string NameOfMonth = MonthName(Month);

		cout << "\n\n  _______________" << NameOfMonth << "_______________\n\n";
		printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		short CurrentIndex = DayOfWeekOrder(1, Month, Year);

		short NumOfDayInMonth = HowManyDaysInMonth(Year, Month);

		short i;
		for (i = 0; i < CurrentIndex; i++)
			cout << "     ";

		for (short j = 1; j <= NumOfDayInMonth; j++)
		{
			if (i == 7)
			{
				i = 0;
				cout << endl;
			}
			i++;
			printf("%5d", j);

		}
		cout << "\n  _________________________________\n\n";

	}


	void PrintCalendar()
	{
		PrintCalendar(_Year, _Month);
	}


	static void PrintYearCalendar(short Year)
	{
		cout << "\n__________________________________\n\n";
		printf("\tCalendar - %d\n\n", Year);
		cout << "__________________________________\n";

		for (short i = 1; i <= 12; i++)
		{
			PrintCalendar(Year, i);
		}
	}


	void PrintYearCalendar()
	{
		PrintYearCalendar(_Year);
	}

};