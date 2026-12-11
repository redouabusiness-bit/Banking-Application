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
#include "BankHeader.h"
using namespace BankSystem;

enum MainMenueOptions {eShowClientList = 1, eAddNewClient = 2, eDeleteClient = 3, eEditClient = 4, eFindClient = 5, eTransactions = 6, eExit = 7};
enum TransactionsMenueOptions {eDeposit = 1, eWithdraw = 2, eTotalBalance = 3, eMainMenue = 4};

void ShowMainMenueScreen(vector <stClient> &vClients);
void GoBackToMainMenue(vector <stClient> &vClients);
void ShowTransactions(vector <stClient> &vClients);
void GoBackToTransactionsMenue(vector <stClient> &vClients);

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
        AccountNumberVerification(ClientInfo.AccountNumber,  ClientInfo);
    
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
void DeleteClient(vector <stClient> &vClients)
{ 
   
    char DeleteMore = 'y';
    char Answer = 'n';

    PrintSperator::PrintSeparatorLine('-', 100);
    cout << "Delete Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 100);
    do
    {
            stClient ClientInfo;
            AccountNumberVerification(ClientInfo.AccountNumber, ClientInfo, true);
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
void EditClient(vector <stClient> &vClients)
{
    char EditMore = 'y';
    char Answer = 'n';

    PrintSperator::PrintSeparatorLine('-', 100);
    cout << "Edit Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 100);

    do
    {
        stClient ClientInfo;
        AccountNumberVerification(ClientInfo.AccountNumber, ClientInfo, true);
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
        }
        cout << "Do you want to edit More client? (Y/N): \n";
        cin >> EditMore; 
    } while (EditMore == 'y' || EditMore == 'Y');
    GoBackToMainMenue(vClients);
}
void FindClient(vector <stClient> &vClients)
{
    char FindMore = 'y';

    PrintSperator::PrintSeparatorLine('-', 100);
    cout << "Find Client screen \n";
    PrintSperator::PrintSeparatorLine('-', 100);
    do
    {
        stClient ClientInfo;
        AccountNumberVerification(ClientInfo.AccountNumber, ClientInfo, true);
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
    AccountNumberVerification(ClientInfo.AccountNumber, ClientInfo, true);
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
                IsDeposit = true;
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
    AccountNumberVerification(ClientInfo.AccountNumber, ClientInfo, true);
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
