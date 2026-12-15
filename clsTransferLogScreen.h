#ifndef CLSTRANSFERLOGSCREEN_H
#define CLSTRANSFERLOGSCREEN_H
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsBankClient.h"
using namespace std;

class clsTransferLogScreen : protected clsScreen
{
private:   
    static void PrintTransferLogRecordLine(clsBankClient::_stTransferLogRecord TransferLogRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(23) << left << TransferLogRecord._Date_Time;
        cout << "| " << setw(8) << left << TransferLogRecord.AccNo_SourceClient;
        cout << "| " << setw(8) << left << TransferLogRecord.AccNo_DestinationClient;
        cout << "| " << setw(8) << left << TransferLogRecord._TransferAmount;
        cout << "| " << setw(10) << left << TransferLogRecord.Balance_SourceClient;
        cout << "| " << setw(10) << left << TransferLogRecord.Balance_DestinationClient;
        cout << "| " << setw(8) << left << TransferLogRecord._UserName;

    }
public:
    static void ShowTransferLogScreen()
    {
        vector<clsBankClient::_stTransferLogRecord> vTransferLogRecord = clsBankClient::Upload_TransferLogToVector();

        string Title = "\tTransfer Log List Screen";
        string SubTitle = "\t    (" + to_string(vTransferLogRecord.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "s.Acct";
        cout << "| " << left << setw(8) << "d.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8) << "User";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vTransferLogRecord.size() == 0)
            cout << "\t\t\t\tNo Transfers Available In the System!";
        else

            for (clsBankClient::_stTransferLogRecord Record : vTransferLogRecord)
            {

                PrintTransferLogRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }
};
#endif // !CLSTRANSFERLOGSCREEN_H