#ifndef CLSUPDATEUSERSCREEN
#define CLSUPDATEUSERSCREEN
#include "clsUser.h"
#include "iostream"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;
class clsUpdateUserScreen : protected clsScreen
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
    static void _ReadUserInfo(clsUser &User)
    {
        User.SetFirstName(clsInputValidate::ReadString("\nEnter FirstName : "));
        User.SetLastName(clsInputValidate::ReadString("\nEnter LastName : "));
        //User.SetUserName(clsInputValidate::ReadString("\nEnter UserName : "));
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


        return Permissions;
    }


public:
    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("\t  Update User Screen", "");

        string UserName = "";
        cout << "Please Enter User Name : ";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "UserName Is Already Used , Enter Another One : ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        _Print(User);

        cout << "\nAre you sure you want to update this User y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\nUpdate User Info:";
            cout << "\n____________________\n";


            _ReadUserInfo(User);

            clsUser::enSaveResults SaveResult;

            SaveResult = User.Save();

            switch (SaveResult)
            {
            case  clsUser::enSaveResults::svSucceeded:
            {
                cout << "\nUser Updated Successfully :-)\n";

                _Print(User);
                break;
            }
            case clsUser::enSaveResults::svFaildEmptyObject:
            {
                cout << "\nError User was not saved because it's Empty";
                break;

            }
            default:     
            break;
            }
        }
    }

};
#endif // !CLSUPDATEUSERSCREEN