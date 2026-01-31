#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <vector>

using namespace std;

const string ClientDataFile = "Clients Data.txt";
const string UsersDataFile = "Users Data.txt";


enum enTransOpsion { None, Deposit, Withdraw, TotalBalances, MainMenu };
enum enOption { Nothing, Show, Add, Delete, Update, Find, Transactions, ManageUsers, Exit };
enum enManageUsers { Empty, enUsersList, enAddUser, enDeleteUser, enUpdateUser , enFindUser, enMainMenuUser};
enum enPermission { eAll = -1 ,eShowClientsList = 1, eAddClient = 2, eDeleteClient = 4, eUpdateClient = 8, eFindClients = 16, eTransactions = 32, eManageUsers = 64 };

struct strClientData
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool ClientMark = false;
};

struct strUser
{
    string UserName, PassWord;
    short Permission = 0;
    bool UserMark = false;
};

strUser CurrentUser;

// Declarations .
void Login();
void ShowTransactionsMenu();
void _PrintHeaderInOrder(enOption Opstion);
void _PrintClientCard(strClientData Client);
void RunBankSystem();
vector<strUser> LoadUsersDataFromFile(const string FileName);
bool FindUserByUserName(string UserName, vector<strUser> vUsers, strUser& User);
void GoBackToManageUsersMenue();
void GoBackToMainMenu();


bool HasPermission(short Permission)
{
    if (CurrentUser.Permission == enPermission::eAll)
        return 1;
    else if (CurrentUser.Permission & Permission)
        return 1;
    else
        return 0;
}

void ShowAccessDeniedMessage()
{
    cout << "------------------------------------------------------------------------\n";
    cout << "Access Denied!! \nYou dont Have Permission To Do this ,Please Conact Your Admin.";
        cout << "\n------------------------------------------------------------------------\n";
}

strClientData ConvertClientLineToFullStruct(string str, string Delim = "#//#");

string ReadString(string Messege)
{
    cout << Messege;
    string x;
    getline(cin >> ws, x);

    return x;
}

short ReadAnOpstion(string Messege, short From = 1, short To = 8)
{
    short Chosen = 0;

    while (true)
    {
        cout << Messege;
        cin >> Chosen;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
           
            continue;
        }

        if (Chosen<From || Chosen>To)
        {
          continue;
        }
        
            return Chosen;
    }
}

bool IsClientExistsUsingAccountNumber(string AccountNumber, string FileName)
{
    fstream File;

    File.open(FileName, ios::in);

    if (File.is_open())
    {
        strClientData Client;
        string Line;

        while (getline(File, Line))
        {
            Client = ConvertClientLineToFullStruct(Line, "#//#");

            if (Client.AccountNumber == AccountNumber)
            {
                File.close();
                return true;
            }
        }

        File.close();

    }


    return false;
}

strClientData ReadNewClient()
{
    strClientData Client;



    cout << "\nPlease enter Account number: ";
    getline(cin >> ws, Client.AccountNumber);

    while (IsClientExistsUsingAccountNumber(Client.AccountNumber, ClientDataFile))
    {
        cout << "\nAccount with number [" << Client.AccountNumber << "] is already exists . Enter another : ";
        getline(cin >> ws, Client.AccountNumber);
    }

    Client.PinCode = ReadString("\nPlease enter Pin code: ");

    Client.Name = ReadString("\nPlease enter Name: ");

    Client.Phone = ReadString("\nPlease enter Phone: ");

    cout << "\nPlease enter Account balance : ";
    cin >> Client.AccountBalance;

    return Client;
}

vector <string> SplitString(string str, string Delim)
{
    vector <string> vWords;
    string Word = "";

    short Pos = 0;

    while ((Pos = str.find(Delim)) != std::string::npos)
    {
        Word = str.substr(0, Pos);

        if (Word != "")
        {
            vWords.push_back(Word);
        }

        str.erase(0, Pos + Delim.length());
    }

    if (str != "")
    {
        vWords.push_back(str);
    }

    return vWords;
}

string ConvertClientRecordToLine(strClientData ClientData, string Delim)
{
    string RecordLine;
    RecordLine += ClientData.AccountNumber + Delim;
    RecordLine += ClientData.PinCode + Delim;
    RecordLine += ClientData.Name + Delim;
    RecordLine += ClientData.Phone + Delim;
    RecordLine += to_string(ClientData.AccountBalance);


    return RecordLine;

}

strClientData ConvertClientLineToFullStruct(string str, string Delim)
{
    vector <string> vSplitedString = SplitString(str, Delim);

    strClientData ClientData;

    ClientData.AccountNumber = vSplitedString[0];
    ClientData.PinCode = vSplitedString[1];
    ClientData.Name = vSplitedString[2];
    ClientData.Phone = vSplitedString[3];
    ClientData.AccountBalance = stod(vSplitedString[4]);

    return ClientData;
}

vector <strClientData> LoadClientDataFromFile(const string FileName)
{
    fstream File;
    vector <strClientData> vClients;

    File.open(FileName, ios::in);

    string Line;

    if (File.is_open())
    {
        strClientData Client;

        while (getline(File, Line))
        {
            Client = ConvertClientLineToFullStruct(Line);

            vClients.push_back(Client);
        }
        File.close();
    }

    return vClients;
}


//Add Clients .
void AddRecordToFile(const string FileName, const string DataLine)
{
    fstream File;

    File.open(FileName, ios::out | ios::app);

    if (File.is_open())
    {
        File << DataLine << endl;

        File.close();
    }
}

void AddClient()
{
    strClientData Client;

    Client = ReadNewClient();
    AddRecordToFile(ClientDataFile, ConvertClientRecordToLine(Client, "#//#"));
}

void AddClients()
{
        char Add = 'y';
while (toupper(Add) == 'Y')
 {
    cout << "Adding new client :\n\n";

    AddClient();


    cout << "\nClient added successfully, Do you want add a new client Y/N : ";
    cin >> Add;

  }

}


//Find And Delete Clients .
bool FindClientByAccountNumber(string AccountNumber, vector <strClientData> vClients, strClientData& Client)
{


    for (strClientData& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;

            return true;
        }
    }

    return false;
}

void MarkClientToDelete(string AccountNumber, vector <strClientData>& vClients)
{
    for (strClientData& c : vClients)
    {
        if (c.AccountNumber == AccountNumber)
        {
            c.ClientMark = true;
        }
    }
}

void SaveClientToFile(string FileName, vector <strClientData> vClients)
{
    fstream File;

    File.open(FileName, ios::out);

    if (File.is_open())
    {
        string Line = "";

        for (strClientData& c : vClients)
        {
            if (c.ClientMark == false)
            {
                Line = ConvertClientRecordToLine(c, "#//#");

                File << Line << endl;
            }
        }

        File.close();
    }
}

void DeleteClientFromFile(string AccountNumber, vector <strClientData>& vClients)
{

    strClientData Client;
    char Answer = 'y';


    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {


        _PrintClientCard(Client);

        cout << "\n\n Are you sure you want to delete this client Y/N ?? ";
        cin >> Answer;

        if (toupper(Answer)=='Y')
        {
            MarkClientToDelete(AccountNumber, vClients);
            SaveClientToFile(ClientDataFile, vClients);

            //Refresh vector with last changes .
            vClients = LoadClientDataFromFile(ClientDataFile);

            cout << "\n\nClient Deleted Succfully.\n";

        }
    }
    else
    {
        cout << "\n\nSorry client is not found .\n\n";
    }


}

//Upadate Client .
strClientData ChangeClient(string AccountNumber)
{
    strClientData c;

    c.AccountNumber = AccountNumber;

    cout << "\nPlease enter Pin Code : ";
    getline(cin >> ws, c.PinCode);
    c.Name = ReadString("\nPlease enter Name : ");
    c.Phone = ReadString("\nPlease enter Phone : ");
    c.AccountBalance = stod(ReadString("\nPlease enter Account Balance : "));

    return c;
}
bool UpdateClient(string AccountNumber, vector <strClientData>& vClients)
{
    strClientData Client;
    char Answer = 'y';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {


        _PrintClientCard(Client);

        cout << "\n Are you sure you want to update this client informations Y/N ?? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {

            for (strClientData& c : vClients)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClient(AccountNumber);
                    break;
                }
            }


            SaveClientToFile(ClientDataFile, vClients);


            cout << "\nCLient updated succfully .";
            return 1;
        }
    }
    else
    {
        cout << "\nClient not found !!";

        return 0;
    }

}


//Print Data .
void _PrintClientCard(strClientData Client)
{
    cout << "\nClient Card\n";
    cout << "----------------------------------------------\n";
    cout << "Account Number : " << Client.AccountNumber << endl;
    cout << "Pin Code       : " << Client.PinCode << endl;
    cout << "Client Name    : " << Client.Name << endl;
    cout << "Phone          : " << Client.Phone << endl;
    cout << "Balance        : " << Client.AccountBalance << endl;
    cout << "----------------------------------------------\n";
    cout << endl;

}

void _PrintClientRecord(strClientData Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(10) << Client.PinCode;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.Phone;
    cout << "| " << left << setw(12) << Client.AccountBalance;
}

void _PrintAllClientsData(vector <strClientData> vClients)
{
    cout << "\n\t\t\t\t\tClients List  (" << vClients.size() << ") Client(s) \n";
    cout << "----------------------------------------------------------------------------------------------------\n\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n\n----------------------------------------------------------------------------------------------------\n";

    for (strClientData& Client : vClients)
    {
        _PrintClientRecord(Client);
        cout << endl;
    }

    cout << "\n----------------------------------------------------------------------------------------------------\n";

}

void _PrintHeaderInOrder(enOption Opstion)
{
    switch (Opstion)
    {
    case Add:
        cout << "=============================================================================\n";
        cout << "                                  Add Client Screen                         \n";
        cout << "=============================================================================\n\n";

        break;

    case Update:
        cout << "================================================================================\n";
        cout << "                                  Update Client Screen                         \n";
        cout << "================================================================================\n\n";

        break;

    case Delete:
        cout << "================================================================================\n";
        cout << "                                  Delete Client Screen                         \n";
        cout << "================================================================================\n\n";

        break;

    case Find:
        cout << "==============================================================================\n";
        cout << "                                  Find Client Screen                         \n";
        cout << "==============================================================================\n\n";

        break;

    case Exit:
        cout << "==============================================================================\n";
        cout << "                                  Logut Screen                         \n";
        cout << "==============================================================================\n\n";

        break;

    default:
        cout << ".";

    }

}

void _PrintMainMenu()
{
    system("cls");

    cout << "=========================================\n";
    cout << "           Main Menu Screen              \n";
    cout << "=========================================\n\n";

    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";

    cout << "=========================================\n";

}

void _PrintUserRecord(const strUser User)
{
    cout << "| " << setw(15) << User.UserName;
    cout << "| " << setw(15) << User.PassWord;
    cout << "| " << setw(12)  << User.Permission;
}

void _PrintUserCard(strUser User)
{
    cout << "\nUser Card\n";
    cout << "-----------------------\n";
    cout << "User Name : " << User.UserName << endl;
    cout << "Pass Word : " << User.PassWord << endl;
    cout << "Permesion : " << User.Permission << endl;
    cout << "-----------------------\n";
    cout << endl;

}

// Transactions .

void _PrintClientsBalances(strClientData Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;

    cout << "| " << left << setw(40) << Client.Name;

    cout << "| " << left << setw(12) << Client.AccountBalance;
}

bool DepositBalanceByAccountNumber(string AccountNumber, double Amount, vector <strClientData> vCLients)
{
    char Answer = 'y';
    cout << "\n\nAre you sure you want to perform this transaction ? [Y-N]  ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        for (strClientData& c : vCLients)
        {
            if (c.AccountNumber == AccountNumber)
            {
                c.AccountBalance += Amount;
                SaveClientToFile(ClientDataFile, vCLients);
                cout << "\n\nDone successfully , New Balance Is : " << c.AccountBalance;

                return true;
            }
        }

        return false;
    }
}

void ShowDepositScreen()
{
    cout << "================================================================================\n";
    cout << "                                  Deposit Secreen                         \n";
    cout << "================================================================================\n\n";

    vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);
    strClientData Client;
    string AccountNumber = ReadString("\nPlease enter account number to deposit : ");

    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\n\nClient with account number [" << AccountNumber << "] is not exists .\n" << endl;
        AccountNumber = ReadString("\n\nPlease enter account number  : ");
    }

    cout << endl;

    _PrintClientCard(Client);

    double Amount = 0;
    cout << "Please enter how much do you want to deposit ? ";
    cin >> Amount;

    DepositBalanceByAccountNumber(AccountNumber, Amount, vClients);
}

void ShowWithdrawScreen()
{
    cout << "================================================================================\n";
    cout << "                                  Withdraw Secreen                         \n";
    cout << "================================================================================\n\n";

    vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);
    strClientData Client;
    string AccountNumber = ReadString("\nPlease enter account number to Withdraw : ");

    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\n\nClient with account number [" << AccountNumber << "] is not exists .\n" << endl;
        AccountNumber = ReadString("\n\nPlease enter account number  : ");
    }

    cout << endl;

    _PrintClientCard(Client);

    double Amount = 0;
    cout << "Please enter how much do you want to Wirhdraw : ";
    cin >> Amount;

    while (Amount > Client.AccountBalance)
    {
        cout << "\nAmount Exeeds the balance ,You can withdraw up to " << Client.AccountBalance << endl;
        cout << "\n\nPlease enter how much do you want to Wirhdraw : ";
        cin >> Amount;
    }

    DepositBalanceByAccountNumber(AccountNumber, Amount * -1, vClients);
}

void ShowTotalBalancesScreen()
{
    vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);

    cout << "\n\t\t\t\t\tClients List  (" << vClients.size() << ") Client(s) \n";
    cout << "----------------------------------------------------------------------------------------------------\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n\n----------------------------------------------------------------------------------------------------\n";

    double TotalBalances = 0;
    for (strClientData& Client : vClients)
    {
        _PrintClientsBalances(Client);
        TotalBalances += Client.AccountBalance;
        cout << endl;
    }

    cout << "\n----------------------------------------------------------------------------------------------------" << endl;

    cout << "\t\t\t\t  Total Balances : " << TotalBalances << endl;;
}

void GoBackToTransactionsMenu()
{
    cout << "\n\nPress any key to return to Transaction menu...";
    system("pause>0");
    ShowTransactionsMenu();
}

void PerformTransactionsOption(enTransOpsion Chosen)
{
    switch (Chosen)
    {
    case Deposit:
    {
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenu();
        break;
    }

    case Withdraw:
    {
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionsMenu();
        break;
    }

    case TotalBalances:
    {
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionsMenu();
        break;
    }

    case MainMenu:
    {
        return;
    }

    default:
    {
        system("cls");
        cout << "\nWrong option.\n";

        GoBackToTransactionsMenu();
    }
    }
}

void ShowTransactionsMenu()
{
    system("cls");

    cout << "\n"
        << "=====================================================\n"
        << "                Transactions Menu Screen             \n"
        << "=====================================================\n\n"
        << "  [1] Deposit.\n"
        << "  [2] Withdraw.\n"
        << "  [3] Total Balances.\n"
        << "  [4] Main Menu.\n\n"
        << "=====================================================\n";

    PerformTransactionsOption((enTransOpsion)ReadAnOpstion("Please enter your choise [1-4] : ",1,4));
}


// Manage users things .

short ReadPermissionsSet()
{
    short Permission = 0;

    char Answer = 'y';
    
    cout << "Please Choose what access you want to give .\n\n ";

    cout << "Do you want to five full access Y/N : ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
        Permission = -1;
    else
    {
        cout << "\n\nShow client list Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eShowClientsList;

        cout << "\nAdd client Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eAddClient;

        cout << "\nUpdate client Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eUpdateClient;

        cout << "\nDelete client  Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eDeleteClient;

        cout << "\nFind client  Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eFindClients;

        cout << "\nTransaction client  Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eTransactions;

        cout << "\nManage users client  Y/N : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            Permission += enPermission::eManageUsers;
    }


    return Permission;
}

strUser ReadNewUser()
{
    strUser User;
    vector <strUser> vUsers = LoadUsersDataFromFile(UsersDataFile);

    cout << "Please enter these info below : \n\nUserName : ";
    cin >> User.UserName;

    while (FindUserByUserName(User.UserName, vUsers, User))
    {
        cout << "\nThis user is already Exists !! ,Please enter another user name : ";
        cin >> User.UserName;
    }

    cout << "Pass Word : ";
    cin >> User.PassWord;

    User.Permission = ReadPermissionsSet();
   
    return User;
}

string ConvertUserToLine(strUser User, string Delim)
{
    string RecordLine;
    RecordLine += User.UserName + Delim;
    RecordLine += User.PassWord + Delim;

    RecordLine += to_string(User.Permission);

    


    return RecordLine;

}

void SaveUserToFile(string FileName, vector <strUser> vUsers)
{
    fstream File;

    File.open(FileName, ios::out);

    if (File.is_open())
    {
        string Line = "";

        for (strUser& U : vUsers)
        {
            if (U.UserMark == false)
            {
                Line = ConvertUserToLine(U, "#//#");

                File << Line << endl;
            }
        }

        File.close();
    }
}

bool FindUserByUserName(string UserName, vector <strUser> vUsers, strUser& User)
{
    for (strUser& U : vUsers)
    {
        if (U.UserName == UserName)
        {
            User = U;

            return true;
        }
    }

    return false;
}

bool FindUserByUserNameAndPassWord(string& UserName, string& PassWord,strUser& User)
{
    vector <strUser> vUsers = LoadUsersDataFromFile(UsersDataFile);

    if (FindUserByUserName(UserName, vUsers, CurrentUser))
    {
        if (CurrentUser.PassWord == PassWord)
            return 1;
        else
            return 0;
    }
    else
    {
        return 0;
    }

}

void MarkUserToDelete(const string UserName, vector <strUser>& vUsers)
{
    for (strUser& User : vUsers)
    {
        if (User.UserName == UserName)
            User.UserMark = true;
    }
}

strUser ConvertUserRecordToFullStruct(string str, string Delim)
{
    vector <string> vSplitedString = SplitString(str, Delim);

    strUser User;

    User.UserName = vSplitedString[0];
    User.PassWord = vSplitedString[1];
    User.Permission = stoi(vSplitedString[2]);
    

    return User;
}

vector <strUser> LoadUsersDataFromFile(const string FileName)
{
    fstream File;
    vector <strUser> vUsers;

    File.open(FileName, ios::in);

    string Line;

    if (File.is_open())
    {
        strUser User;

        while (getline(File, Line))
        {
            User = ConvertUserRecordToFullStruct(Line,"#//#");

            vUsers.push_back(User);
        }
        File.close();
    }

    return vUsers;
}

void AddUser()
{
    strUser User;

    User = ReadNewUser();
    AddRecordToFile(UsersDataFile, ConvertUserToLine(User, "#//#"));
}

void AddUsers()
{
    char Continue = 'y';

    while (toupper(Continue) == 'Y')
    {

        AddUser();

        cout << "\n\nUser added successfully .\nDo you want to add a more users Y/N : ";
        cin >> Continue;
    }
}

void DeleteUserFromFile(const string& UserName, vector <strUser>& vUsers)
{
    strUser User;
    char Answer = 'y';

    if (FindUserByUserName(UserName,vUsers, User))
    {

        _PrintUserCard(User);

        cout << "\n\n Are you sure you want to delete this client Y/N ?? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            MarkUserToDelete(UserName, vUsers);
            SaveUserToFile(UsersDataFile, vUsers);

            //Refresh vector with last changes .
            vUsers = LoadUsersDataFromFile(UsersDataFile);

            cout << "\n\nUser Deleted Succfully.\n";

        }
    }
    else
    {
        cout << "\n\nSorry user is not found .\n\n";
    }


}

void UpdateUser(const string& UserName, vector <strUser>& vUsers)
{
    strUser User;

    if (FindUserByUserName(UserName, vUsers, User))
    {
        char Answer = 'y';

        _PrintUserCard(User);

        cout << "\n Are you sure you want to update this user informations Y/N ?? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (strUser& U : vUsers)
            {
                if (U.UserName == UserName)
                {
                    cout << "\n\n";
                    cout << "Please enter Password : ";
                    cin >> U.PassWord;

                    cout << "\n";
                    U.Permission = ReadPermissionsSet();
                }
              
            }

            SaveUserToFile(UsersDataFile, vUsers);

            cout << "\n\nUser updated successfully .\n\n";
        }
    }
    else
    {
        cout << "\n\nSorry user is not found .\n\n";
    }
}

// Manage users .

void ShowFindUserScreen()
{

    cout << "=============================================================================\n";
    cout << "                                  Find User Secreen                         \n";
    cout << "=============================================================================\n\n";

    vector <strUser> vUsers = LoadUsersDataFromFile(UsersDataFile);
    strUser User;
    string UserName = ReadString("Please enter the user name : ");

    if (FindUserByUserName(UserName, vUsers, User))
    {
        _PrintUserCard(User);
    }
    else
    {
        cout << "\nClient with Account Number[" << UserName << "] is not found!";
    }

}

void ShowUpdateUserScreen()
{
    cout << "=============================================================================\n";
    cout << "                                  Update User Secreen                         \n";
    cout << "=============================================================================\n\n";

    vector <strUser> vUser = LoadUsersDataFromFile(UsersDataFile);

    string UserName = ReadString("Please enter User name to Update user : ");

    UpdateUser(UserName, vUser);
}

void ShowUsersListScreen()
{
    vector <strUser> vUsers = LoadUsersDataFromFile(UsersDataFile);

    cout << "\n\tUsers List (" << vUsers.size() << ") Client(s) \n";
    cout << "---------------------------------------------\n\n";
    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(15) << "Password";
    cout << "| " << left << setw(12) << "Permesion";
    cout << "\n\n---------------------------------------------\n";


    for (strUser& User : vUsers)
    {
        _PrintUserRecord(User);

        cout << endl;
    }

    cout << "\n---------------------------------------------\n";

}

void ShowAddUserScreen()
{
    cout << "=============================================================================\n";
    cout << "                                  Add User Secreen                         \n";
    cout << "=============================================================================\n\n";

    AddUsers();
}

void ShowDeleteUserScreen()
{
    cout << "=============================================================================\n";
    cout << "                                  Delete User Secreen                         \n";
    cout << "=============================================================================\n\n";

    strUser User;
    vector <strUser> vUsers = LoadUsersDataFromFile(UsersDataFile);

    string UserName = ReadString("Please enter user name to delete : ");

    DeleteUserFromFile(UserName, vUsers);
}


void PerformManageUsersOption(enManageUsers Chosen)
{
    switch (Chosen)
    {
    case enUsersList:
    {
        system("cls");
        ShowUsersListScreen();
        GoBackToManageUsersMenue();
        break;
    }

    case enAddUser:
    {
        system("cls");
        ShowAddUserScreen();
        GoBackToManageUsersMenue();
        break;
    }

    case enDeleteUser:
    {
        system("cls");
        ShowDeleteUserScreen();
        GoBackToManageUsersMenue();
        break;
    }

    case enFindUser:
    {
        system("cls");
        ShowFindUserScreen();
        GoBackToManageUsersMenue();
        break;
    }

    case enUpdateUser:
    {
        system("cls");
        ShowUpdateUserScreen();
        GoBackToManageUsersMenue();
        break;
    }

    case enMainMenuUser:
    {
        GoBackToMainMenu();
        break;
    }

    default:
    {
        system("cls");
        cout << "\nWrong option.\n";
        GoBackToMainMenu();
    }
    }
}

// Show .

void ShowManageUsersScreen()
{
    if (!HasPermission(enPermission::eManageUsers))
    {
        ShowAccessDeniedMessage();
    }
    else
    {
        system("cls");

        cout << "\n"
            << "=====================================================\n"
            << "                Manage Users Menue             \n"
            << "=====================================================\n\n"
            << "\t\t[1] Users list.\n"
            << "\t\t[2] Add new user.\n"
            << "\t\t[3] Delete user.\n"
            << "\t\t[4] Update user.\n"
            << "\t\t[5] find user.\n"
            << "\t\t[6] Main menu.\n"
            << "=====================================================\n";

        PerformManageUsersOption((enManageUsers)ReadAnOpstion("Please enter your choise [1-6] : ",1,6));
    }
}

void GoBackToManageUsersMenue()
{
    cout << "Press any key to back Manage users menu ...";
    system("pause>0");
    ShowManageUsersScreen();
}

void ShowAllClientScreen()
{

    if (!HasPermission(enPermission::eShowClientsList))
    {
        ShowAccessDeniedMessage();
    }
    else
    {
        vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);

        cout << "\n\t\t\t\t\tClients List  (" << vClients.size() << ") Client(s) \n";
        cout << "----------------------------------------------------------------------------------------------------\n\n";
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n\n----------------------------------------------------------------------------------------------------\n";

        for (strClientData& Client : vClients)
        {
            _PrintClientRecord(Client);
            cout << endl;
        }

        cout << "\n----------------------------------------------------------------------------------------------------\n";
    }
}

void ShowAddClientsScreen()
{

    if (!HasPermission(enPermission::eAddClient))
    {
        ShowAccessDeniedMessage();
    }
    else
    {
        _PrintHeaderInOrder(enOption::Add);

        AddClients();
    }
}

void ShowDeleteScreen()
{

    if (!HasPermission(enPermission::eDeleteClient))
    {
        ShowAccessDeniedMessage();
    }
    else
    {
        _PrintHeaderInOrder(enOption::Delete);

        vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);

        string AccountNumber = ReadString("Please enter account number to Delete : ");

        DeleteClientFromFile(AccountNumber, vClients);
    }
}

void ShowUpdateClientScreen()
{

    if (!HasPermission( enPermission::eUpdateClient))
    {
        ShowAccessDeniedMessage();
    }
    else
    {
        _PrintHeaderInOrder(enOption::Update);

        vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);

        string AccountNumber = ReadString("Please enter account number to Update : ");

        UpdateClient(AccountNumber, vClients);
    }
}

void ShowFindClientScreen()
{
    if (!HasPermission(enPermission::eFindClients))
    {
        ShowAccessDeniedMessage();
    }
    else
    {

        _PrintHeaderInOrder(enOption::Find);

        strClientData Client;
        vector <strClientData> vClients = LoadClientDataFromFile(ClientDataFile);

        string AccountNumber = ReadString("Please enter account number to Find : ");

        if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        {
            _PrintClientCard(Client);
        }
        else
        {
            cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";
        }
    }
}

void GoBackToMainMenu()
{
    cout << "Press any key to back maine menu ...";
    system("pause>0");
    RunBankSystem();
}

void PerformMainMenueOpstion(enOption Chosen)
{
    switch (Chosen)
    {
    case Show:
    {
        system("cls");
        ShowAllClientScreen();
        GoBackToMainMenu();
        break;
    }

    case Add:
    {
        system("cls");
        ShowAddClientsScreen();
        GoBackToMainMenu();
        break;
    }

    case Delete:
    {
        system("cls");

        ShowDeleteScreen();
        GoBackToMainMenu();
        break;
    }

    case Update:
    {
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenu();
        break;
    }

    case Find:
    {
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenu();
        break;
    }

    case Transactions:
    {
        system("cls");
        ShowTransactionsMenu();
        GoBackToMainMenu();
        break;
    }

    case ManageUsers:
    {
        system("cls");
        ShowManageUsersScreen();
        GoBackToMainMenu();
        break;
    }

    case Exit:
    {

        system("cls");
        Login();

        break;
    }

    default:
    {
        system("cls");
        cout << "\nWrong option.\n";

        GoBackToMainMenu();
        break;
    }
    }
}

void RunBankSystem()
{
    _PrintMainMenu();

    PerformMainMenueOpstion((enOption)ReadAnOpstion("Please enter your choice : "));

}

bool LoadUserInfo(string UserName,string PassWord)
{
    if (FindUserByUserNameAndPassWord(UserName, PassWord, CurrentUser))
        return 1;
    else
        return 0;
}

void Login()
{
    bool LogInFailed = 0;

    string UserName = "";
    string PassWord = "";

    do
    {
        system("cls");

        cout << "===========================\n";
        cout << "\tLogin Screen\n";
        cout << "===========================\n";

        if (LogInFailed)
        {
            cout << "Invalid Username/PassWord! \n";
        }

        cout << "\nUser Name : ";
        cin >> UserName;

        cout << "PassWord  : ";
        cin >> PassWord;

        LogInFailed = !LoadUserInfo(UserName,PassWord);

    } while (LogInFailed);

    RunBankSystem();
}


int main()
{
    Login();

    return 0;
}