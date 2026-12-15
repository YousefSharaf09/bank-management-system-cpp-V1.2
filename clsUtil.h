#ifndef CLSUTIL_H
#define CLSUTIL_H

#include <iostream>
#include <string>
#include "clsDate.h"

using namespace std;

class clsUtil
{
public:
    enum enCharType {
        SamallLetter = 1, CapitalLetter = 2,
        Digit = 3, MixChars = 4, SpecialCharacter = 5
    };

    static void Srand()
    {
        srand((unsigned)time(NULL));
    }

    static int RandomNumber(int From, int To)
    {
        return rand() % (To - From + 1) + From;
    }

    static char GetRandomCharacter(enCharType CharType)
    {
        if (CharType == MixChars)
            CharType = (enCharType)RandomNumber(1, 3);

        switch (CharType)
        {
        case SamallLetter:
            return char(RandomNumber(97, 122));

        case CapitalLetter:
            return char(RandomNumber(65, 90));

        case SpecialCharacter:
            return char(RandomNumber(33, 47));

        case Digit:
            return char(RandomNumber(48, 57));

        default: // fixed typo here
            return char(RandomNumber(65, 90));
        }
    }

     static string  EncryptText(string Text, short EncryptionKey)
 {

     for (int i = 0; i <= Text.length(); i++)
     {

         Text[i] = char((int)Text[i] + EncryptionKey);

     }

     return Text;

 }

 static string  DecryptText(string Text, short EncryptionKey)
 {

     for (int i = 0; i <= Text.length(); i++)
     {

         Text[i] = char((int)Text[i] - EncryptionKey);

     }
     return Text;

 }

    static string GenerateWord(enCharType CharType, short Length)
    {
        string Word;
        for (int i = 0; i < Length; i++)
            Word += GetRandomCharacter(CharType);

        return Word;
    }

    static string GenerateKey(enCharType CharType = CapitalLetter)
    {
        return GenerateWord(CharType, 4) + "-" +
               GenerateWord(CharType, 4) + "-" +
               GenerateWord(CharType, 4) + "-" +
               GenerateWord(CharType, 4);
    }

    static void GenerateKeys(short NumberOfKeys, enCharType CharType)
    {
        for (int i = 1; i <= NumberOfKeys; i++)
            cout << "Key [" << i << "] : " << GenerateKey(CharType) << endl;
    }

    static void Swap(int& A, int& B) { int T = A; A = B; B = T; }
    static void Swap(double& A, double& B) { double T = A; A = B; B = T; }
    static void Swap(bool& A, bool& B) { bool T = A; A = B; B = T; }
    static void Swap(char& A, char& B) { char T = A; A = B; B = T; }
    static void Swap(string& A, string& B) { string T = A; A = B; B = T; }
    static void Swap(clsDate& A, clsDate& B) { clsDate::SwapDates(A, B); }

    static string NumberToText(int Number)
    {
        
        if (Number == 0)
        {
            return "";
        }
        
        if (Number >= 1 && Number <= 19)
        {
            string arr[] = {"",
                            "One", "Two", "Three", "Four", "Five", "Six", "Seven",
                            "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen",
                            "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
            return arr[Number] + " ";
        }
        
        if (Number >= 20 && Number <= 99)
        {
            string arr[] = {
                "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
            return arr[Number / 10] + " " + NumberToText(Number % 10);
        }
        
        if (Number >= 100 && Number <= 199)
        {
            return "One Hundred " + NumberToText(Number % 100);
        }
        
        if (Number >= 200 && Number <= 999)
        {
            return NumberToText(Number / 100) + "Hundreds " +
                   NumberToText(Number % 100);
        }
        
        if (Number >= 1000 && Number <= 1999)
        {
            return "One Thousand " + NumberToText(Number % 1000);
        }
        
        if (Number >= 2000 && Number <= 999999)
        {
            return NumberToText(Number / 1000) + "Thousands " +
                   NumberToText(Number % 1000);
        }
        
        if (Number >= 1000000 && Number <= 1999999)
        {
            return "One Million " + NumberToText(Number % 1000000);
        }
        
        if (Number >= 2000000 && Number <= 999999999)
        {
            return NumberToText(Number / 1000000) + "Millions " +
                   NumberToText(Number % 1000000);
        }
        
        if (Number >= 1000000000 && Number <= 1999999999)
        {
            return "One Billion " + NumberToText(Number %
                                                 1000000000);
        }
        else
        {
            return NumberToText(Number / 1000000000) + "Billions " +
                   NumberToText(Number % 1000000000);
        }
    }
};

#endif // CLSUTIL_H