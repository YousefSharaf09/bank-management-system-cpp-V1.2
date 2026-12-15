#ifndef CLSDELETEUSERSCREEN
#define CLSDELETEUSERSCREEN
#include "clsUser.h"
#include "iostream"
#include "clsScreen.h"
#include "clsInputValidate.h"
using namespace std;
class clsDeleteUserScreen : protected clsScreen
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
    static void ShowDelteUserScreen()
    {
        _DrawScreenHeader("\t  Delete User Screen", "");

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

        char Ans = 'n';
        cout << "\nAre You Sure You Want To Delete This User ? Y/N : ";
        cin >> Ans;

        if(Ans=='Y' || Ans=='y')
        {
            if(User.Delete())
            {
                cout << "\nUser Deleted Successfully..";
                _Print(User);
            }
            else
                cout << "Error in Deletion Process User Not Deleted !!!";
        }
        else
            cout << "\nDeletion Process Canceled..";
    }
};
#endif // !CLSDELETEUSERSCREEN