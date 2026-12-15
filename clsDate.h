#ifndef CLSDATE_H
#define CLSDATE_H

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include "clsString.h"
#include <sstream>


using namespace std;

class clsDate
{
private:
    short _Day = 1;
    short _Month = 1;
    short _Year = 1900;

public:

    // Constructors
    clsDate()
    {
        time_t t = time(0);
        tm* now = localtime(&t);
        _Day = now->tm_mday;
        _Month = now->tm_mon + 1;
        _Year = now->tm_year + 1900;
    }

    clsDate(string sDate)
    {
        vector<string> vDate = clsString::Split(sDate, "/");
        _Day = stoi(vDate[0]);
        _Month = stoi(vDate[1]);
        _Year = stoi(vDate[2]);
    }

    clsDate(short Day, short Month, short Year)
    {
        _Day = Day;
        _Month = Month;
        _Year = Year;
    }

    // Getters & Setters
    short GetDay() { return _Day; }
    void SetDay(short Day) { _Day = Day; }

    short GetMonth() { return _Month; }
    void SetMonth(short Month) { _Month = Month; }

    short GetYear() { return _Year; }
    void SetYear(short Year) { _Year = Year; }

    void Print()
    {
        cout << DateToString() << endl;
    }

    static clsDate GetSystemDate()
    {
        time_t t = time(0);
        tm* now = localtime(&t);
        return clsDate(now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
    }

    static string CurrentTime_str()
    {
        time_t t = time(0);
        tm* now = localtime(&t);

        ostringstream Time_str;
        Time_str << now->tm_hour << ":" << now->tm_min << ":" << now->tm_sec;
        return Time_str.str();
    }

    static string strDate_Time()
    {
        time_t t = time(0);
        tm* now = localtime(&t);

        ostringstream Time_str;
        Time_str << now->tm_year+1900<<"/"<<now->tm_mon+1<< "/" <<now->tm_mday  
        << " - "<<now->tm_hour << ":" << now->tm_min << ":" << now->tm_sec;
        return Time_str.str();
    }
   
    static bool isLeapYear(short Year)
    {
        return (Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0);
    }

    bool isLeapYear()
    {
        return isLeapYear(_Year);
    }

    static short NumberOfDaysInAYear(short Year)
    {
        return isLeapYear(Year) ? 366 : 365;
    }

    short NumberOfDaysInAYear()
    {
        return NumberOfDaysInAYear(_Year);
    }

    static short NumberOfDaysInAMonth(short Month, short Year)
    {
        if (Month < 1 || Month > 12) return 0;

        int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
        return (Month == 2) ? (isLeapYear(Year) ? 29 : 28) : days[Month - 1];
    }

    short NumberOfDaysInAMonth()
    {
        return NumberOfDaysInAMonth(_Month, _Year);
    }

    static string DateToString(clsDate Date)
    {
        return to_string(Date._Day) + "/" +
               to_string(Date._Month) + "/" +
               to_string(Date._Year);
    }

    string DateToString()
    {
        return DateToString(*this);
    }

    static short DayOfWeekOrder(short Day, short Month, short Year)
    {
        short a = (14 - Month) / 12;
        short y = Year - a;
        short m = Month + 12 * a - 2;

        return (Day + y + y / 4 - y / 100 + y / 400 + (31 * m) / 12) % 7;
    }

    short DayOfWeekOrder()
    {
        return DayOfWeekOrder(_Day, _Month, _Year);
    }

    static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
    {
        if (Date1._Year != Date2._Year)
            return Date1._Year < Date2._Year;

        if (Date1._Month != Date2._Month)
            return Date1._Month < Date2._Month;

        return Date1._Day < Date2._Day;
    }

    static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
    {
        return (Date1._Day == Date2._Day &&
                Date1._Month == Date2._Month &&
                Date1._Year == Date2._Year);
    }

    static bool IsValidDate(const clsDate& Date)
{
    // Check year (optional but recommended)
    if (Date._Year < 1)
        return false;

    // Check month
    if (Date._Month < 1 || Date._Month > 12)
        return false;

    // Get max days in that month
    short DaysInMonth = NumberOfDaysInAMonth(Date._Month, Date._Year);

    // Check day
    if (Date._Day < 1 || Date._Day > DaysInMonth)
        return false;

    return true;
}
    static clsDate AddOneDay(clsDate Date)
    {
        if (Date._Day == NumberOfDaysInAMonth(Date._Month, Date._Year))
        {
            Date._Day = 1;
            if (Date._Month == 12)
            {
                Date._Month = 1;
                Date._Year++;
            }
            else
            {
                Date._Month++;
            }
        }
        else
        {
            Date._Day++;
        }

        return Date;
    }

    void AddOneDay()
    {
        *this = AddOneDay(*this);
    }

    static void SwapDates(clsDate& Date1, clsDate& Date2)
    {
        clsDate temp = Date1;
        Date1 = Date2;
        Date2 = temp;
    }

    static int GetDifferenceInDays(clsDate Date1, clsDate Date2)
    {
        int days = 0;

        if (!IsDate1BeforeDate2(Date1, Date2))
            SwapDates(Date1, Date2);

        while (IsDate1BeforeDate2(Date1, Date2))
        {
            Date1 = AddOneDay(Date1);
            days++;
        }

        return days;
    }

};

#endif // CLSDATE_H