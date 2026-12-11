#ifndef BANK_HEADER_H
#define BANK_HEADER_H
using namespace std;
#include <cstdlib>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include "MyFirstLibrary.h"
namespace BankSystem
{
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
//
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
//
bool MarkClientForDeleteByAccountNumber(string AccountNum, vector <stClient> &vClients)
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
//
bool SaveClientsDataToFile(vector <stClient> &vClients, string FileName)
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
//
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
// 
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
//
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
//
void PrintIdAndNameAndBalaneForClient(stClient Client)
{
    cout << "|" << setw(50) << left << Client.AccountNumber;
  
    cout << "|" << setw(50) << left << Client.ClientName;

    cout << "|" << setw(50)<< left << Client.ClientBalance;
    cout << "|" << endl;
}
// 
void PrintClientRecordLine(stClient Client)
{
    std::cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(15) << left << Client.PinCode;
    cout << "| " << setw(19) << left << Client.ClientName;
    cout << "| " << setw(19) << left << Client.ClientPhone;
    cout << "| " << setw(24) << left << Client.ClientEmail;
    cout << "| " << setw(10) << left << Client.ClientBalance;
    cout << "|" << endl;
}

void AccountNumberVerification(string &AccountNum, stClient &Info, bool MustExist = false)
{
    while (true)
    {
        cout << "Enter Account Number? \n";
        getline(cin >> ws, AccountNum);

       bool IsFound = IsClientExistByAccountNumber(AccountNum, Info);
       if (IsFound == MustExist)
       {
        break;
       }   
       else
       {
        if (!MustExist)
        {
            cout << "Client [" << Info.AccountNumber << "] already exists.. \n";
            cout << "Enter another Account Number? \n";
        }
        else
        {
            cout << "Client [" << AccountNum << "] does not exist..\nEnter another Account Number?. \n";
        }
       }
    }
}

}

#endif