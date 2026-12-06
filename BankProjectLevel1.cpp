#include <iostream>
#include <string>
#include <cmath>
#include <cctype>
#include <iomanip>
#include <limits>
#include <vector>
#include <fstream>
using namespace std;
const string FileName = "text.txt";
#include "MyFirstLibrary.h"
struct stClient
{
    string AccountNumber;
    string PinCode;
    string ClientName;
    string ClientPhone;
    string ClientEmail;
    float ClientBalance;
    bool MarkForDelete = false;
};
enum MainMenueOptions {eShowClientList = 1, eAddNewClient = 2, eDeleteClient = 3, eEditClient = 4, eFindClient = 5, eTransactions = 6, eExit = 7};
enum TransactionsMenueOptions {eDeposit = 1, eWithdraw = 2, eTotalBalance = 3, eMainMenue = 4};
void ShowMainMenueScreen(vector <stClient> &vClients);
void GoBackToMainMenue(vector <stClient> &vClients);
void ShowTransactions(vector <stClient> &vClients);
void GoBackToTransactionsMenue(vector <stClient> &vClients);

stClient ConvertLineToRecored(string Line, string Spearator = "#//#")
{
    vector <string> vClientData = SplitInVector::SplitString(Line, Spearator);
    stClient sClients;

    sClients.AccountNumber = vClientData[0];
    sClients.PinCode = vClientData[1];
    sClients.ClientName = vClientData[2];
    sClients.ClientPhone = vClientData[3];
    sClients.ClientEmail = vClientData[4];
    sClients.ClientBalance = stof(vClientData[5]);

    return sClients;
}
vector <stClient> LoadClientsDataFromFile(string FileName)
{
    fstream myFile;
    vector <stClient> vClients;

    myFile.open(FileName, ios::in);
    if (myFile.is_open())
    {
        string Line;
        stClient sClients;
        while (getline(myFile, Line))
        {
            if (!Line.empty())
            {
                     
                sClients = ConvertLineToRecored(Line);
                vClients.push_back(sClients);
            }
        }  
        myFile.close(); 
    }
    return vClients;
} 
string ConvertRecordToLine(stClient &ClientData, string Sperator = "#//#")
{
    string stClintRecord = "";
    stClintRecord += ClientData.AccountNumber + Sperator;

    stClintRecord += ClientData.PinCode + Sperator;

    stClintRecord += ClientData.ClientName + Sperator;

    stClintRecord += ClientData.ClientPhone + Sperator;

    stClintRecord += ClientData.ClientEmail + Sperator;

    stClintRecord += to_string(ClientData.ClientBalance);
    return stClintRecord;
}
void PrintClientRecordLine(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(15) << left << Client.PinCode;
    cout << "| " << setw(19) << left << Client.ClientName;
    cout << "| " << setw(19) << left << Client.ClientPhone;
    cout << "| " << setw(24) << left << Client.ClientEmail;
    cout << "| " << setw(10) << left << Client.ClientBalance;
    cout << "|" << endl;
}
void ShowClientList(vector <stClient> &vClients)
{
    system("cls");
    PrintSperator::PrintSeparatorLine('-', 115);
    cout << setw(50) <<  "Client List (" << vClients.size() << ") Client(s) \n";
    cout <<  left; PrintSperator::PrintSeparatorLine('-', 115);

    cout << "| " << setw(15) << "AccountNum " << left; 
    cout << "| " << setw(15) << "CodePin " << left; 
    cout << "| " << setw(19) << "FullName " << left;
    cout << "| " << setw(19) << "Phone " << left; 
    cout << "| " << setw(24) << "Email " << left; 
    cout << "| " << setw(10) << "Balance " << left;  
    cout << "|" << endl;

    PrintSperator::PrintSeparatorLine('-', 115);

    for (stClient &Client : vClients)
    {
        PrintClientRecordLine(Client);  
    }

    PrintSperator::PrintSeparatorLine('-', 115);
    GoBackToMainMenue(vClients);
}
bool IsClientExistByAccountNumber(string AccountNum, stClient &Client)
{
    vector <stClient> vClients = LoadClientsDataFromFile(FileName);
    for (stClient &C : vClients)
    {
        if (C.AccountNumber == AccountNum)
        {
            Client = C;
            return true;
        }
    }
    return false;
}
void AddNewClients(vector <stClient> &vClients)
{
    stClient ClientInfo;
    char AddMore = 'Y';

    PrintSperator::PrintSeparatorLine('-', 50);
    cout << "Add New Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 50);

    cout << "\nAdding New Client: \n\n";
    
    do
    {
        while (true)
        {
            cout << "Enter Account Number? \n";
            cin >> ClientInfo.AccountNumber;

            if(IsClientExistByAccountNumber(ClientInfo.AccountNumber, ClientInfo))
            {
                cout << "Client [" << ClientInfo.AccountNumber << "] already exists.. \n";
                cout << "Enter another Account Number? \n";
            }   
            else
            {
                break;
            }
        }
  

        cout << "Enter Pin Code? \n";
        cin >> ClientInfo.PinCode;

        cout << "Enter Full Name? \n";
        getline(cin >> ws, ClientInfo.ClientName);

        cout << "Enter Phone? \n";
        cin >> ClientInfo.ClientPhone;

        cout << "Enter Email? \n";
        getline(cin >> ws, ClientInfo.ClientEmail);
        while (true)
        {
            cout << "Enter Balance? \n";
            cin >> ClientInfo.ClientBalance;
            if (cin.fail() || ClientInfo.ClientBalance <= 0)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a valid number for the balance.\n";
            }
            else
            {
                break;
            }
        }
        string ClientRecordLine = ConvertRecordToLine(ClientInfo);

        fstream myFile;
        myFile.open(FileName, ios::out | ios::app);

        if (myFile.is_open())
        {
            myFile << ClientRecordLine << endl;
            myFile.close();
        }

        cout << "Client Added Successfully, \nDo you want to add more clients? (Y/N):";
        cin >> AddMore;
    } while (AddMore == 'Y' || AddMore == 'y');

    vClients = LoadClientsDataFromFile(FileName);
    GoBackToMainMenue(vClients);
}
bool MarkClientForDeleteByAccountNumber(string AccountNum, vector<stClient> &vClients)
{
    for (stClient &C : vClients)
    {
        if (C.AccountNumber == AccountNum)
        {
           return C.MarkForDelete = true;
        }   
    }
    return false;
}
bool SaveClientsDataToFile(vector<stClient> &vClients, string FileName)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    if (MyFile.is_open())
    {
        for (stClient &C : vClients)
        {
            if (C.MarkForDelete == false)
            {
               MyFile << ConvertRecordToLine(C) << endl;
            }
        } 
        MyFile.close();
        return 1;    
    }
    return 0;
}
void DisplayClientCard(const stClient &Clients)
{
    PrintSperator::PrintSeparatorLine('-', 50);
    cout << "The following are the client details: \n";
    cout << "Account Number: " << Clients.AccountNumber << endl; 
    cout << "Code Pin: " << Clients.PinCode << endl;
    cout << "Full Name: " << Clients.ClientName << endl;
    cout << "Phone: " << Clients.ClientPhone << endl;
    cout << "Email: " << Clients.ClientEmail << endl;
    cout << "Balance: " << Clients.ClientBalance << endl;
    PrintSperator::PrintSeparatorLine('-', 50);
}
void DeleteClient(vector <stClient> &vClients)
{ 
    stClient ClientInfo;
    char DeleteMore = 'y';
    char Answer = 'n';

    PrintSperator::PrintSeparatorLine('-', 100);
    cout << "Delete Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 100);
    do
    {
        while (true)
        {
            cout << "Enter Account Number? \n";
            cin >> ClientInfo.AccountNumber;

            if(IsClientExistByAccountNumber(ClientInfo.AccountNumber, ClientInfo))
            {
                break;                
            }   
            else
            {
                cout << "Client [" << ClientInfo.AccountNumber << "] there is nothing inside the file... \n";
                cout << "Enter another Account Number? \n";
            }
        }
            
            DisplayClientCard(ClientInfo);

            cout << "\nAre you sure you want to delete this client? (Y/N): \n";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y')
            {
                MarkClientForDeleteByAccountNumber(ClientInfo.AccountNumber, vClients);
                SaveClientsDataToFile(vClients, FileName);
                vClients = LoadClientsDataFromFile(FileName);
                cout << "The user has been successfully deleted. \n";
            }
            else
            {
                cout << "The user has not been deleted. \n";
            }
            cout << "Do you want to delete More client? (Y/N):\n";
            cin >> DeleteMore;
        
    } while (DeleteMore == 'y' || DeleteMore == 'Y');
    GoBackToMainMenue(vClients);
}
stClient ChangeClientRecord(string AccountNum)
{
    stClient stUser;
    stUser.AccountNumber = AccountNum;

    cout << "Enter Pin Code? \n";
    cin >> stUser.PinCode;

    cout << "Enter Full Name? \n";
    getline(cin >> ws, stUser.ClientName);

    cout << "Enter Phone? \n";
    cin >> stUser.ClientPhone;

    cout << "Enter Email? \n";
    getline(cin >> ws, stUser.ClientEmail);

    while (true)
        {
            cout << "Enter Balance? \n";
            cin >> stUser.ClientBalance;
            if (cin.fail() || stUser.ClientBalance <= 0)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a valid number for the balance.\n";
            }
            else
            {
                break;
            }
        }
    return stUser;
}
bool UpdateClientByAccountNumber(string AccountNum, vector <stClient> &vClients)
{
    for (stClient &C : vClients)
    {
        if (C.AccountNumber == AccountNum)
        {
            C = ChangeClientRecord(AccountNum);
            return true; 
        }
    }
    return false;
}
void EditClient(vector <stClient> &vClients)
{
    stClient ClientInfo;
    char EditMore = 'y';
    char Answer = 'n';

    PrintSperator::PrintSeparatorLine('-', 100);
    cout << "Edit Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 100);

    do
    {
        while (true)
        {
            cout << "Enter Account Number? \n";
            cin >> ClientInfo.AccountNumber;
            if(IsClientExistByAccountNumber(ClientInfo.AccountNumber, ClientInfo))
            {
                break;                
            }   
            else
            {
                cout << "Client [" << ClientInfo.AccountNumber << "] there is nothing inside the file... \n";
                cout << "Enter another Account Number? \n";
            }
        }

        DisplayClientCard(ClientInfo);

        cout << "Are you sure you want to edit this client? (Y/N): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            UpdateClientByAccountNumber(ClientInfo.AccountNumber, vClients);
            SaveClientsDataToFile(vClients, FileName);
            vClients = LoadClientsDataFromFile(FileName);
            cout << "The user has been successfully updated. \n";
        }
        else
        {
            cout << "\n\nThe user has not been updated.\n\n";
            break;
        }
        cout << "Do you want to edit More client? (Y/N): \n";
        cin >> EditMore; 
    } while (EditMore == 'y' || EditMore == 'Y');
    GoBackToMainMenue(vClients);
}
void FindClient(vector <stClient> &vClients)
{
    stClient ClientInfo;
    char FindMore = 'y';

    PrintSperator::PrintSeparatorLine('-', 100);
    cout << "Find Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 100);
    do
    {
        while (true)
        {
            cout << "Enter Account Number? \n";
            cin >> ClientInfo.AccountNumber;

            if(IsClientExistByAccountNumber(ClientInfo.AccountNumber, ClientInfo))
            {
                break;                
            }   
            else
            {
                cout << "Client [" << ClientInfo.AccountNumber << "] there is nothing inside the file... \n";
                cout << "Enter another Account Number? \n";
            }
        }

        DisplayClientCard(ClientInfo);

        cout << "Do you want to find another client? (Y/N): \n";
        cin >> FindMore;
    } while (FindMore == 'y' || FindMore == 'Y');
    GoBackToMainMenue(vClients);
}
void TransactionDeposit(vector <stClient> &vClients)
{
    system("cls");
    PrintSperator::PrintSeparatorLine('=', 50);
    cout << "\t\tDeposit Screen \n";
    PrintSperator::PrintSeparatorLine('=', 50);

    stClient ClientInfo;

    while (true)
    {
        cout << "Enter Account Number? \n";
        cin >> ClientInfo.AccountNumber;

        if(!IsClientExistByAccountNumber(ClientInfo.AccountNumber, ClientInfo))
        {
            cout << "Client [" << ClientInfo.AccountNumber << "] there is nothing inside the file... \n";
            cout << "Enter another Account Number? \n";                  
        }
        else
        {
            break;
        }
    }
    DisplayClientCard(ClientInfo);

    float Amount = 0;
    char Confirm = 'n';
    bool IsDeposit = false;
    while (true)
        {
            cout << "Enter Amount to Deposit? ";
            cin >> Amount;
            if (cin.fail() || Amount <= 0)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid Amount. Please enter a positive value.\n";
            }
            else
            {
                cout << "Are you sure you want to deposit " << Amount << " to account " << ClientInfo.AccountNumber << "? (Y/N): ";
                cin >> Confirm;
            if (Confirm == 'y' || Confirm == 'Y')
            {
                ClientInfo.ClientBalance += Amount;
                cout << "Deposit Successful. New Balance: " << ClientInfo.ClientBalance << endl;
                break;  
            }
            else
            {
                cout << "Deposit canceled.\n";
                break;
            }
            }   
        }
        if (IsDeposit)
        {
            for (stClient &C : vClients)
            {
                if (C.AccountNumber == ClientInfo.AccountNumber)
                {
                    C.ClientBalance = ClientInfo.ClientBalance;
                    break;
                }
            }
            SaveClientsDataToFile(vClients, FileName);
        }
        GoBackToTransactionsMenue(vClients);
}   
void TransactionWithdraw(vector <stClient> &vClients)
{
    PrintSperator::PrintSeparatorLine('=', 50);
    cout << "\t\tWithdraw Screen \n";
    PrintSperator::PrintSeparatorLine('=', 50);
    stClient ClientInfo;
    while (true)
    {
        cout << "Enter Account Number? \n";
        cin >> ClientInfo.AccountNumber;

        if(!IsClientExistByAccountNumber(ClientInfo.AccountNumber, ClientInfo))
        {
            cout << "Client [" << ClientInfo.AccountNumber << "] there is nothing inside the file... \n";
            cout << "Enter another Account Number? \n";                  
        }
        else
        {
            break;
        }
    }
    DisplayClientCard(ClientInfo);
    float Amount = 0;
    char Confirm = 'n';
    bool IsWithdrawn = false;
    while (true)
        {
            cout << "Enter Amount to Withdraw? ";
            cin >> Amount;
            if (cin.fail() || Amount <= 0 || Amount > ClientInfo.ClientBalance)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid Amount. Please enter a value between 0 and " << ClientInfo.ClientBalance << ".\n";
            }
            else
            {
                cout << "Are you sure you want to withdraw " << Amount << " from account " << ClientInfo.AccountNumber << "? (Y/N): ";
                cin >> Confirm;
            if (Confirm == 'y' || Confirm == 'Y')
            {
                ClientInfo.ClientBalance -= Amount;
                cout << "Withdrawal Successful. New Balance: " << ClientInfo.ClientBalance << endl;
                IsWithdrawn = true;
                break;  
            }
            else
            {
                cout << "Withdrawal canceled.\n";  
                break;
            }
            }
        }
        if (IsWithdrawn)
        {
           for (stClient &C : vClients)
           {
                if (C.AccountNumber == ClientInfo.AccountNumber)
                {
                    C.ClientBalance = ClientInfo.ClientBalance;
                    break;
                }
           }
        SaveClientsDataToFile(vClients, FileName);
        }
        GoBackToTransactionsMenue(vClients);  
}
void PrintIdAndNameAndBalaneForClient(stClient Client)
{
    cout << "|" << setw(50) << left << Client.AccountNumber;
  
    cout << "|" << setw(50) << left << Client.ClientName;

    cout << "|" << setw(50)<< left << Client.ClientBalance;
    cout << "|" << endl;
}
void TotalBalance(vector <stClient> &vClients)
{
    float Total = 0;
    system("cls");

    PrintSperator::PrintSeparatorLine('-', 153);
    cout << "|" <<  setw(50) <<  "\t\t\t\tBalance List (" << vClients.size() << ") Client(s)" << setw(66) << "| \n";
    cout <<  left; PrintSperator::PrintSeparatorLine('-', 153);

    cout << "|" << setw(50) << " AccountNum " << left;
    cout << "|" << setw(50) << " FullName " << left; 
    cout << "|" << setw(50) << " Balance " << left ;
    cout << "|";
    cout << "\n";  

    cout <<  left; PrintSperator::PrintSeparatorLine('-', 153);
    for (stClient &Client : vClients)
    {
        PrintIdAndNameAndBalaneForClient(Client);
        Total += Client.ClientBalance;
    }
    cout <<  left; PrintSperator::PrintSeparatorLine('-', 153);
    cout << " \t\t\t\t\t\t\t Total Balances: " << left << Total << endl;
    GoBackToTransactionsMenue(vClients);
}
void ShowTransactions(vector <stClient> &vClients)
{
    system("cls");
    PrintSperator::PrintSeparatorLine('=', 100);
    cout << "\t\t\t\t\tTransactions Menu Screen \n";
    PrintSperator::PrintSeparatorLine('=', 100);
    cout << "         [1] Deposit. \n";
    cout << "         [2] Withdraw. \n";
    cout << "         [3] Total Balance. \n";
    cout << "         [4] Main Menu. \n";
    PrintSperator::PrintSeparatorLine('=', 100);
    short NumOptions;
    do
    {
        NumOptions = (TransactionsMenueOptions) inputsfunctions::ReadNumber("\t\t\t\tChoose what do you want to do? [1 to 4] \n");
    } while (NumOptions < 1 || NumOptions > 4);

    switch (NumOptions)
    {
        case TransactionsMenueOptions::eDeposit:
            TransactionDeposit(vClients);
            break;
        case TransactionsMenueOptions::eWithdraw:
            TransactionWithdraw(vClients);
            break;
        case TransactionsMenueOptions::eTotalBalance:
            TotalBalance(vClients);
            break;
        case TransactionsMenueOptions::eMainMenue:
            ShowMainMenueScreen(vClients);
            break;
    }
}
void ShowMainMenueScreen(vector <stClient> &vClients)
{
    short NumOptions;
    system("cls");
    cout << "==================================== \n" ;
    cout <<  "         Main Manu Screen \n";
    cout << "==================================== \n" ;

    cout << "         [1] Show Client List. \n";
    cout << "         [2] Add New Client. \n";
    cout << "         [3] Delete Client. \n";
    cout << "         [4] Edit Client. \n";
    cout << "         [5] Find Client. \n";
    cout << "         [6] Transactions. \n";
    cout << "         [7] Exit. \n";
    cout << "==================================== \n" ;
    do
    {
        NumOptions = (MainMenueOptions) inputsfunctions::ReadNumber("Choose what do you want to do? [1 to 7] \n");
    } while (NumOptions < 1 || NumOptions > 7);

    switch (NumOptions)
    {
        case MainMenueOptions::eShowClientList:
            system("cls");
            ShowClientList(vClients);
            break;
        case MainMenueOptions::eAddNewClient:
            system("cls");
            AddNewClients(vClients);
            break;
        case MainMenueOptions::eDeleteClient:
            system("cls");
            DeleteClient(vClients);
            break;
        case MainMenueOptions::eEditClient:
            system("cls");
            EditClient(vClients);
            break;
        case MainMenueOptions::eFindClient:
            system("cls");
            FindClient(vClients);
            break;
        case MainMenueOptions::eTransactions:
            system("cls");
            ShowTransactions(vClients);
            break;
        case MainMenueOptions::eExit:
            PrintSperator::PrintSeparatorLine('-', 100);
            cout << " Program Exited(+. \n";
            PrintSperator::PrintSeparatorLine('-', 100);
            break;
    }
}
void GoBackToMainMenue(vector <stClient> &vClients)
{
    cout << "Press any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenueScreen(vClients);
}
void GoBackToTransactionsMenue(vector <stClient> &vClients)
{
    cout << "Press any key to go back to Transactions Menue...";
    system("pause>0");
    ShowTransactions(vClients);
}
int main()
{
    vector <stClient> vClients = LoadClientsDataFromFile(FileName);
    ShowMainMenueScreen(vClients);
    return 0;
}
