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


int NumberOfDaysInAYear(int year)
{
	return IsLeapYear(year) ? 366 : 365;
}

int NumberOfHoursInAYear(int year)
{
	return NumberOfDaysInAYear(year) * 24;
}

int NumberOfMinutesInAYear(int year)
{
	return NumberOfHoursInAYear(year) * 60;
}

int NumberOfSecondsInAYear(int year)
{
	return NumberOfMinutesInAYear(year) * 60;
}

void PrintYearData(int year)
{
	cout << "\n\t\t=============================================" << endl;
	cout << "\t\t\tYEAR [" + to_string(year) << "] INFORMATION" << endl;
	cout << "\t\t=============================================\n" << endl;

	cout << "Number Of Days    In Year [" + to_string(year) + "]: " << NumberOfDaysInAYear(year) << (IsLeapYear(year) ? " 'LEAP YEAR'": "") << endl;
	cout << "Number Of Hours   In Year [" + to_string(year) + "]: " << NumberOfHoursInAYear(year) << endl;
	cout << "Number Of Minutes In Year [" + to_string(year) + "]: " << NumberOfMinutesInAYear(year) << endl;
	cout << "Number Of Seconds In Year [" + to_string(year) + "]: " << NumberOfSecondsInAYear(year) << endl;
	cout << endl;
}

int main()
{
	while (true)
	{
		int year = ReadNumber("Please Enter a Year");
		
		PrintYearData(year);
	}
}