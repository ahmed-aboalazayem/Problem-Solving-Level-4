#include <iostream>
#include <limits>
#include <string>
using namespace std;


int ReadNumber(string Message, string ErrorMessage = "Invalid Number, Please Try Again :-)")
{
	int Number;

	cout << " " << Message << ": ";
	cin >> Number;

	while (cin.fail())
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		cout << ErrorMessage << endl;
		cout << Message << ": ";
		cin >> Number;
	}

	return Number;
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
int NumberOfHoursInAMonth(int year, int month)
{
	return NumberOfDaysInAMonth(year, month) * 24;
}
int NumberOfMinutesInAMonth(int year, int month)
{
	return NumberOfHoursInAMonth(year, month) * 60;
}
int NumberOfSecondsInAMonth(int year, int month)
{
	return NumberOfMinutesInAMonth(year, month) * 60;
}

void PrintMonthData(int year, int month)
{
	if (NumberOfDaysInAMonth(year, month) == 0)
	{
		cout << "\nInvalid Month!\n";
		return;
	}

	cout << "\n\t\t=============================================" << endl;
	cout << "\t\t\tYEAR [" + to_string(year) << "] - MONTH [" << to_string(month) << "] INFORMATION" << endl;
	cout << "\t\t=============================================\n" << endl;

	cout << "Number Of Days    In Month [" + to_string(month) + "]: " << NumberOfDaysInAMonth(year, month) << (month == 2 && IsLeapYear(year) ? " 'LEAP YEAR'" : "") << endl;
	cout << "Number Of Hours   In Month [" + to_string(month) + "]: " << NumberOfHoursInAMonth(year, month) << endl;
	cout << "Number Of Minutes In Month [" + to_string(month) + "]: " << NumberOfMinutesInAMonth(year, month) << endl;
	cout << "Number Of Seconds In Month [" + to_string(month) + "]: " << NumberOfSecondsInAMonth(year, month) << endl;
	cout << endl;
}


int main()
{
	int year = ReadNumber("Please Enter a Year");
	int month = ReadNumber("Please Enter a month");

	PrintMonthData(year, month);
}