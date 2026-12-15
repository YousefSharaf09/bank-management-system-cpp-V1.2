#ifndef CLSADDNEWCLIENTSCREEN_H
#define CLSADDNEWCLIENTSCREEN_H

#include <iostream>
#include <string>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:

    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\nEnter First Name: ";
        Client.SetFirstName(clsInputValidate::ReadString());

        cout << "\nEnter Last Name: ";
        Client.SetLastName(clsInputValidate::ReadString());

        cout << "\nEnter Email: ";
        Client.SetEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone: ";
        Client.SetPhone(clsInputValidate::ReadString());

        cout << "\nEnter Pin Code: ";
        Client.SetPinCode(clsInputValidate::ReadString());

        cout << "\nEnter Account Balance: ";
        Client.SetAccountBalance(clsInputValidate::ReadNumber<float>()); 
    }

    static void _PrintClient(clsBankClient& Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirst Name   : " << Client.FirstName();
        cout << "\nLast Name    : " << Client.LastName();
        cout << "\nFull Name    : " << Client.FullName();
        cout << "\nEmail        : " << Client.Email();
        cout << "\nPhone        : " << Client.Phone();
        cout << "\nAcc. Number  : " << Client.AccountNumber();
        cout << "\nPassword     : ****"; // 🔒 safer
        cout << "\nBalance      : " << Client.AccountBalance();
        cout << "\n___________________\n";
    }

public:

    static void ShowAddNewClientScreen()
    {
        if(CheckAccessRights(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }
        _DrawScreenHeader("\tAdd New Client Screen");

        string AccountNumber;

        cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is already used, choose another: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient =
            clsBankClient::GetAddNewClientObject(AccountNumber);

        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::enSaveResults::svSucceeded:
            cout << "\nAccount Added Successfully :-)\n";
            _PrintClient(NewClient);
            break;

        case clsBankClient::enSaveResults::svFaildEmptyObject:
            cout << "\nError: account was not saved because it is empty.\n";
            break;

        case clsBankClient::enSaveResults::svFaildAccountNumberExists:
            cout << "\nError: account number already exists!\n";
            break;
        }
    }
};

#endif // CLSADDNEWCLIENTSCREEN_H