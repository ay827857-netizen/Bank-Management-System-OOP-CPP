#pragma once
#include <iostream>
#include "Global.h"
using namespace std;

class clsScreen
{
private:

    static void ShowUserName()
    {
        cout << "\t\t\t\t\tUser: " << CurrentUser.Username << endl;
    }

    static void ShowCurrentDate()
    {
        cout << "\t\t\t\t\tDate: " << clsDate::DateToString(clsDate()) << endl << endl;
    }


protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";

        ShowUserName();
        ShowCurrentDate();
    }

    static bool CheckAccessRights(clsUser::enPermissions Permissions)
    {
        if (!CurrentUser.CheckAccessPermissions(Permissions))
        {
            cout << "\t\t\t\t\t________________________________________________";
            cout << "\n\n\t\t\t\t\t  " <<"Access Denied! Please Contact Your Admin.";
            cout << "\n\t\t\t\t\t________________________________________________\n\n";
            return false;
        }

        else
            return true;
    }


};

