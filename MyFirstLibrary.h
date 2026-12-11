#ifndef MY_FIRST_LIBRARY_H
#define MY_FIRST_LIBRARY_H
#include <cstdlib>
#include <iostream>
#include <vector>
enum enCountLettres {CapitalLetters = 1, SmallLetters = 2, All = 3};
namespace RandomLibrary 
{
int GetRandomNumbers(int From, int To)
{
    int RandNumbers = rand() % (To - From + 1) + From;
    return RandNumbers;
}
}
namespace inputsfunctions
{
int ReadNumber(string Msg)
{
    int Nmber = 0;
    cout << Msg << endl;
    cin >> Nmber;
    return Nmber;
}

string ReadTxt(string Msg)
{
    string txt;
    cout << Msg;
    getline(cin, txt);
    return txt;
}
}
namespace printallinfo 
{
void PrintResult(int N)
{
    cout << "\n--------------------------------\n";
    cout << "All perfect number are: \n";
    for (int X = 1; X <= N; X++)
    {
        cout << X << endl;       
    }
}
    
} 
namespace usesofvectorfunctions
{
// Function to add a user input in the vector.
void FillVector(vector <int> &vNum)
{
    char AddMore = 'Y';
    int Num;
    do
    {
        cout << "Enter a number: ";
        cin >> Num;
          
        vNum.push_back(Num);

        cout << "Do you want to add more numbers? (Y/N): ";
        cin >> AddMore;
    } while (AddMore == 'Y' || AddMore == 'y');   
}
}
namespace swapfunctions
{
// Function to swap two numbers using pointers.
void TheSwapNumber(int *Number1, int *Number2)
{
    int Empty;
    Empty = *Number1;
    *Number1 = *Number2;
    *Number2 = Empty;  
}
}
namespace UpperOrLowerAllString
{
string ToUpperAllString(string Youstring)
{
    for (int i = 0; i < Youstring.length(); i++)
    {
        Youstring[i] = toupper(Youstring[i]);
             
    }
    return Youstring;
}
string ToLowerAllString(string Youstring)
{
    for (int i = 0; i < Youstring.length(); i++)
    {

        Youstring[i] = tolower(Youstring[i]);    
    }
    return Youstring;
}
// check the char and chenge lower or upper.
char InvertToUpperOrLower(char Charactar)
{
    return isupper(Charactar) ? tolower(Charactar) : toupper(Charactar);
}    
// This function about chenge the string from Upper to lower or reversed.
string InvertAllLatterCase(string &Latters)
{
    string AllChars = "";
    for (short i = 0; i < Latters.length(); i++)
    {
       Latters[i] = InvertToUpperOrLower(Latters[i]);
    }
    return AllChars;
} 

// This function about chenge input text from upper to lower or reversed; 
int CountIsSmallOrCapital(string st, enCountLettres WhatToCount = enCountLettres::All)
{
    
    int Counter =0;
    for (short i = 0; i < st.length(); i++)
    {
        if (WhatToCount == enCountLettres::CapitalLetters && isupper(st[i]))
        {
            Counter++;
        }
        else if 
        (WhatToCount == enCountLettres::SmallLetters && islower(st[i]))
        {
            Counter++;
        }  
        else if (WhatToCount == enCountLettres::All && isupper(st[i]) || islower(st[i]))
        {
            Counter++;
        }      
    }
    return Counter;
}
} 
namespace VowelLetters
{
// This function about check is my charactar is vowel.    
bool IsVowelLetter(char C)
{
    C = tolower(C);
    return (C == 'a' || C == 'i' || C == 'o' || C == 'u' || C == 'e');
}
// This function about count how many number of vowel in my text.
short CountVowel(string txt)
{
    short  Counter = 0;
    for (short i = 0; i < txt.length(); i++)
    {
        if (IsVowelLetter(txt[i]))
        {
            Counter++;
        }  
    }
    return Counter;
}

}
namespace PrintAllWordInString
{
// Count each word in my text or string
short  CountEachWordInString(string txt)
{
    short Pos = 0;
    string D = " ", Word;
    short Counter = 0;

    while ((Pos = txt.find(D)) != string::npos)
    {
        Word = txt.substr(0, Pos);
        if (!Word.empty())
        {
            Counter++;
        }
        txt.erase(0, Pos + D.length());
    }
    if (!txt.empty())
    {
        Counter++;
    } 
    return Counter;
}

//Print each word in my text or string
void  PrintEachWordInString(string txt)
{
    short Pos = 0;
    string D = " ", Word;
    cout << "\nAll the words are separated. \n";
   
    while ((Pos = txt.find(D)) != string::npos)
    {
        Word = txt.substr(0, Pos);
        if (!Word.empty())
        {
            cout << Word << endl;
        }
        txt.erase(0, Pos + D.length());
    }
    if (!Word.empty())
    {
        cout << txt << endl;
    } 
}

}
namespace SplitInVector
{
// split words and add to vector. 
vector <string>  SplitString(string txt, string D = " ")
{
    short Pos = 0;
    string  Word;
    vector <string> vStr;

    while ((Pos = txt.find(D)) != string::npos)
    {
        Word = txt.substr(0, Pos);
        if (!Word.empty())
        {
            vStr.push_back(Word);  
        }
        txt.erase(0, Pos + D.length());
    }
    if (!txt.empty())
    {
        vStr.push_back(txt);
    } 
    return vStr;
}

// this function about join string in vector but not [Overloding]. 
string JoinString(const vector <string> &vS, string D = " ")
{
    string JoinedString = "";
    if (vS.empty())
    {
        return JoinedString;
    } 
    JoinedString = vS[0];
    for (short i = 1; i < vS.size(); i++)
    {
       JoinedString += D + vS[i]; 
    }
    return JoinedString;
}
// this function about join string [overloding] in array.
string JoinString(const string Arr[], short ArrLen, string D = " ")
{
    string JoinedString = "";
    if (ArrLen <= 0)
    {
        return JoinedString;
    }
    JoinedString = Arr[0];
    for (short i = 1; i < ArrLen; i++)
    {
        JoinedString += D + Arr[i];
    }
    return JoinedString;
}
}
namespace Trim
{
void TrimLeft(string &S)
{
    while (!S.empty() && S[0] == ' ')
    {
        S.erase(0, 1);
    }
}
void TrimRight(string &S)
{
    while (!S.empty() && S[S.size() - 1] == ' ')
    {
        S.pop_back();
    }
}
void MyTrim(string &S)
{
    TrimLeft(S);
    TrimRight(S);
}
}
namespace ChangeWordInString
{
// دالة تغير كلمة معينة في فقرة نصية باستخدام احد الدوال الجاهزة داخل اللغة مع مراعة الحروف الكبيرة والصغير ة 
string StringToReplace(string &S, string &ChangeWord, string &NewWord, bool MatchCase = true)
{
    string SearchS = S;
    string SearchWord = ChangeWord;
    if (!MatchCase)
    {
        SearchS = UpperOrLowerAllString::ToLowerAllString(S);
        SearchWord = UpperOrLowerAllString::ToLowerAllString(ChangeWord);
    }
    size_t pos = SearchS.find(SearchWord);
    while (pos != string::npos)
    {
        S = S.replace(pos, ChangeWord.length(), NewWord);
        SearchS =  SearchS.replace(pos, ChangeWord.length(),UpperOrLowerAllString::ToLowerAllString(NewWord));
        pos = SearchS.find(SearchWord, pos + NewWord.length());
    } 
    return S;
}
// دالة تغيير كلمة معين في فقرة نصية دون استخدام اي دالة جاهزة من اللغة مع مراعة الحروف الكبيرة والصغيرة
string ReplaceAndChangeWordsInString(string &S, string &ChangeWord, string &NewWord, bool MatchCase = true)
{
    string MyLowerCase = UpperOrLowerAllString::ToLowerAllString(ChangeWord);
    vector <string> vSplit  = SplitInVector::SplitString(S, " ");
    for (string &Word : vSplit)
    {
        string Punctuation = "";
        string CleanWord = Word;
        if (!CleanWord.empty())
        {
            char LastChar =  CleanWord[CleanWord.size() - 1];
            if (LastChar == ',' || LastChar == '.' || LastChar == ';')
            {
                Punctuation = LastChar;
                CleanWord.pop_back();
            }
        }
        if (MatchCase)
        {
            if (CleanWord == ChangeWord)
            {
                Word = NewWord + Punctuation;
            }           
        }
        else
        {
            string TempS = UpperOrLowerAllString::ToLowerAllString(CleanWord);
            if (TempS == MyLowerCase)
            {
                Word = NewWord + Punctuation;
            }    
        }  
    }
    return SplitInVector::JoinString(vSplit, " ");
}
}
namespace PrintSperator
{
void PrintSeparatorLine(char Separator, int NumtoReapat)
{
    for(int i = 0; i < NumtoReapat; i++)
    {
        cout << Separator;
    }
    cout << endl;
}
}
namespace BankSystem
{
//
struct stRecord
{
    string AccountNumber;
    string PinCode;
    string ClientName;
    string ClientPhone;
    string ClientEmail;
    double ClientBalance;
    bool MarkForDelete = false;
};
//
stRecord ConvertLineToRecored(string Line, string Spearator = "#//#")
{
    vector <string> vClientData = SplitInVector::SplitString(Line, Spearator);
    stRecord sClients;

    sClients.AccountNumber = vClientData[0];
    sClients.PinCode = vClientData[1];
    sClients.ClientName = vClientData[2];
    sClients.ClientPhone = vClientData[3];
    sClients.ClientEmail = vClientData[4];
    sClients.ClientBalance = stod(vClientData[5]);

    return sClients;
}
//
vector <stRecord> LoadClientsDataFromFile(string FileName)
{
    fstream myFile;
    vector <stRecord> vClients;

    myFile.open(FileName, ios::in);
    if (myFile.is_open())
    {
        string Line;
        stRecord sClients;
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

//
string ConvertRecordToLine(stRecord &ClientData, string Sperator = "#//#")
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
}
#endif
