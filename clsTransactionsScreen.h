#ifndef CLSTRANSACTIONSSCREEN_H
#define CLSTRANSACTIONSSCREEN_H
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"
using namespace std;

class clsTransactionsScreen :protected clsScreen
{


private:
    enum enTransactionsMenueOptions { eDeposit = 1, eWithdraw = 2, 
                                    eShowTotalBalance = 3,eShowTransaction=4 ,eShowTransferLog=5,eShowMainMenue = 6 };

    static short ReadTransactionsMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do [1 to 6] : ";
        short Choice = clsInputValidate::ReadNumberBetween<short>(1, 6, "");
        return Choice;
    }


    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }
   
    static void _ShowTotalBalancesScreen()
    {
        clsTotalBalancesScreen::ShowTotalBalances();
    }

    static void _ShowTransferLogScreen()
    {
        clsTransferLogScreen::ShowTransferLogScreen();
    }

    static void _ShowTransferScreen()
    {
        clsTransferScreen::ShowTransferScreen();
    }

   static void _GoBackToTransactionsMenue()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        // 1. Clear the buffer of any leftover characters (like '\n')
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // 2. Wait for the user to actually press a key
        cin.get();
        ShowTransactionsMenue();

    }

    static void _PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
            case enTransactionsMenueOptions::eDeposit:
            {
                system("clear");
                _ShowDepositScreen();
                _GoBackToTransactionsMenue();
                break;
            }

            case enTransactionsMenueOptions::eWithdraw:
            {
                system("clear");
                _ShowWithdrawScreen();
                _GoBackToTransactionsMenue();
                break;
            }


            case enTransactionsMenueOptions::eShowTotalBalance:
            {
                system("clear");
                _ShowTotalBalancesScreen();
                _GoBackToTransactionsMenue();
                break;
            }

            case enTransactionsMenueOptions::eShowTransaction:
            {
                system("clear");
                _ShowTransferScreen();
                _GoBackToTransactionsMenue();
                break;
            }

            case enTransactionsMenueOptions::eShowTransferLog:
            {
                system("clear");
                _ShowTransferLogScreen();
                _GoBackToTransactionsMenue();
                break;
            }

            case enTransactionsMenueOptions::eShowMainMenue:
            {
               //do nothing here the main screen will handle it :-) ;
            }
        }


    }

public:


    static void ShowTransactionsMenue()
    {

        if(CheckAccessRights(clsUser::enPermissions::pTransactions))
        {
            return;
        }

        system("clear");
        _DrawScreenHeader("\tTransactions Screen");
       
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Transactions Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
    }

};


#endif //  CLSTRANSACTIONSSCREEN_H
