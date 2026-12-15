#ifndef CLSADDNEWUSERSCREEN
#define CLSADDNEWUSERSCREEN
#include "clsUser.h"
#include "iostream"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;
class clsAddNewUserScreen : protected clsScreen
{
    static void _ReadUserInfo(clsUser &User)
    {
        User.SetFirstName(clsInputValidate::ReadString("\nEnter FirstName : "));
        User.SetLastName(clsInputValidate::ReadString("\nEnter LastName : "));
        User.SetUserName(clsInputValidate::ReadString("\nEnter UserName : "));
        User.SetPassword(clsInputValidate::ReadString("\nEnter Password : "));
        User.SetEmail(clsInputValidate::ReadString("\nEnter Email : "));
        User.SetPhone(clsInputValidate::ReadString("\nEnter Phone : "));
        User.SetPermissions(_SetPermissions());
    }

    static int _SetPermissions()
    {
        int Permissions = 0;
        char Ans = 'n';

        cout << "\nDo You Want To Give Full Access ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            return -1;
        

        cout << "\nDo You Want To Give Access To Show Client List ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pListCleints;


        cout << "\nDo You Want To Give Access To Add New Client ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pAddNewClient;
        

        cout << "\nDo You Want To Give Access To Delete Client ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pDeleteClient;
        

        cout << "\nDo You Want To Give Access To Update Client ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pUpdateClient;
        

        cout << "\nDo You Want To Give Access To Add New Client ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pAddNewClient;
        

        cout << "\nDo You Want To Give Access To Find Client ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pFindClient;


        cout << "\nDo You Want To Give Access To Transactions ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pTransactions;


        cout << "\nDo You Want To Give Access To Manage Users ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pManageUsers;

        cout << "\nDo You Want To Give Access To LoginRegister ? Y/N : ";
        cin >> Ans;
        if(Ans=='Y' || Ans=='y')
            Permissions += clsUser::enPermissions::pLoginRegister;

        return Permissions;
    }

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
    static void ShowAddNewUserScreen()
    {
        _DrawScreenHeader("\t  Add New User Screen", "");

        string UserName = "";
        cout << "Please Enter User Name : ";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "UserName Is Already Used , Enter Another One : ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

        _ReadUserInfo(NewUser);

        clsUser::enSaveResults SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case clsUser::enSaveResults::svSucceeded:
        { 
            cout << "\nUser Added Successfully...";
            _Print(NewUser);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nFailed To Save ,User Is Empty !";
            break;
        }
        case clsUser::enSaveResults::svFaildUserExists:     
        {
            cout << "\nFailed To Save ,UserName Is Already Used Before !";
            break;
        }
        }
    }
};
#endif // !CLSADDNEWUSERSSCREEN