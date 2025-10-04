#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

// Forward Declarations
void ShowMainMenuScreen();
void TransactionsMenu();
void ManageUserMenu();
void Login();
void ShowManageUsersMenuScreen();
void ShowTransactionsMenuScreen();
void GoBackToTransactionsMenu();
void GoBackToMainMenu();
void GoBackToManageUsersMenu();
void PerformMainMenuOption(short MainMenuOption);

enum enMainMenu
{
    OPTION_SHOW_CLIENTS = 1,
    OPTION_ADD_CLIENT = 2,
    OPTION_DELETE_CLIENT = 3,
    OPTION_UPDATE_CLIENT = 4,
    OPTION_FIND_CLIENT = 5,
    OPTION_TRANSACTIONS = 6,
    OPTION_MANAGE_USERS = 7,
    OPTION_LOGOUT = 8,
    OPTION_EXIT = 9
};

enum enTransactionsMenu
{
    OPTION_DEPOSIT = 1,
    OPTION_WITHDRAW = 2,
    OPTION_TOTAL_BALANCES = 3,
    OPTION_MAIN_MENU = 4
};

enum enManageUsersMenu
{
    OPTION_LIST_USERS = 1,
    OPTION_ADD_USER = 2,
    OPTION_DELETE_USER = 3,
    OPTION_UPDATE_USER = 4,
    OPTION_FIND_USER = 5,
    OPTION_MAIN_MENU_BACK = 6
};

enum enPermissions
{
    PERMISSION_ALL = -1,
    PERMISSION_SHOW_CLIENTS = 1,
    PERMISSION_ADD_CLIENT = 2,
    PERMISSION_DELETE_CLIENT = 4,
    PERMISSION_UPDATE_CLIENT = 8,
    PERMISSION_FIND_CLIENT = 16,
    PERMISSION_TRANSACTIONS = 32,
    PERMISSION_MANAGE_USERS = 64,
};

struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool Delete = false;
};

struct stUser
{
    string Username = "";
    string Password = "";
    int Permission = 0;
    bool MarkToDelete = false;
};

// Global Variables
string FileName = "Clients.txt";
string UsersFileName = "Users.txt";
stUser CurrentUser;

// ==================== UTILITY FUNCTIONS ====================

vector<string> SplitString(string str, string delim)
{
    vector<string> Words;
    string Word = "";
    int pos = 0;
    
    while ((pos = str.find(delim)) != string::npos)
    {
        Word = str.substr(0,pos);
        if (Word != "")
        {
            Words.push_back(Word);
        }
        str.erase(0, pos + delim.length());
    }
    
    if (str != "")
    {
        Words.push_back(str);
    }
    
    return Words;
}

bool CheckPermission(enPermissions Permission)
{
    if (CurrentUser.Permission == enPermissions::PERMISSION_ALL)
    {
        return true;
    }
    return ((Permission & CurrentUser.Permission) == Permission);
}

// ==================== CLIENT DATA FUNCTIONS ====================

string ConvertRecordToLine(stClient Client, string Separator = "#//#")
{
    string Line = "";
    Line += Client.AccountNumber + Separator;
    Line += Client.PinCode + Separator;
    Line += Client.Name + Separator;
    Line += Client.Phone + Separator;
    Line += to_string(Client.AccountBalance);
    return Line;
}

stClient ConvertLineToRecord(string Line, string Separator = "#//#")
{
    vector<string> v1 = SplitString(Line, Separator);
    stClient Client;
    
    if (v1.size() >= 5)
    {
        Client.AccountNumber = v1[0];
        Client.PinCode = v1[1];
        Client.Name = v1[2];
        Client.Phone = v1[3];
        Client.AccountBalance = stod(v1[4]);
    }
    
    return Client;
}

vector<stClient> LoadClientsDataFromFile(string FileName)
{
    vector<stClient> clients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line = "";
        while (getline(MyFile, Line))
        {
            stClient Client = ConvertLineToRecord(Line);
            clients.push_back(Client);
        }
        MyFile.close();
    }
    
    return clients;
}

vector<stClient> SaveClientsDataToFile(string FileName, vector<stClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        for(auto & Client : vClients)
        {
            if (Client.Delete == false)
            {
                MyFile << ConvertRecordToLine(Client) << endl;
            }
        }
        MyFile.close();
    }
    
    return vClients;
}

void AddDataLineToFile(string FileName, string Line)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);
    
    if (MyFile.is_open())
    {
        MyFile << Line << endl;
        MyFile.close();
    }
}

// ==================== CLIENT MANAGEMENT FUNCTIONS ====================

stClient ReadNewClient()
{
    stClient Client;
    cout << "Enter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);
    cout << "Enter PinCode? ";
    getline(cin, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}

void PrintClientRecord(stClient Client)
{
    cout << "\n\nThe following Are Client Details:\n";
    cout << "-----------------------------------------\n";
    cout << "Account Number: " << Client.AccountNumber << endl;
    cout << "Pin Code: " << Client.PinCode << endl;
    cout << "Name: " << Client.Name << endl;
    cout << "Phone: " << Client.Phone << endl;
    cout << "Account Balance: " << Client.AccountBalance << endl; 
    cout << "-----------------------------------------\n";
}

void PrintClientCard(stClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(10) << Client.PinCode;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.Phone;
    cout << "| " << left << setw(12) << Client.AccountBalance;
}

void PrintAllClientsData(vector<stClient> vClient)
{
    cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s).";
    cout << "\n-----------------------------------------------------------------------------------------------------\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n-----------------------------------------------------------------------------------------------------\n" << endl;

    for (stClient Client : vClient)
    {
        PrintClientCard(Client);
        cout << endl;
    }
    cout << "\n-----------------------------------------------------------------------------------------------------\n" << endl;
}

bool ClientSearch(string AccountNumber, vector<stClient>& vClients, stClient& Client)
{
    for(auto& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

bool MarkClientToDelete(string AccountNumber, vector<stClient>& vClients)
{
    for(auto & C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.Delete = true;
            return true;
        }
    }
    return false;
}

string ReadAccountNumber()
{ 
    string AccountNumber = "";
    cout << "Enter Account Number: ";
    cin >> AccountNumber;
    return AccountNumber;     
}

// ==================== CLIENT OPERATIONS ====================

void AddNewClientToSystem()
{
    stClient Client = ReadNewClient();
    AddDataLineToFile(FileName, ConvertRecordToLine(Client));
}

void AddClientsScreen()
{
    if (!CheckPermission(enPermissions::PERMISSION_ADD_CLIENT))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        return;
    }

    char AddMore = 'Y';
    do
    {
        cout << "----------------------------------\n";
        cout << "       Adding New Client\n";
        cout << "----------------------------------\n";
        AddNewClientToSystem();
        cout << "Client Added Successfully, Do You Want To Add More Clients? (Y/N) ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

void ShowAllClientsScreen()
{
    if (!CheckPermission(enPermissions::PERMISSION_SHOW_CLIENTS))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        return;
    }
    
    vector<stClient> vClients = LoadClientsDataFromFile(FileName);
    PrintAllClientsData(vClients);
}

void FindClientScreen()
{
    if (!CheckPermission(enPermissions::PERMISSION_FIND_CLIENT))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        return;
    }

    vector<stClient> vClient = LoadClientsDataFromFile(FileName);
    stClient Client;

    cout << "----------------------------------\n";
    cout << "       Find Client Screen\n";
    cout << "----------------------------------\n\n";

    string AccountNumber = ReadAccountNumber();
    
    if(ClientSearch(AccountNumber, vClient, Client))
    {
        PrintClientRecord(Client);
    }
    else
    {
        cout << "Client with account number " << AccountNumber << " was not found\n";
    }
}

stClient ChangeClientRecord(string AccountNumber)
{
    stClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client; 
}

bool UpdateClientData(string AccountNumber, vector<stClient>& vClients)
{
    stClient Client;
    char Answer = 'Y';

    if (ClientSearch(AccountNumber, vClients, Client))
    {
        PrintClientRecord(Client);
        cout << "\n\nDo You Want To Update This Client Data? (Y/N) ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            for(auto & C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveClientsDataToFile(FileName, vClients);
            cout << "\nClient Was Updated Successfully. ";
            return true;
        }
    }
    else
    {
        cout << "Client With Account Number (" << AccountNumber << ") Not Found!";
    }
    
    return false;
}

void UpdateClientInfoScreen()
{
    if (!CheckPermission(enPermissions::PERMISSION_UPDATE_CLIENT))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        return;
    }

    vector<stClient> vClient = LoadClientsDataFromFile(FileName);
    stClient Client;

    cout << "----------------------------------\n";
    cout << "       Update Client Screen\n";
    cout << "----------------------------------\n\n";

    string AccountNumber = ReadAccountNumber();
    
    UpdateClientData(AccountNumber, vClient);
}

bool DeleteClientDataByAccountNumber(vector<stClient>& vClients, string AccountNumber)
{
    stClient Client;
    char Answer = 'Y';

    if(ClientSearch(AccountNumber, vClients, Client))
    {
        PrintClientRecord(Client);
        cout << "\n\nDo You Want To Delete This Client? (Y/N) ";
        cin >> Answer;
        
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientToDelete(AccountNumber, vClients);   
            SaveClientsDataToFile(FileName, vClients);
            cout << "\nClient Was Deleted Successfully. \n";
            return true;
        }
    }
    else
    {
        cout << "Client With Account Number (" << AccountNumber << ") Not Found!";
    }
    
    return false;
}

void DeleteClientScreen()
{
    if (!CheckPermission(enPermissions::PERMISSION_DELETE_CLIENT))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        return;
    }

    vector<stClient> vClient = LoadClientsDataFromFile(FileName);
    stClient Client;

    cout << "----------------------------------\n";
    cout << "       Delete Client Screen\n";
    cout << "----------------------------------\n\n";

    string AccountNumber = ReadAccountNumber();
    DeleteClientDataByAccountNumber(vClient, AccountNumber);
}

// ==================== TRANSACTIONS FUNCTIONS ====================

double ReadDepositAmount()
{
    double amount = 0;
    cout << "Please Enter Deposit Amount: ";
    cin >> amount;
    return amount;
}

double ReadWithdrawAmount()
{
    double amount = 0;
    cout << "Please Enter Withdraw Amount: ";
    cin >> amount;
    return amount;
}

void PerformDeposit(double DepositAmount, stClient& Client)
{
    char Answer = 'N';
    cout << "Are you sure you want to make this transaction? (Y/N) ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        Client.AccountBalance += DepositAmount;
        cout << "Transaction done successfully new balance is " << Client.AccountBalance << endl;
    }
}

void DepositScreen()
{
    vector<stClient> vClient = LoadClientsDataFromFile(FileName);
    cout << "----------------------------------\n";
    cout << "          Deposit Screen\n";
    cout << "----------------------------------\n\n";

    string AccountNumber = ReadAccountNumber();
    bool found = false;

    for (auto &C : vClient) 
    {
        if (C.AccountNumber == AccountNumber)
        {
            PrintClientRecord(C);
            double amount = ReadDepositAmount();
            PerformDeposit(amount, C);
            SaveClientsDataToFile(FileName, vClient);
            found = true;
            break;
        }
    }
    
    if (!found)
    {
        cout << "Client with account number " << AccountNumber << " was not found\n";
    }
}

void WithdrawScreen()
{
    vector<stClient> vClient = LoadClientsDataFromFile(FileName);
    cout << "----------------------------------\n";
    cout << "          Withdraw Screen\n";
    cout << "----------------------------------\n\n";

    string AccountNumber = ReadAccountNumber();
    bool found = false;

    for (auto &C : vClient)
    {
        if (C.AccountNumber == AccountNumber)
        {
            PrintClientRecord(C);
            double amount = ReadWithdrawAmount();

            if (amount > C.AccountBalance) 
            {
                cout << "\nInsufficient Balance!\n";
            }
            else
            {
                PerformDeposit(amount * -1, C);
                SaveClientsDataToFile(FileName, vClient);
            }
            found = true;
            break;
        }
    }
    
    if (!found)
    {
        cout << "Client with account number " << AccountNumber << " was not found\n";
    }
}

void PrintClientsBalance(stClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.AccountBalance;
}

void PrintClientsTotalBalance()
{
    vector<stClient> vClient = LoadClientsDataFromFile(FileName);

    cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s).";
    cout << "\n-----------------------------------------------------------------------------------------------------\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n-----------------------------------------------------------------------------------------------------\n" << endl;

    double TotalBalanceSum = 0;

    if (vClient.size() == 0)
    {
        cout << "No Available Clients In The System \n";
    }
    else
    {
        for (stClient Client : vClient)
        {
            PrintClientsBalance(Client);
            cout << endl;
            TotalBalanceSum += Client.AccountBalance;
        }
        cout << "\n-----------------------------------------------------------------------------------------------------\n" << endl;
    }   
    
    cout << "\n\t\t\t\t\tTotal Balance = " << TotalBalanceSum << endl;
}

// ==================== USER DATA FUNCTIONS ====================

string ConvertUsersRecordToLine(stUser User, string Separator = "#//#")
{
    string Line = "";
    Line += User.Username + Separator;
    Line += User.Password + Separator;  
    Line += to_string(User.Permission);  
    return Line;
}

stUser ConvertUsersLineToRecord(string Line, string Separator = "#//#")
{
    vector<string> v1 = SplitString(Line, Separator);
    stUser User;
    
    if (v1.size() >= 3)
    {
        User.Username = v1[0];
        User.Password = v1[1];
        User.Permission = stoi(v1[2]);
    }
    
    return User;
}

vector<stUser> LoadUsersDataFromFile(string UsersFileName)
{
    vector<stUser> users;
    fstream MyFile;
    MyFile.open(UsersFileName, ios::in);

    if (MyFile.is_open())
    {
        string Line = "";
        while (getline(MyFile, Line))
        {
            stUser User = ConvertUsersLineToRecord(Line);
            users.push_back(User);
        }
        MyFile.close();
    }
    
    return users;
}

vector<stUser> SaveUsersDataToFile(string FileName, vector<stUser> vUsers)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        for(auto & User : vUsers)
        {
            if (User.MarkToDelete == false)
            {
                MyFile << ConvertUsersRecordToLine(User) << endl;
            }
        }
        MyFile.close();
    }
    
    return vUsers;
}

void AddUsersDataLineToFile(string UsersFileName, string Line)
{
    fstream MyFile;
    MyFile.open(UsersFileName, ios::out | ios::app);
    
    if (MyFile.is_open())
    {
        MyFile << Line << endl;
        MyFile.close();
    }
}

bool FindUserByUsernameAndPassword(string Username, string Password, stUser& User)
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    for(auto U : vUsers)
    {
        if (U.Username == Username && U.Password == Password)
        {
            User = U;
            return true;
        }
    }
    
    return false;
}

bool MarkUserToDelete(string Username, string Password, vector<stUser>& vUsers)
{
    for(auto & U : vUsers)
    {
        if (U.Username == Username && U.Password == Password)
        {
            U.MarkToDelete = true;
            return true;
        }
    }
    
    return false;
}

// ==================== USER MANAGEMENT FUNCTIONS ====================

void PrintUserRecord(stUser User)
{
    cout << "\n\nThe following Are User Details:\n";
    cout << "-----------------------------------------\n";
    cout << "Username: " << User.Username << endl;
    cout << "Password: " << User.Password << endl;
    cout << "Permissions: " << User.Permission << endl;
    cout << "-----------------------------------------\n";
}

void PrintUserCard(stUser User)
{
    cout << "| " << left << setw(15) << User.Username;
    cout << "| " << left << setw(15) << User.Password;
    cout << "| " << left << setw(12) << User.Permission;
    cout << endl;
}

void SetUserPermissions(stUser& User)
{   
    char Answer;
    cout << "Do you want to give full access? (Y/N): ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        User.Permission = -1;
        return;
    }
    
    User.Permission = 0;
    cout << "Do you want to give access to: \n";

    cout << "Show Clients List? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_SHOW_CLIENTS;
    }
     
    cout << "Add New Client? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_ADD_CLIENT;
    }
     
    cout << "Delete Clients? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_DELETE_CLIENT;
    }
     
    cout << "Update Clients? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_UPDATE_CLIENT;
    }

    cout << "Find Clients? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_FIND_CLIENT;
    }

    cout << "Transactions? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_TRANSACTIONS;
    }

    cout << "Manage Users? (Y/N): ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        User.Permission += enPermissions::PERMISSION_MANAGE_USERS;
    }
}

stUser ReadNewUser()
{
    stUser User;
    cout << "Enter Username? ";
    getline(cin >> ws, User.Username);
    cout << "Enter Password? ";
    getline(cin, User.Password);
    SetUserPermissions(User);
    return User;
}

void AddNewUserToSystem()
{
    stUser User = ReadNewUser();
    AddUsersDataLineToFile(UsersFileName, ConvertUsersRecordToLine(User));
}

void AddUserScreen()
{
    char AddMore = 'Y';
    do
    {
        cout << "----------------------------------\n";
        cout << "       Adding New User\n";
        cout << "----------------------------------\n";
        AddNewUserToSystem();
        cout << "User Added Successfully, Do You Want To Add More Users? (Y/N) ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}

void ListUsersScreen()
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);

    cout << "\n\t\t\t\tUsers List (" << vUsers.size() << ") User(s).";
    cout << "\n-------------------------------------------------------------\n" << endl;
    cout << "| " << left << setw(15) << "Username";
    cout << "| " << left << setw(15) << "Password";
    cout << "| " << left << setw(12) << "Permissions";
    cout << "\n-------------------------------------------------------------\n" << endl;

    for (auto U : vUsers)
    {
        PrintUserCard(U);
    }
    
    cout << "\n-------------------------------------------------------------\n" << endl;
}

void FindUserScreen()
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    stUser User;
    string Username, Password;

    cout << "----------------------------------\n";
    cout << "       Find User Screen\n";
    cout << "----------------------------------\n\n";

    cout << "Enter Username: ";
    cin >> Username;
    cout << "Enter Password: ";
    cin >> Password;
    
    if(FindUserByUsernameAndPassword(Username, Password, User))
    {
        PrintUserRecord(User);
    }
    else
    {
        cout << "Invalid Username/Password \n"; 
    }
}

bool DeleteUserByUsernameAndPassword(string Username, string Password, vector<stUser>& vUsers)
{
    char Answer;
    stUser User;
    
    if (FindUserByUsernameAndPassword(Username, Password, User))
    {
        PrintUserRecord(User);
        cout << "\n\nDo You Want To Delete This User? (Y/N) ";
        cin >> Answer;
            
        if (toupper(Answer) == 'Y')
        {
            MarkUserToDelete(Username, Password, vUsers); 
            SaveUsersDataToFile(UsersFileName, vUsers);
            cout << "\nUser Was Deleted Successfully. \n";
            return true;
        }
    }
    
    return false;
}

void DeleteUserScreen()
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username, Password;

    cout << "----------------------------------\n";
    cout << "       Delete User Screen\n";
    cout << "----------------------------------\n\n";

    cout << "Enter Username: ";
    cin >> Username;
    cout << "Enter Password: ";
    cin >> Password;
    
    DeleteUserByUsernameAndPassword(Username, Password, vUsers);
}

void UpdateUserScreen()
{
    vector<stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    stUser User;
    string Username, Password;

    cout << "----------------------------------\n";
    cout << "       Update User Screen\n";
    cout << "----------------------------------\n\n";

    cout << "Enter Username: ";
    cin >> Username;
    cout << "Enter Password: ";
    cin >> Password;
    
    if(FindUserByUsernameAndPassword(Username, Password, User))
    {
        stUser UpdatedUser = ReadNewUser();
        
        for(auto & U : vUsers)
        {
            if (U.Username == Username && U.Password == Password)
            {
                U = UpdatedUser;
                break;
            }
        }
        
        SaveUsersDataToFile(UsersFileName, vUsers);
        cout << "User Updated Successfully!\n";
    }
    else
    {
        cout << "Invalid Username/Password \n";
    }
}

// ==================== MENU NAVIGATION FUNCTIONS ====================

void ShowExitScreen()
{
    cout << "----------------------------------\n";
    cout << "          Program Ends :-)\n";
    cout << "----------------------------------\n\n";
}

void GoBackToMainMenu()
{
    cout << "\nPress Any Key Then Press Enter To Go Back To Main Menu...\n";
    string temp;
    getline(cin >> ws, temp);
    ShowMainMenuScreen();
}

void GoBackToTransactionsMenu()
{
    cout << "\nPress Any Key Then Press Enter To Go Back To Transactions Menu...\n";
    string temp;
    getline(cin >> ws, temp);
    TransactionsMenu();
}

void GoBackToManageUsersMenu()
{
    cout << "\nPress Any Key Then Press Enter To Go Back To ManageUsers Menu...\n";
    string temp;
    getline(cin >> ws, temp);
    ManageUserMenu();
}

// ==================== MENU INPUT FUNCTIONS ====================

short ReadMainMenuOption()
{
    short Choice;
    cout << "Choose What Do You Want To Do [1 to 9]: ";

    while (true)
    {
        if (cin >> Choice && Choice >= 1 && Choice <= 9)
        {
            return Choice;
        }
        else
        {
            cout << "Invalid input, please enter a number between 1 and 9: ";
            cin.clear();                
            cin.ignore(10000, '\n');   
        }
    }
}

short ReadTransactionsMenuOption()
{
    short Choice;
    cout << "Choose What Do You Want To Do [1 to 4]: ";

    while (true)
    {
        if (cin >> Choice && Choice >= 1 && Choice <= 4)
        {
            return Choice;
        }
        else
        {
            cout << "Invalid input, please enter a number between 1 and 4: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

short ReadManageUsersMenuOption()
{
    short Choice;
    cout << "Choose What Do You Want To Do [1 to 6]: ";

    while (true)
    {
        if (cin >> Choice && Choice >= 1 && Choice <= 6)
        {
            return Choice;
        }
        else
        {
            cout << "Invalid input, please enter a number between 1 and 6: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

// ==================== MENU SCREENS ====================

void ShowTransactionsMenuScreen()
{
    cout << "===================================================\n";
    cout << "              Transactions Menu Screen             \n";
    cout << "===================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] TotalBalances.\n";
    cout << "\t[4] MainMenu.\n";
    cout << "===================================================\n";
}

void ShowManageUsersMenuScreen()
{
    cout << "===================================================\n";
    cout << "                   Manage Users Screen             \n";
    cout << "===================================================\n";
    cout << "\t[1] List Users.\n";
    cout << "\t[2] Add New User.\n";
    cout << "\t[3] Delete User.\n";
    cout << "\t[4] Update User.\n";
    cout << "\t[5] Find User.\n";
    cout << "\t[6] Main Menu.\n";
    cout << "===================================================\n";
}

void ShowMainMenuScreen()
{
    cout << "===================================================\n";
    cout << "                  Main Menu Screen                 \n";
    cout << "===================================================\n";
    cout << "\t[1] Show Clients List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";
    cout << "\t[9] Exit.\n";
    cout << "===================================================\n";
    
    short choice = ReadMainMenuOption();
    PerformMainMenuOption(choice);
}

// ==================== MENU OPERATIONS ====================

void PerformTransactionsMenuOption(short TransactionsMenuOption)
{
    switch(TransactionsMenuOption)
    {
        case enTransactionsMenu::OPTION_DEPOSIT:
            DepositScreen();
            GoBackToTransactionsMenu();
            break;

        case enTransactionsMenu::OPTION_WITHDRAW:
            WithdrawScreen();
            GoBackToTransactionsMenu();
            break;

        case enTransactionsMenu::OPTION_TOTAL_BALANCES:
            PrintClientsTotalBalance();
            GoBackToTransactionsMenu();
            break;

        case enTransactionsMenu::OPTION_MAIN_MENU:
            ShowMainMenuScreen();
            break;
    }
}

void PerformManageUsersMenuOption(short ManageUsersMenuOption)
{
    switch(ManageUsersMenuOption)
    {
        case enManageUsersMenu::OPTION_LIST_USERS:
            ListUsersScreen();
            GoBackToManageUsersMenu();
            break;

        case enManageUsersMenu::OPTION_ADD_USER:
            AddUserScreen();
            GoBackToManageUsersMenu();
            break;    

        case enManageUsersMenu::OPTION_DELETE_USER:
            DeleteUserScreen();
            GoBackToManageUsersMenu();
            break;

        case enManageUsersMenu::OPTION_UPDATE_USER:
            UpdateUserScreen();
            GoBackToManageUsersMenu();
            break;

        case enManageUsersMenu::OPTION_FIND_USER:
            FindUserScreen();
            GoBackToManageUsersMenu();
            break;

        case enManageUsersMenu::OPTION_MAIN_MENU_BACK:
            ShowMainMenuScreen();
            break;
    }
}

void PerformMainMenuOption(short MainMenuOption)
{
    switch(MainMenuOption)
    {
        case enMainMenu::OPTION_SHOW_CLIENTS:
            ShowAllClientsScreen();
            GoBackToMainMenu();
            break;

        case enMainMenu::OPTION_ADD_CLIENT:
            AddClientsScreen();
            GoBackToMainMenu();
            break;

        case enMainMenu::OPTION_FIND_CLIENT:
            FindClientScreen();
            GoBackToMainMenu();
            break;

        case enMainMenu::OPTION_DELETE_CLIENT:
            DeleteClientScreen();
            GoBackToMainMenu();
            break;

        case enMainMenu::OPTION_UPDATE_CLIENT:
            UpdateClientInfoScreen();
            GoBackToMainMenu();
            break;

        case enMainMenu::OPTION_TRANSACTIONS:
            TransactionsMenu();
            break;

        case enMainMenu::OPTION_MANAGE_USERS:
            ManageUserMenu();
            break;

        case enMainMenu::OPTION_LOGOUT:
            Login();
            break;

        case enMainMenu::OPTION_EXIT:
            ShowExitScreen();
            exit(0);
            break;
    }
}

// ==================== MENU CONTROLLERS ====================

void TransactionsMenu()
{
    if (!CheckPermission(enPermissions::PERMISSION_TRANSACTIONS))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        GoBackToMainMenu();
    }

    ShowTransactionsMenuScreen();
    short choice = ReadTransactionsMenuOption();
    PerformTransactionsMenuOption(choice);
}

void ManageUserMenu()
{
    if (!CheckPermission(enPermissions::PERMISSION_MANAGE_USERS))
    {
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        GoBackToMainMenu();
    }

    ShowManageUsersMenuScreen();
    short choice = ReadManageUsersMenuOption();
    PerformManageUsersMenuOption(choice);
}

// ==================== AUTHENTICATION ====================

void Login()
{
    bool LoginFailed = false;
    string Username, Password;

    cout << "----------------------------------\n";
    cout << "           Login Screen\n";
    cout << "----------------------------------\n\n";

    do
    {
        if (LoginFailed)
        {
            cout << "Invalid Username/Password \n";
        }

        cout << "Enter Username: ";
        cin >> Username;
        cout << "Enter Password: ";
        cin >> Password;

        LoginFailed = !FindUserByUsernameAndPassword(Username, Password, CurrentUser);

    } while (LoginFailed);
    
    ShowMainMenuScreen();
}

// ==================== MAIN FUNCTION ====================

int main()
{

    Login();
    return 0;
}