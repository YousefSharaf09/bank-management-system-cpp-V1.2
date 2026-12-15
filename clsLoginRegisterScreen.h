#ifndef CLSLOGINREGISTERSCREEN_H
#define CLSLOGINREGISTERSCREEN_H
#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>

using namespace std;

class clsLoginRegisterScreen : public clsScreen 
{
private:
    static void PrintLoginRegisterRecordLine(const clsUser::stLoginRegisterRecord &LoginRegisterRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(35) << left << LoginRegisterRecord._Date_Time;
        cout << "| " << setw(20) << left << LoginRegisterRecord._UserName;
        cout << "| " << setw(20) << left << LoginRegisterRecord._password;
        cout << "| " << setw(10) << left << LoginRegisterRecord._Permissions;
    }

public:
    static void ShowLoginRegisterScreen()
    {
        if (CheckAccessRights(clsUser::enPermissions::pLoginRegister)) 
        {
            return;
        }
        vector<clsUser::stLoginRegisterRecord> vLoginRecords = clsUser::UploadLoginRegisterDataToVector();

        string Title = "\tLogin Register List Screen";
        string SubTitle =  "\t(" + to_string(vLoginRecords.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Date/Time";
        cout << "| " << left << setw(20) << "UserName";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(10) << "Permissions";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vLoginRecords.size() == 0)
            cout << "\t\t\t\tNo Logins Available In the System!";
        else

            for (const clsUser::stLoginRegisterRecord &Record : vLoginRecords)
            {
                PrintLoginRegisterRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }

};
#endif // !CLSLOGINREGISTERSCREEN_H