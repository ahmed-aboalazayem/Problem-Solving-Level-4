#include <iostream>
#include <limits>
#include <string>
using namespace std;


static int ReadNumber(string Message, string ErrorMessage = "Invalid Number, Please Try Again :-)")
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


int main()
{
	cout << "\t\t==================================================" << endl;
	cout << "\t\t\tCHECK IF YEAR IS A LEAP YEAR OR NOT." << endl;
	cout << "\t\t==================================================\n" << endl;
	
	while (true)
	{
		int year = ReadNumber("Please Enter a Year");
		
		cout << " " << (IsLeapYear(year) == 1 ? "Yes, [" + to_string(year) + "] Is a Leap Year.\n" : "No, [" + to_string(year) + "] Is NOT a Leap Year.\n") << endl;
	}
}