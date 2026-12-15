#include <iostream>
#include <string>
#include <math.h>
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

int ReadNumberBetween(int From, int To, string Message)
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

string GetMonthShortName(int monthNumber)
{
	if (monthNumber < 1 || monthNumber > 12)
    return "Unknown Month!!";

	string Months[12] =
	{
		"Jan",
		"Feb",
		"Mar",
		"Apr",
		"May",
		"Jun",
		"Jul",
		"Aug",
		"Sep",
		"Oct",
		"Nov",
		"Dec"
	};

	return Months[monthNumber - 1];
}

int GetDayOfWeek(int year, int month, int day)
{
	int a = abs((14 - month) / 12);
	int y = year - a;
	int m = month + 12 * a - 2;

	return ((day + y + abs(y / 4) - abs(y / 100) + abs(y / 400) + abs((31 * m) / 12)) % 7);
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
		31, 31, 30, 31, 30, 31
	};

	return month == 2 ? (IsLeapYear(year) ? 29 : 28) : DaysInMonth[month - 1];
}


void PrintMonthCalendar(int year, int month)
{
	cout << "\n   _____________ " << GetMonthShortName(month) << " _____________\n" << endl;
	
	cout << "  Sun" << "  Mon" << "  Tue" << "  Wed" << "  Thu" << "  Fri" << "  Sat" << endl;

	int dayOrder = GetDayOfWeek(year, month, 1);
	int daysCount = NumberOfDaysInAMonth(year, month);

	int i = 0; 
	for (i = 0; i < dayOrder; i++)
		cout << "     ";

	for (int j = 1; j <= daysCount; j++)
	{
		printf("%5d", j);

		if (++i == 7)
		{
			i = 0;
			cout << endl;
		}
	}

	cout << "\n   _______________________________" << endl;
}


void PrintYearCalendar(int year)
{

	cout << "\n------------------------------------------" << endl;
	cout << "              Calendar - " << to_string(year) << endl;
	cout << "------------------------------------------" << endl;


	for (int i = 1; i <= 12; i++)
		PrintMonthCalendar(year, i);
}

int main()
{
	PrintYearCalendar(ReadNumberBetween(1, 9999, "Please Enter a Year"));
}