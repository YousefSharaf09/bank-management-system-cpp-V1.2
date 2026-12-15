#ifndef CLSSTRING_H
#define CLSSTRING_H

#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

class clsString
{
private:
    string _Value;

public:

    // Constructors
    clsString() { _Value = ""; }
    clsString(string Value) { _Value = Value; }

    // Getter & Setter (instead of __declspec)
    void SetValue(string Value) { _Value = Value; }
    string GetValue() { return _Value; }

    // Length
    static short Length(string S1) { return S1.length(); }
    short Length() { return _Value.length(); }

    // Count Words
    static short CountWords(string S1)
    {
        string delim = " ";
        short Counter = 0;
        short pos = 0;

        while ((pos = S1.find(delim)) != string::npos)
        {
            string sWord = S1.substr(0, pos);
            if (sWord != "") Counter++;
            S1.erase(0, pos + delim.length());
        }

        if (S1 != "") Counter++;
        return Counter;
    }

    short CountWords() { return CountWords(_Value); }

    // Case functions
    static string UpperFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;

        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
                S1[i] = toupper(S1[i]);

            isFirstLetter = (S1[i] == ' ');
        }
        return S1;
    }

    void UpperFirstLetterOfEachWord()
    {
        _Value = UpperFirstLetterOfEachWord(_Value);
    }

    static string LowerFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;

        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
                S1[i] = tolower(S1[i]);

            isFirstLetter = (S1[i] == ' ');
        }
        return S1;
    }

    void LowerFirstLetterOfEachWord()
    {
        _Value = LowerFirstLetterOfEachWord(_Value);
    }

    static string UpperAllString(string S1)
    {
        for (char &c : S1) c = toupper(c);
        return S1;
    }

    void UpperAllString() { _Value = UpperAllString(_Value); }

    static string LowerAllString(string S1)
    {
        for (char &c : S1) c = tolower(c);
        return S1;
    }

    void LowerAllString() { _Value = LowerAllString(_Value); }

    static char InvertLetterCase(char c)
    {
        return isupper(c) ? tolower(c) : toupper(c);
    }

    static string InvertAllLettersCase(string S1)
    {
        for (char &c : S1)
            c = InvertLetterCase(c);
        return S1;
    }

    void InvertAllLettersCase()
    {
        _Value = InvertAllLettersCase(_Value);
    }

    // Count letters
    enum enWhatToCount { SmallLetters = 0, CapitalLetters = 1, All = 2 };

    static short CountLetters(string S1, enWhatToCount WhatToCount = All)
    {
        if (WhatToCount == All)
            return S1.length();

        short Counter = 0;

        for (char c : S1)
        {
            if (WhatToCount == CapitalLetters && isupper(c)) Counter++;
            if (WhatToCount == SmallLetters && islower(c)) Counter++;
        }
        return Counter;
    }

    static short CountCapitalLetters(string S1)
    {
        short Counter = 0;
        for (char c : S1) if (isupper(c)) Counter++;
        return Counter;
    }

    short CountCapitalLetters() { return CountCapitalLetters(_Value); }

    static short CountSmallLetters(string S1)
    {
        short Counter = 0;
        for (char c : S1) if (islower(c)) Counter++;
        return Counter;
    }

    short CountSmallLetters() { return CountSmallLetters(_Value); }

    static short CountSpecificLetter(string S1, char Letter, bool MatchCase = true)
    {
        short Counter = 0;

        for (char c : S1)
        {
            if (MatchCase && c == Letter) Counter++;
            else if (!MatchCase && tolower(c) == tolower(Letter)) Counter++;
        }

        return Counter;
    }

    short CountSpecificLetter(char Letter, bool MatchCase = true)
    {
        return CountSpecificLetter(_Value, Letter, MatchCase);
    }

    // Vowels
    static bool IsVowel(char c)
    {
        c = tolower(c);
        return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
    }

    static short CountVowels(string S1)
    {
        short Counter = 0;
        for (char c : S1) if (IsVowel(c)) Counter++;
        return Counter;
    }

    short CountVowels() { return CountVowels(_Value); }

    // Split
    static vector<string> Split(string S1, string Delim)
    {
        vector<string> v;
        short pos;

        while ((pos = S1.find(Delim)) != string::npos)
        {
            v.push_back(S1.substr(0, pos));
            S1.erase(0, pos + Delim.length());
        }

        if (!S1.empty()) v.push_back(S1);
        return v;
    }

    vector<string> Split(string Delim)
    {
        return Split(_Value, Delim);
    }

    // Trim
    static string TrimLeft(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
            if (S1[i] != ' ')
                return S1.substr(i);

        return "";
    }

    static string TrimRight(string S1)
    {
        for (int i = S1.length() - 1; i >= 0; i--)
            if (S1[i] != ' ')
                return S1.substr(0, i + 1);

        return "";
    }

    static string Trim(string S1)
    {
        return TrimLeft(TrimRight(S1));
    }

    void Trim()
    {
        _Value = Trim(_Value);
    }

    // Join
    static string JoinString(vector<string> v, string Delim)
    {
        string S = "";

        for (string &s : v)
            S += s + Delim;

        return S.substr(0, S.length() - Delim.length());
    }

    // Reverse words
    static string ReverseWordsInString(string S1)
    {
        vector<string> v = Split(S1, " ");
        string S2 = "";

        for (int i = v.size() - 1; i >= 0; i--)
            S2 += v[i] + " ";

        return S2.substr(0, S2.length() - 1);
    }

    void ReverseWordsInString()
    {
        _Value = ReverseWordsInString(_Value);
    }

    // Replace
    static string ReplaceWord(string S1, string target, string replacement, bool MatchCase = true)
    {
        vector<string> v = Split(S1, " ");

        for (string &s : v)
        {
            if ((MatchCase && s == target) ||(!MatchCase && LowerAllString(s) == LowerAllString(target)))
            {
                s = replacement;
            }
        }

        return JoinString(v, " ");
    }

    string ReplaceWord(string target, string replacement)
    {
        return ReplaceWord(_Value, target, replacement);
    }

    // Remove punctuation
    static string RemovePunctuations(string S1)
    {
        string S2 = "";
        for (char c : S1)
            if (!ispunct(c)) S2 += c;

        return S2;
    }

    void RemovePunctuations()
    {
        _Value = RemovePunctuations(_Value);
    }
};

#endif // CLSSTRING_H