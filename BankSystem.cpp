#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <windows.h>
#include <limits>


using namespace std;
const string ClientsFileName = "Clients.txt";
void ShowMainMenue();

void PrintCentered(const string& text, int width = 80)
{
    string t = text;
    if (t.length() > width) t = t.substr(0, width); // ?? ???? ??? ???? ???? ?? ?????
    int padding = (width - t.length()) / 2;
    cout << string(padding, ' ') << t << endl;
}

string InputCentered(const string& prompt, int width = 80)
{
    int padding = (width - prompt.length()) / 2;
    if (padding < 0) padding = 0;
    cout << string(padding, ' ') << prompt;

    string input;
    cin.sync(); // ????? ?? ?????? ?????? ?? cin
    getline(cin, input); // ????? ????? ????
    return input;
}

double InputDoubleCentered(const string& prompt, int width = 80)
{
    double value;
    while (true)
    {
        int padding = (width - prompt.length()) / 2;
        if (padding < 0) padding = 0;
        cout << string(padding, ' ') << prompt;

        cin >> value;
        if (!cin.fail()) break; // ??? ??????? ????? ???? ??????
        cin.clear(); // ????? ????? ???? ?????
        cin.ignore(10000, '\n'); // ????? ??????? ?????
        cout << string(padding, ' ') << "Invalid input, try again!\n";
    }
    cin.ignore(10000, '\n'); // ????? ?? ?????? ??????
    return value;
}



void PrintLine(char ch = '=', int width = 43)
{
    string line(width, ch);
    PrintCentered(line);
}

void SetColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void ResetColor()
{
    SetColor(7);
}

void PrintHeader(string Title)
{
    SetColor(11);  // Cyan
    PrintLine('=');
    PrintCentered(Title);
    PrintLine('=');
    ResetColor();
}
struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    size_t pos = 0;
    // use find() function to get the position of the delimiters  
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        string sWord = S1.substr(0, pos); // store the word   
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }

    return vString;

}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string> vClientData;
    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);//cast string to double
    return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{

    vector <sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }

        MyFile.close();

    }
    return false;
}

sClient ReadNewClient()
{
    sClient Client;

    // ????? ??? ?????? ?? ?????
    Client.AccountNumber = InputCentered("Enter Account Number? ");
    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        Client.AccountNumber = InputCentered(
            "Client with [" + Client.AccountNumber + "] already exists, Enter another Account Number? "
        );
    }

    // ????? ??? PIN ?? ?????
    Client.PinCode = InputCentered("Enter PinCode? ");

    // ????? ????? ?? ?????
    Client.Name = InputCentered("Enter Name? ");

    // ????? ?????? ?? ?????
    Client.Phone = InputCentered("Enter Phone? ");

    // ????? ?????? ?? ?????
    Client.AccountBalance = InputDoubleCentered("Enter AccountBalance? ");

    return Client;
}


vector <sClient> LoadCleintsDataFromFile(string FileName)
{
    vector <sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}

void PrintClientRecordLine(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
string FormatClientLine(sClient Client)
{
    string line = "| "
        + Client.AccountNumber + string(max(0, 15 - (int)Client.AccountNumber.length()), ' ')
        + " | " + Client.PinCode + string(max(0, 10 - (int)Client.PinCode.length()), ' ')
        + " | " + Client.Name + string(max(0, 25 - (int)Client.Name.length()), ' ')
        + " | " + Client.Phone + string(max(0, 15 - (int)Client.Phone.length()), ' ')
        + " | " + to_string(Client.AccountBalance) + string(max(0, 12 - (int)to_string(Client.AccountBalance).length()), ' ')
        + " |";
    return line;
}

void ShowAllClientsScreen()
{
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    int width = 100;

    SetColor(11); // Cyan
    PrintCentered("========================================", width);
    PrintCentered("Client List (" + to_string(vClients.size()) + " Clients)", width);
    PrintCentered("========================================", width);
    ResetColor();

    // ???? ???????
    SetColor(10); // Green
    PrintCentered("| Acc Number     | Pin Code  | Name                     | Phone           | Balance      |", width);
    PrintCentered("--------------------------------------------------------------------------", width);
    ResetColor();

    if (vClients.size() == 0)
    {
        PrintCentered("No Clients Available In the System!", width);
    }
    else
    {
        for (sClient Client : vClients)
        {
            PrintCentered(FormatClientLine(Client), width);
        }
    }

    PrintCentered("--------------------------------------------------------------------------", width);
    cout << endl;
}



void PrintClientCard(sClient Client)
{
    int width = 80; // ??? ?????? ???????

    // ???? ?????? ???????
    SetColor(11); // Cyan
    PrintCentered("-----------------------------------", width);
    PrintCentered("Client Details", width);
    PrintCentered("-----------------------------------", width);
    ResetColor();

    // ?????? ??????
    PrintCentered("Account Number  : " + Client.AccountNumber, width);
    PrintCentered("Pin Code        : " + Client.PinCode, width);
    PrintCentered("Name            : " + Client.Name, width);
    PrintCentered("Phone           : " + Client.Phone, width);
    PrintCentered("Account Balance : " + to_string(Client.AccountBalance), width);

    // ?? ????? ???????
    SetColor(11);
    PrintCentered("-----------------------------------", width);
    ResetColor();
}


bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
    for (sClient C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }

    }
    return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;

    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    for (sClient& C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }

    }

    return false;
}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {
        for (sClient C : vClients)
        {

            if (C.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }

        }

        MyFile.close();
    }

    return vClients;
}

void AddDataLineToFile(string FileName, string  stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {

        MyFile << stDataLine << endl;

        MyFile.close();
    }
}

void AddNewClient()
{
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewClients()
{
    char AddMore = 'Y';
    do
    {
        //system("cls");
        cout << "Adding New Client:\n\n";

        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
        cin >> AddMore;

    } while (toupper(AddMore) == 'Y');

}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {

        PrintClientCard(Client);

        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);

            //Refresh Clients 
            vClients = LoadCleintsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {

        PrintClientCard(Client);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }

            SaveCleintsDataToFile(ClientsFileName, vClients);

            cout << "\n\nClient Updated Successfully.";
            return true;
        }

    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";

    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;

}

void ShowDeleteClientScreen()
{
    system("cls");
    int width = 80; // ??? ??????

    // ????? ??????
    SetColor(11); // Cyan
    PrintCentered("=======================================", width);
    PrintCentered("Delete Client Screen", width);
    PrintCentered("=======================================", width);
    ResetColor();

    // ????? ?????? ???????
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    // ????? ??? ?????? ?? ???????? ?? ?????
    string AccountNumber = InputCentered("Please enter Account Number to delete: ", width);

    // ????? ???? ??????
    sClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        // ??? ?????? ?????? ??? ?????
        PrintClientCard(Client);

        // ????? ?????
        char Answer = InputCentered("Are you sure you want to delete this client? (Y/N): ", width)[0];
        if (Answer == 'Y' || Answer == 'y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);

            SetColor(14); // Yellow
            PrintCentered("Client Deleted Successfully!", width);
            ResetColor();
        }
        else
        {
            SetColor(12); // Red
            PrintCentered("Deletion Cancelled!", width);
            ResetColor();
        }
    }
    else
    {
        SetColor(12); // Red
        PrintCentered("Client with Account Number [" + AccountNumber + "] not found!", width);
        ResetColor();
    }
}


void ShowUpdateClientScreen()
{
    system("cls");
    int width = 80; // ??? ??????

    // ????? ??????
    SetColor(11); // Cyan
    PrintCentered("=======================================", width);
    PrintCentered("Update Client Info Screen", width);
    PrintCentered("=======================================", width);
    ResetColor();

    // ????? ?????? ???????
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    // ????? ??? ?????? ?? ???????? ?? ?????
    string AccountNumber = InputCentered("Please enter Account Number to update: ", width);

    // ????? ?????? ??????
    sClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        // ??? ?????? ?????? ??? ???????
        PrintClientCard(Client);

        // ????? ???????
        char Answer = InputCentered("Are you sure you want to update this client? (Y/N): ", width)[0];
        if (Answer == 'Y' || Answer == 'y')
        {
            // ????? ?????? ??????
            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ReadNewClient(); // ????? ????? ???????? ???????
                    break;
                }
            }

            SaveCleintsDataToFile(ClientsFileName, vClients);

            SetColor(14); // Yellow
            PrintCentered("Client Updated Successfully!", width);
            ResetColor();
        }
        else
        {
            SetColor(12); // Red
            PrintCentered("Update Cancelled!", width);
            ResetColor();
        }
    }
    else
    {
        SetColor(12); // Red
        PrintCentered("Client with Account Number [" + AccountNumber + "] not found!", width);
        ResetColor();
    }
}

void ShowAddNewClientsScreen()
{
    system("cls");
    int width = 80; // ??? ??????

    // ????? ??????
    SetColor(11); // Cyan
    PrintCentered("=======================================", width);
    PrintCentered("Add New Clients Screen", width);
    PrintCentered("=======================================", width);
    ResetColor();

    char AddMore = 'Y';
    while (toupper(AddMore) == 'Y')
    {
        // ????? ?????? ?????? ??????
        sClient Client = ReadNewClient();

        // ??? ?????? ?? ?????
        AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

        // ????? ????
        SetColor(14); // Yellow
        PrintCentered("Client Added Successfully!", width);
        ResetColor();

        // ???? ???????? ??? ???? ????? ???? ???
        AddMore = InputCentered("Do you want to add more clients? (Y/N): ", width)[0];
    }
}


void ShowFindClientScreen()
{
    system("cls");
    int width = 80; // ??? ??????

    // ????? ??????
    SetColor(11); // Cyan
    PrintCentered("=======================================", width);
    PrintCentered("Find Client Screen", width);
    PrintCentered("=======================================", width);
    ResetColor();

    // ????? ?????? ???????
    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    // ????? ??? ?????? ?? ???????? ?? ?????
    string AccountNumber = InputCentered("Please enter Account Number to find: ", width);

    // ????? ?? ??????
    sClient Client;
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        // ??? ?????? ??????
        PrintClientCard(Client);
    }
    else
    {
        SetColor(12); // Red
        PrintCentered("Client with Account Number [" + AccountNumber + "] not found!", width);
        ResetColor();
    }
}


void ShowEndScreen()
{
    system("cls");
    int width = 80; // ??? ??????

    SetColor(11); // Cyan
    PrintCentered("=======================================", width);
    PrintCentered("Program Ends :-)", width);
    PrintCentered("=======================================", width);
    ResetColor();
}


enum enMainMenueOptions
{
    eListClients = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eExit = 6
};

void GoBackToMainMenue()
{
    int width = 80; // ??? ??????

    SetColor(14); // Yellow
    PrintCentered("Press any key to go back to Main Menu...", width);
    ResetColor();

    system("pause>0");
    ShowMainMenue();
}


short ReadMainMenueOption()
{
    short Choice = 0;
    while (true)
    {
        string input = InputCentered("Choose what do you want to do? [1-6]: ");
        try {
            Choice = stoi(input);
            if (Choice >= 1 && Choice <= 6) break;
        }
        catch (...) {}
        PrintCentered("Invalid choice! Enter 1-6.");
    }
    return Choice;
}


void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eUpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eFindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eExit:
        system("cls");
        ShowEndScreen();
        break;
    }
}

void ShowMainMenue()
{
    system("cls");
    int width = 80;

    SetColor(11); // Cyan
    PrintCentered("========================================", width);
    PrintCentered("Main Menu Screen", width);
    PrintCentered("========================================", width);
    ResetColor();
    cout << endl;

    SetColor(10); // Green
    PrintCentered("[1] Show Client List", width);
    PrintCentered("[2] Add New Client", width);
    PrintCentered("[3] Delete Client", width);
    PrintCentered("[4] Update Client Info", width);
    PrintCentered("[5] Find Client", width);
    PrintCentered("[6] Exit", width);
    ResetColor();

    PrintCentered("----------------------------------------", width);
    cout << endl;

    short choice;
    while (true)
    {
        string input = InputCentered("Choose what do you want to do? [1-6]: ", width);
        try
        {
            choice = stoi(input);
            if (choice >= 1 && choice <= 6) break;
        }
        catch (...) {}
        PrintCentered("Invalid choice! Please enter 1-6.", width);
    }

    PerfromMainMenueOption((enMainMenueOptions)choice);
}





int main()

{
    ShowMainMenue();
    system("pause>0");
    return 0;
}