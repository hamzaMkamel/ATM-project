#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include "ReadInputsLib.h"
using namespace std;

const string ClientFileName = "/home/abo_eskandar/mycppprojects777/files/GorillaBankData.txt";

struct stClientData {
    string AccountNumber;
    string PINCode;
    string ClientName;
    string Phone;
    unsigned Balance;
    bool MarkForDelete = false;
};

enum enATMMenueOptions {eQuickWithdraw = 1 , eNormalWithdraw , eDeposit , eCheckBalance , eLogout };

enum enQuickWithdrawOptions {Op1 = -20 , Op2 = -50 , Op3 = -100 , Op4 = -200 , Op5 = -400 , Op6 = -600 ,
                             Op7 = -800 , Op8 = -1000};

stClientData CurrentClient;
void ShowATMMainMenue();
void Login();
void ShowNormalWithdrawScreen();



vector <string> SplitString(string Phrase , string Delimiter) {

    string sWord;
    long Pos = 0;
    vector <string> vSplitedWords;

    while((Pos = Phrase.find(Delimiter)) != std :: string :: npos) {

        sWord = Phrase.substr(0 , Pos);

        if(sWord != "")
            vSplitedWords.push_back(sWord);

        Phrase.erase(0 , Pos + Delimiter.length());
    }

    if(Phrase != "")
        vSplitedWords.push_back(Phrase);

    return vSplitedWords;
}

stClientData ConvertLineClientDataToStruct(string Phrase , string Seperator) {
    stClientData ClientData;
    vector <string> vClientData;

    vClientData = SplitString(Phrase , Seperator);

    ClientData.AccountNumber = vClientData.at(0);
    ClientData.PINCode = vClientData.at(1);
    ClientData.ClientName = vClientData.at(2);
    ClientData.Phone = vClientData.at(3);
    ClientData.Balance = stoi(vClientData.at(4));

    return ClientData;

}

string ConvertClientRecordToLine(stClientData ClientData , string Seperator) {

    string stClientRecord = "";

    stClientRecord = stClientRecord + ClientData.AccountNumber + Seperator;
    stClientRecord = stClientRecord + ClientData.PINCode + Seperator;
    stClientRecord = stClientRecord + ClientData.ClientName + Seperator;
    stClientRecord = stClientRecord + ClientData.Phone + Seperator;
    stClientRecord += to_string(ClientData.Balance);

    return stClientRecord;
}

vector <stClientData>  SaveClientsDataToFile(string FileName , vector <stClientData> vClients) {
    fstream MyFile;

    MyFile.open(FileName , ios :: out );

    string DataLine;

    if(MyFile.is_open()) {

        for(stClientData &C : vClients) {

            if(C.MarkForDelete == false)
            {
                DataLine = ConvertClientRecordToLine(C , "-@-");
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }

    return vClients;


}

vector <stClientData> LoadClientsDataFromFile(string FileName) {

    vector <stClientData> vClients;
    fstream MyFile;

    MyFile.open(FileName , ios :: in) ;

    if(MyFile.is_open()) {

        string Line;
        stClientData Client;

        while(getline(MyFile , Line)) {

            Client = ConvertLineClientDataToStruct(Line , "-@-");
            vClients.push_back(Client);
        }
        MyFile.close();
    }

    return vClients;
}

bool FindClientByAccountNumberAndPINCode(string AccountNumber , string PINCode , stClientData &Client)
{
    vector <stClientData> vClients = LoadClientsDataFromFile(ClientFileName);

    for(stClientData &C : vClients)
    {
        if(C.AccountNumber == AccountNumber && C.PINCode == PINCode)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber , unsigned Amount , vector <stClientData> &vBankClients)
{
    char Answer = 'n';

    cout << "\n\nAre You Sure You Want Perform This Transaction ? y/n : ";
    cin >> Answer;

    if(tolower(Answer == 'y'))
    {
        for(stClientData &C : vBankClients)
        {
            if(C.AccountNumber == AccountNumber) {
                C.Balance += Amount;
                SaveClientsDataToFile(ClientFileName , vBankClients);
                cout << "\n\nDone Successfully . and The New Balance is : " << C.Balance << endl;
                return true;
            }
        }
        

    }
    return false;
}

string Tabs(short NumOfTabs) {
    string Tab = "";
    for(int i = 0 ; i < NumOfTabs ; i++ ) {
        Tab += "\t";
    }
    return Tab;
}

unsigned short ReadATMMenueOption()
{   
    unsigned short Choice;
    cout << "Choose What Do You Want To Do [1 To 5] : ";
    cin >> Choice;
    return Choice;
}

unsigned short ReadQickWithdrawOption()
{   
    unsigned short Choice;
    do{

    cout << "\nChoose What To Withdraw from [1 To 9] : ";
    cin >> Choice;

    } while (Choice < 1 || Choice > 9);

    return Choice;
}

int ReadWithdrawAmount() 
{   
    int Amount;

    do{

    cout << "\nEnter an amount mulitple of 5's ? ";
    cin >> Amount;

    } while(Amount % 5 != 0);

    return Amount;
}









void PerformDepositOption()
{
    double DepositAmount = ReadInputlib :: ReadPositiveNumber("\nEnter a Positive Deposit Amount ? ");

    vector <stClientData> vBankClients = LoadClientsDataFromFile(ClientFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber , DepositAmount , vBankClients);

    CurrentClient.Balance += DepositAmount;
}

void ShowCheckBalanceScreen()
{
    cout << "----------------------------------------\n";
    cout << Tabs(1) << "  Check Balance Screen\n";
    cout << "----------------------------------------\n";

    cout << "Your Balance is " << CurrentClient.Balance;

}

void ShowDepositeScreen()
{

    cout << "----------------------------------------\n";
    cout << Tabs(1) << "  Deposit Screen\n";
    cout << "----------------------------------------\n";

    PerformDepositOption();

}

void PerformNormalWithdrawOption()
{
    int WithdrawBalance = ReadWithdrawAmount();

    if(WithdrawBalance > CurrentClient.Balance)
    {
        cout << "\nAmount Exceeds the balance , You can Withdraw Up to : " << CurrentClient.Balance;
        cout << "\nPlease Enter Another Amount. ";
        cout << "\nPress Any Key To Continue ...";
        cin.ignore();
        cin.get();
        ShowNormalWithdrawScreen();
        return;
    }

    vector <stClientData> vBankClients = LoadClientsDataFromFile(ClientFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber , WithdrawBalance * -1 , vBankClients);

    CurrentClient.Balance -= WithdrawBalance;
}

void ShowNormalWithdrawScreen()
{

    system("clear");
    cout << "----------------------------------------\n";
    cout << Tabs(1) << "  Normal Withdraw Screen\n";
    cout << "----------------------------------------\n";

    PerformNormalWithdrawOption();

}

short getQuickWithdrawAmount(short QuickWithdrawOption)
{
    switch(QuickWithdrawOption)
    {
        case 1 :
            return 20;
        case 2 : 
            return 50;
        case 3 :
            return 100;
        case 4 :
            return 200;
        case 5 : 
            return 400;
        case 6 :
            return 600;
        case 7 :
            return 800;
        case 8 :
            return 1000;
    }
    return 0;
}


void PerformQickWithdrawOption(unsigned short Option)
{

    if(Option == 9)
        return;
    short WithdrawBalance = getQuickWithdrawAmount(Option);

    if(WithdrawBalance > CurrentClient.Balance)
    {
        cout << "\nAmount Exceeds the balance , You can Withdraw Up to : " << CurrentClient.Balance;
        cout << "\nPlease Enter Another Amount. ";
        cout << "\nPress Any Key To Continue ...";
        cin.ignore();
        cin.get();
        ShowNormalWithdrawScreen();
        return;
    }

    vector <stClientData> vBankClients = LoadClientsDataFromFile(ClientFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber , WithdrawBalance * -1 , vBankClients);

    CurrentClient.Balance -= WithdrawBalance;
    
}

void ShowQuickWithdrawScreen()
{
    cout << "----------------------------------------\n";
    cout << Tabs(1) << "  Quick Withdraw\n";
    cout << "----------------------------------------\n";
    cout << Tabs(1) << "[1] 20" << Tabs(2) << "[2] 50 \n";
    cout << Tabs(1) << "[3] 100" << Tabs(2) << "[4] 200 \n";
    cout << Tabs(1) << "[5] 400" << Tabs(2) << "[6] 600 \n";
    cout << Tabs(1) << "[7] 800" << Tabs(2) << "[8] 1000 \n";
    cout << Tabs(1) << "[9] Exit\n";
    cout << "----------------------------------------\n";
    
    cout << "Your Balance is " << CurrentClient.Balance;

    PerformQickWithdrawOption(ReadQickWithdrawOption());

}

void GoBackToATMMainMenue()
{
    cout << "\n\n" << endl;;
    cout << "Press Any Key To Go Back To Main Menue....";
    cin.ignore();
    cin.get();
    ShowATMMainMenue();
    
}

void PerformATMMenueOption(enATMMenueOptions ATMMenueOptions)
{
    switch(ATMMenueOptions)
    {
        case enATMMenueOptions :: eQuickWithdraw :
        {
            system("clear");
            ShowQuickWithdrawScreen();
            GoBackToATMMainMenue();
            break;
        }
        case enATMMenueOptions :: eNormalWithdraw:
        {
            system("clear");
            ShowNormalWithdrawScreen();
            GoBackToATMMainMenue();
            break;
        }
        case enATMMenueOptions :: eDeposit :
        {
            system("clear");
            ShowDepositeScreen();
            GoBackToATMMainMenue();
            break;
        }
        case enATMMenueOptions :: eCheckBalance :
        {
            system("clear");
            ShowCheckBalanceScreen();
            GoBackToATMMainMenue();
            break;
        }
        case enATMMenueOptions :: eLogout:
        {
            system("clear");
            Login();
            break;
        }
    }
}

void ShowATMMainMenue()
{
    system("clear");
    cout << "----------------------------------------\n";
    cout << Tabs(1) << "  ATM Main Menue Screen\n";
    cout << "----------------------------------------\n";
    cout << Tabs(1) << "[1] Quick Withdraw.\n";
    cout << Tabs(1) << "[2] Normal Withdraw.\n";
    cout << Tabs(1) << "[3] Deposit.\n";
    cout << Tabs(1) << "[4] Check Balance.\n";
    cout << Tabs(1) << "[5] Logout." << endl;
    cout << "----------------------------------------\n";

    PerformATMMenueOption((enATMMenueOptions) ReadATMMenueOption());
}

bool LoadClientInfo(string AccountNumber , string PINCode)
{
    if(FindClientByAccountNumberAndPINCode(AccountNumber , PINCode , CurrentClient))
        return true;
    else
        return false;
}

void Login()
{
    bool LoginFailed = false;

    string AccountNumber , PINCode;

    do
    {
        system("clear");

        cout << "----------------------------------------\n";
        cout << Tabs(1) << "    Login Screen\n";
        cout << "----------------------------------------\n";

        if(LoginFailed)
        {
            cout << "Invalid AccountNumber/PINCode !\n";
        }

        cout << "Enter AccountNumber ? ";
        cin >> AccountNumber;
        cout << "Enter PINCode ? ";
        cin >> PINCode;

        LoginFailed = !LoadClientInfo(AccountNumber , PINCode);


    }while(LoginFailed);
    
    ShowATMMainMenue();
}



int main()
{
    Login();

    //system("pause>0");
    return 0;
}