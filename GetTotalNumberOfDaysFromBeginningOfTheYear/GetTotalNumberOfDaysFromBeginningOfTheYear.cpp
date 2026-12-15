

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

struct stDate
{
	int Year, Month, Day;
};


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

int GetTotalNumberOfDaysFromBeginningOfTheYear(stDate date)
{
	int totalDays = 0;
	
	for (int i = 1; i < date.Month; i++)
		totalDays += NumberOfDaysInAMonth(date.Year, i);
	
	return (totalDays + date.Day);
}


int main()
{
	stDate date = ReadDate();

	cout << "Number Of Days From The Beginning Of The Year Is: " << GetTotalNumberOfDaysFromBeginningOfTheYear(date) << endl;
}