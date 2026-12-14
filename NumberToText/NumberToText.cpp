#include <iostream>
#include <limits>
#include <string>
using namespace std;

static long long ReadNumber(string Message, string ErrorMessage = "Invalid Number, Please Try Again :-)")
{
	long long Number;

	cout << "  " << Message << ": ";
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

string NumberToText(long long number)
{
	if (number < 0)
		return "Negative " + NumberToText(-number);

	if (number == 0)
		return "";

	if (number >= 1 && number <= 19)
	{
		string numbers[] = {
			"", "One", "Two", "Three", "Four", "Five",
			"Six", "Seven", "Eight", "Nine", "Ten",
			"Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen",
			"Sixteen", "Seventeen", "Eighteen", "Nineteen"
		};

		return numbers[number];
	}

	if (number >= 20 && number <= 99)
	{
		string numbers[] = {
			"", "", "Twenty", "Thirty", "Forty", "Fifty",
			"Sixty", "Seventy", "Eighty", "Ninety"
		};

		return numbers[number / 10] + " " + NumberToText(number % 10);
	}

	if (number >= 100 && number <= 999)
	{
		string result = NumberToText(number / 100) + " Hundred";

		if (number % 100 != 0)
			result += " " + NumberToText(number % 100);

		return  result;
	}

	if (number >= 1000 && number <= 999999)
	{
		string result = NumberToText(number / 1000) + " Thousand";

		if (number % 1000 != 0)
			result += " " + NumberToText(number % 1000);

		return result;
	}

	if (number >= 1000000 && number <= 999999999)
	{
		string result = NumberToText(number / 1000000) + " Million";

		if (number % 1000000  != 0)
			result += " " + NumberToText(number % 1000000);

		return  result;
	}

	if (number >= 1000000000 && number <= 999999999999)
	{
		string result = NumberToText(number / 1000000000) + " Billion";

		if (number % 1000000000 != 0)
			result += " " + NumberToText(number % 1000000000);

		return  result;
	}

	return " [!] UnSupported Number, Please Try Smaller Number!!";
}


int main()
{
	long long number = ReadNumber("Please Enter a Number");
	cout << "\n " << NumberToText(number) << endl;
}