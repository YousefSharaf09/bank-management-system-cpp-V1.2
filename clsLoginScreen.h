#ifndef CLSLOGINSCREEN_H
#define CLSLOGINSCREEN_H
#include "clsUser.h"
#include "iostream"
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "Global.h"
using namespace std;

class clsLoginScreen : protected clsScreen
{
    static bool _Login()
    {
        bool LoginFailed = false;
        string UserName, Password;
        short LoginCounter = 3;
        do
        {
            if(LoginFailed)
            {
                if(--LoginCounter == 0)
                {
                    cout << "\n|You Are Locked After 3 Failed Trials..";
                    return false;
                }  
                cout << "\n\a|Login Failed Incorrect UserName/Password..\n";
                cout << "|You Have " << LoginCounter << "/3 Trilas left\n";
            }
            UserName = clsInputValidate::ReadString("\n|User Name : ");
            Password = clsInputValidate::ReadString("\n|PassWord : ");

            CurrentUser = clsUser::Find(UserName, Password);

            LoginFailed = CurrentUser.IsEmpty();
            
        } while (LoginFailed);

        CurrentUser.RegisterLogin();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:  
    static bool ShowLoginScreen()
    {
        system("clear");
        _DrawScreenHeader("\t   Login Screen");
       return _Login();
    }
};
#endif // !CLSLOGINSCREEN_H