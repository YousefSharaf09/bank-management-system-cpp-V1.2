#ifndef CLSFINDUSERSCREEN_H
#define CLSFINDUSERSCREEN_H
#include "clsUser.h"
#include "iostream"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;
class clsFindUserScreen : protected clsScreen
{
     static void _Print(clsUser &User)
    {
        cout << "\n________________________________\n";
        cout << "__________User's Card___________\n";
        cout << "________________________________\n";
        cout << "\nFirstName   : " << User.FirstName();
        cout << "\nLastName    : " << User.LastName();
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email();
        cout << "\nPhone       : " << User.Phone();
        cout << "\nUser Name   : " << User.UserName();
        cout << "\nPassword    : " << User.Password();
        cout << "\nPermissions : " << User.GetPermissions();
        cout << "\n________________________________\n";
    }

public:   
    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\t  Find User Screen", "");

        string UserName = "";
        cout << "Please Enter User Name : ";
        UserName = clsInputValidate::ReadString();
        bool notfound = false;
        short counter = 1;
        while ((notfound = !clsUser::IsUserExist(UserName)))
        {
            if (counter == 3) 
                break;
            cout << "\n-->User Not Found, Enter Another One (Attempt " << ++counter << "/3): ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        !notfound ? cout << "\n-->User Found Successfully.." : cout << "\n-->User Not Found !!";
        _Print(User);
    };
};
#endif // CLSFINDUSERSCREEN_H