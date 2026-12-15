#include <iostream>
#include <string>
#include <cmath>
#include <limits>
using namespace std;

int ReadNumber(string Message, string ErrorMessage = "Invalid Number, Please Try Again :-)")
{
	int Number;

	cout << " " << Message << ": ";
	cin >> Number;

	while (cin.fail() || Number < 0)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		cout << ErrorMessage << endl;
		cout << Message << ": ";
		cin >> Number;
	}

	return Number;
}

static int ReadNumberBetween(int From, int To, string Message)
{
	int Number;

	Number = ReadNumber(Message);

	while (Number < From || Number > To)
	{
		cout << "Invalid Number! Please Enter a Number Between " << From << " and " << To << "." << endl;
		Number = ReadNumber(Message);
	}

	return Number;
}

struct stDate
{
	int Year, Month, Day;
};

enum enDayOfWeek
{
	Sunday = 0,
	Monday,
	Tuesday,
	Wednesday,
	Thursday,
	Friday,
	Saturday
};

int GetDayOfWeek(stDate date)
{
	int a = abs((14 - date.Month) / 12);
	int y = date.Year - a;
	int m = date.Month + 12 * a - 2;

	return ((date.Day + y + abs(y / 4) - abs(y / 100) + abs(y / 400) + abs((31 * m) / 12)) % 7);
}

string GetDayOfWeekName(int dayOfWeek)
{
	if (dayOfWeek < 0 || dayOfWeek > 6)
		return "Unknown Day!!";

	string DaysOfWeekNames[7] =
			{
					"Sunday",
					"Monday",
					"Tuesday",
					"Wednesday",
					"Thursday",
					"Friday",
					"Saturday"};

	return DaysOfWeekNames[dayOfWeek];
}

string GetDateString(stDate date)
{
	return to_string(date.Day) + "/" + to_string(date.Month) + "/" + to_string(date.Year);
}

bool IsLeapYear(int year)
{
	return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
}

int NumberOfDaysInAMonth(int year, int month)
{
	if (month < 1 || month > 12)
		return 0;

	const int DaysInMonth[12] = {
			31, 28, 31, 30, 31, 30,
			31, 31, 30, 31, 30, 31};

	return month == 2 ? (IsLeapYear(year) ? 29 : 28) : DaysInMonth[month - 1];
}

bool IsValidDay(stDate date)
{
	return (date.Day >= 1 && date.Day <= NumberOfDaysInAMonth(date.Year, date.Month));
}

stDate ReadDate()
{
	stDate date;

	date.Year = ReadNumberBetween(1, 9999, "Please Enter a Year");
	date.Month = ReadNumberBetween(1, 12, "Please Enter a Month");
	date.Day = ReadNumberBetween(1, 31, "Please Enter a Day");

	while (!IsValidDay(date))
	{
		cout << " [!] Invalid Day! Please Enter a Valid One!!" << endl;
		date.Day = ReadNumberBetween(1, 31, "Please Enter a Day");
	}

	return date;
}

void PrintDayInfo(stDate date)
{
	int dayOfWeek = GetDayOfWeek(date);

	cout << "\n==================================" << endl;
	cout << "Date      : " << GetDateString(date) << endl;
	cout << "Day Order : " << dayOfWeek << endl;
	cout << "Day Name  : " << GetDayOfWeekName(dayOfWeek) << endl;
	cout << "==================================" << endl;
}

int main()
{
	// Normal Dates
	PrintDayInfo({2026, 12, 15}); // Tuesday
	PrintDayInfo({2025, 1, 1});		// Wednesday
	PrintDayInfo({2024, 6, 15});	// Saturday

	// Leap Year Tests
	PrintDayInfo({2024, 2, 29}); // Thursday
	PrintDayInfo({2000, 2, 29}); // Tuesday

	// Non-Leap Year Tests
	PrintDayInfo({1900, 2, 28}); // Wednesday
	PrintDayInfo({2023, 2, 28}); // Tuesday

	// Month Boundaries
	PrintDayInfo({2025, 12, 31}); // Wednesday
	PrintDayInfo({2026, 1, 1});		// Thursday

	// Year Boundaries
	PrintDayInfo({1999, 12, 31}); // Friday
	PrintDayInfo({2000, 1, 1});		// Saturday

	cout << "\n\n==============\n"
			 << endl;

	stDate date = ReadDate();
	PrintDayInfo(date);
}