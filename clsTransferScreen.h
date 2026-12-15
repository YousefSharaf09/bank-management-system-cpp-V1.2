#ifndef CLSTRANSFERSCREEN_H
#define CLSTRANSFERSCREEN_H
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsBankClient.h"
using namespace std;

class clsTransferScreen :protected clsScreen
{
    static void PrintClientCard(clsBankClient &Client)
    {
        cout << "\n________________________________\n";
        cout << "__________Client Card___________\n";
        cout << "________________________________\n";
        cout << "\nClient Name   : " << Client.FullName();
        cout << "\nAccountNumber : " << Client.AccountNumber();
        cout << "\nBalance       : " << Client.AccountBalance();
        cout << "\n________________________________\n\n";
    }

    static clsBankClient _ReadAccountNumber(string Messege = "")
    {
        string AccountNumber = "";
        cout << Messege;
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\a-->Client Doesn't Exist Try Again..";
            cout << Messege;
            AccountNumber = clsInputValidate::ReadString();
        }
        return clsBankClient::Find(AccountNumber);
    }

    static float ReadTransferAmount(clsBankClient &Source_Client)
    {
        float TransferAmmount;
        do
        {
            cout << "\nEnter Transfer Amount : ";
            TransferAmmount = clsInputValidate::ReadPostiveFloatNumber();
            if(TransferAmmount>Source_Client.AccountBalance())
            {
                cout << "\n\a-->Amount Exceeds the Available Balance..";
            }
        } while (TransferAmmount > Source_Client.AccountBalance());

        return TransferAmmount;
    }

public:
    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\tTransfer Screen");

        clsBankClient Source_Client = _ReadAccountNumber("\nPlease Enter Account Number To Transfer From : ");
        PrintClientCard(Source_Client);

        clsBankClient Destination_Client = _ReadAccountNumber("\nPlease Enter Account Number To Transfer To : ");
        PrintClientCard(Destination_Client);

        float TransferAmmount = ReadTransferAmount(Source_Client);

        char Ans;
        cout << "\nAre You Sure You Want To Perform This Operation Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
        {
            if (Source_Client.Transfer(Destination_Client,TransferAmmount))
            {
                cout << "\nTransfer Done Successefully";
            }
            else
            {
                cout << "\nInsuccessfull Operation Try Again...";
            }
        }
        else
            cout << "\n-->Transfer Cancelled..";
        
        PrintClientCard(Source_Client);
        PrintClientCard(Destination_Client);
    }
};
#endif // !CLSTRANSFERSCREEN_H