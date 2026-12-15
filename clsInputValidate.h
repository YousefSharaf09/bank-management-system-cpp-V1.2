#ifndef CLSINPUTVALIDATE_H
#define CLSINPUTVALIDATE_H

#include <iostream>
#include <string>
#include <limits>
#include "clsString.h"
#include "clsDate.h"

using namespace std;

class clsInputValidate
{
public:

    template<typename Type> static Type ReadNumberBetween(Type From,Type To,string Messege)
    {
        Type Num;
        while(true)
        {
            cout << Messege;
            cin >> Num;

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\n|Invalid Input Please Enter A Number :  ";
                continue;
            }
            if(Num<From || Num>To)
            {
                cout << "\n|Invalid Input Please Enter A Number Between ["<<From<<"] & ["<<To<<"] : ";
                continue;
            }
            return Num;
        }
    }
    template<typename Type> static bool IsNumberBetween(Type Number, Type From, Type To)
    {
        return (Number >= From && Number <= To);
    }
    template <typename Type>static Type ReadNumber(string ErrorMessage = "Invalid Number, Enter again:\n")
    {
        Type Number;

        while (!(cin >> Number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }

        return Number;
    }

    static string ReadString(string Messege="")
    {
        string S1 = "";
        cout << Messege;
        getline(cin >> ws, S1);
        return S1;
    }
    
    static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
    {
        if ((!clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)) &&
            (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
        {
            return true;
        }

        if ((!clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)) &&
            (clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
        {
            return true;
        }

        return false;
    }

    static float ReadPostiveFloatNumber(string ErrorMessage = "Invalid Input, Enter a Number :\n")
    {
        float Number;

        while (true)
        {
            cin >> Number;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << ErrorMessage;
                continue;
            }
            if(Number <=0 )
            {
                cout << "\n-->Invalid Input Enter a Valid Number : ";
                continue;
            }
            return Number;
        }
    }

    static bool IsValidDate(clsDate Date)
    {
        return clsDate::IsValidDate(Date);
    }

};

#endif // CLSINPUTVALIDATE_H