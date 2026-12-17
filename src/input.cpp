#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <stdexcept>

#include "../include/input.h"

using namespace std;

//                    Input Validation
// ========================================================

void clearInput()
{
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string convertToUpper(string text)
{
  transform(
      text.begin(),
      text.end(),
      text.begin(),
      [](unsigned char character)
      {
        return static_cast<char>(toupper(character));
      });

  return text;
}

string getNonEmptyInput(const string &prompt)
{
  string input;

  while (true)
  {
    cout << prompt;
    getline(cin, input);

    bool hasText = false;

    for (char character : input)
    {
      if (!isspace(static_cast<unsigned char>(character)))
      {
        hasText = true;
        break;
      }
    }

    if (hasText)
    {
      return input;
    }

    cout << "Input cannot be empty. Please try again.\n";
  }
}

string getNonEmptyNoCommaInput(const string &prompt)
{
  while (true)
  {
    string input = getNonEmptyInput(prompt);

    if (input.find(',') == string::npos)
    {
      return input;
    }

    cout << "Commas (,) are not allowed. Please try again.\n";
  }
}

int getValidAge(const string &prompt)
{
  string input;

  while (true)
  {
    cout << prompt;
    getline(cin, input);

    bool isNumber = !input.empty();

    for (char character : input)
    {
      if (!isdigit(static_cast<unsigned char>(character)))
      {
        isNumber = false;
        break;
      }
    }

    if (isNumber)
    {
      try
      {
        int age = stoi(input);
        if (age >= 0 && age <= 100)
        {
          return age;
        }
      }
      catch (const out_of_range &)
      {
      }
    }

    cout << "Invalid age. Please enter a number between 0 and 100." << endl;
  }
}

int getMenuChoice()
{
  string input;

  while (true)
  {
    if (cin >> input)
    {
      string rest;
      getline(cin, rest);

      bool hasExtraText = rest.find_first_not_of(" \t\r") != string::npos;
      bool isNumber = !input.empty() && !hasExtraText;

      for (char character : input)
      {
        if (!isdigit(static_cast<unsigned char>(character)))
        {
          isNumber = false;
          break;
        }
      }

      if (isNumber)
      {
        try
        {
          return stoi(input);
        }
        catch (const out_of_range &)
        {
        }
      }
    }
    else
    {
      cin.clear();
      clearInput();
    }

    cout << "Invalid input. Please enter a number.\n";
  }
}

bool isValidMobileNumber(const string &mobileNumber)
{
  if (mobileNumber.length() != 10)
  {
    return false;
  }

  if (mobileNumber[0] != '0')
  {
    return false;
  }

  for (char character : mobileNumber)
  {
    if (!isdigit(static_cast<unsigned char>(character)))
    {
      return false;
    }
  }

  return true;
}

string getValidMobileNumber()
{
  string mobileNumber;

  while (true)
  {
    cout << "Enter Your Mobile Number: ";
    getline(cin, mobileNumber);

    if (isValidMobileNumber(mobileNumber))
    {
      return mobileNumber;
    }

    cout << "Invalid mobile number. "
         << "Please enter a valid 10-digit mobile number.\n";
  }
}

bool isValidDateFormat(const string &date)
{
  if (date.length() != 10)
  {
    return false;
  }

  if (date[4] != '-' || date[7] != '-')
  {
    return false;
  }

  for (size_t i = 0; i < date.length(); i++)
  {
    if (i == 4 || i == 7)
    {
      continue;
    }

    if (!isdigit(static_cast<unsigned char>(date[i])))
    {
      return false;
    }
  }

  int year = stoi(date.substr(0, 4));
  int month = stoi(date.substr(5, 2));
  int day = stoi(date.substr(8, 2));

  if (year < 1900 || year > 2100 || month < 1 || month > 12)
  {
    return false;
  }

  int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
  if (isLeapYear)
  {
    daysInMonth[1] = 29;
  }

  return day >= 1 && day <= daysInMonth[month - 1];
}

string getValidDate(const string &prompt)
{
  string date;

  while (true)
  {
    cout << prompt;
    getline(cin, date);

    if (isValidDateFormat(date))
    {
      return date;
    }

    cout << "Invalid date format. "
         << "Please use YYYY-MM-DD.\n";
  }
}