#include <thread>
#include <chrono>
#include <iostream>
#include <fstream>
#include <cctype>
#include <iomanip>
#include <ctime>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace std;

#if defined(_MSC_VER)
// MSVC: ctime_s and strcpy_s are available
#else
// Non-MSVC: we'll provide safe fallback helpers below
#endif

// Safe helpers: safe_ctime and safe_strcpy
static inline void safe_ctime(char* buf, size_t bufSize, const time_t* t) {
#if defined(_MSC_VER)
    // ctime_s returns errno_t, we ignore it here
    ctime_s(buf, bufSize, t);
#else
    // fallback: use ctime but copy into the provided buffer safely
    char* r = ctime(t); // may return string ending with '\n'
    if (r) {
        // copy up to bufSize-1 and null-terminate
        strncpy(buf, r, bufSize - 1);
        buf[bufSize - 1] = '\0';
    }
    else {
        if (bufSize > 0) buf[0] = '\0';
    }
#endif
}

static inline void safe_strcpy(char* dest, size_t destSize, const char* src) {
#if defined(_MSC_VER)
    strcpy_s(dest, destSize, src);
#else
    // strncpy ensures no overflow, then ensure null-termination
    if (destSize == 0) return;
    strncpy(dest, src, destSize - 1);
    dest[destSize - 1] = '\0';
#endif
}

class Bank_Account
{

private:
    int Balance;
    char type;
    int acno;
    char name[20];

public:
    void report() const;
    int getBalance() const;
    void create_Bank_Account();
    void dep(int);
    int getacno() const;
    int* getaddofaccno();
    void Display_Account() const;
    void Updation();
    char gettype() const;
    void draw(int);
    friend bool isAccountNumberPresent(int);
};

bool isAccountNumberPresent(int accountNumber)
{
    ifstream file("Bank_Account.dat", ios::binary);

    if (file.is_open()) {
        Bank_Account account;
        while (file.read(reinterpret_cast<char*>(account.getaddofaccno()), sizeof(account.getacno()))) {
            if (account.getacno() == accountNumber) {
                file.close();
                return true;
            }
        }
        file.close();
    }

    return false;
}

void Bank_Account::report() const
{
    printf("|%-13d|%-20s|%-6c|%-10d|\n", acno, name, type, Balance);
}

int Bank_Account::getBalance() const
{
    return Balance;
}

void Bank_Account::create_Bank_Account()
{
    system("CLS");
    cout << "\n\tPlease Enter the Bank_Account No. : ";
    cin >> acno;
    if (isAccountNumberPresent(acno))
    {
        cout << "An Account already exists with this account number" << endl;
        return;
    }

    fstream pwfile;
    pwfile.open("Passwords.dat", ios::binary | ios::app);
    string password;
    cout << "\n\tPlease Enter the Name of the Bank_Account holder : ";
    cin.ignore();
    cin.getline(name, sizeof(name));
    int x = 1;
    while (x)
    {
        cout << "\n\tPlease Enter Type of the Bank_Account (C/S) : ";
        cin >> type;
        try
        {
            if (type != 'C' && type != 'S' && type != 'c' && type != 's')
                throw type;
            else
                x = 0;
        }
        catch (char a)
        {
            (void)a; // silence "unreferenced local variable"
            cout << "\tInvalid Account Type!!!" << endl;
        }
    }

    type = toupper(type);
    cout << "\n\tPlease Enter The Starting Total-Money : ";
    cin >> Balance;
    cout << "\n\tPlease Enter the Login Password for Your Account :";
    cin >> password;
    pwfile << acno << " " << password << endl;
    cout << "\n\n\tBank_Account Created..";
}


void Bank_Account::dep(int x)
{
    Balance += x;
}

int Bank_Account::getacno() const
{
    return acno;
}

int* Bank_Account::getaddofaccno()
{
    return &acno;
}

void Bank_Account::Display_Account() const
{
    cout << "\n\tBank_Account No. : ";
    cout << acno;
    cout << "\n\tBank_Account Holder Name : ";
    cout << name;
    cout << "\n\tType of Bank_Account : ";
    if (type == 'C')
        cout << "Current Account";
    else
        cout << "Savings Account";
    cout << "\n\tAccount Balance : ";
    cout << Balance;
}

void Bank_Account::Updation()
{
    cout << "\n\tBank_Account No. : " << acno;
    cout << "\n\tUpdation Bank_Account Holder Name : ";
    cin.ignore();
    cin.getline(name, sizeof(name));
    cout << "\n\tUpdation Account Type of Bank_Account : ";
    cin >> type;
    type = toupper(type);
    cout << "\n\tUpdation Balance Total-Money : ";
    cin >> Balance;
}

char Bank_Account::gettype() const
{
    return type;
}

void Bank_Account::draw(int x)
{
    Balance -= x;
}


void write_Bank_Account();

void display_sp(int);

void display_all();

void delete_Bank_Account(int);

void Balance_withdraw_deposit(int, int, int);

void Updation_Bank_Account(int);

void passbook(int);

void transfer_money(int source, int target);

bool check_admin_pw()
{
    system("cls");
    // Define the expected username and password
    string expectedUsername = "kartik";
    string expectedPassword = "123";

    // Prompt the user to enter their username and password
    cout << "\n\n\n\t\t\t!!!Admin Section!!!\n\n";
    string username, password;
    cout << "\nEnter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;
    // Check if the entered username and password match the expected values
    if (username == expectedUsername && password == expectedPassword)
    {
        cout << "\n\tLogin successful\n\n\t";
        cin.ignore();
        cin.get();
        return true;
    }
    else
    {
        return false;
    }
}


int check_user_pw()
{
    system("cls");
    cout << "\n\n\t\t\t!!!User Section!!!\n\n";
    // Open the file containing the list of usernames and passwords
    ifstream inFile("passwords.dat");

    // Prompt the user to enter their username and password
    string username, password;

    cout << "\nEnter your username(your Account Number): ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;

    int user = stoi(username);
    // Check each line in the file for a match with the entered Passwords
    string storedUsername, storedPassword;
    bool PasswordsMatch = false;
    while (inFile >> storedUsername >> storedPassword) {
        if (username == storedUsername && password == storedPassword) {
            PasswordsMatch = true;
            break;
        }
    }

    // Print the result based on whether the Passwords match
    if (PasswordsMatch)
    {
        cout << "\n\tLogin successful\n\n\t";
        cin.ignore();
        cin.get();
        return user;
    }
    else
    {
        cout << "Invalid username or password!" << endl;
        cin.ignore();
        cin.get();
        return 0;
    }

    // Close the input file
    inFile.close();
}

void admin()
{
    char ch;
    int num;
    int c = 0;
    while (!check_admin_pw())
    {
        c++;
        if (c == 3)
        {
            cout << "\n\n\t\tCAN'T REMEMBER USERNAME OR PASSWORD TRY AGAIN LATER\n";
            return;
        }
    }
    do
    {
        system("CLS");
        cout << "\n\n\t\t!!!!!!!!!!!!!!!!!";
        cout << "::Bank Administrator::!!!!!!!!!!!!!!!!!";
        cout << "\n\t\t--------------------------------------------------------\n";
        cout << "\n\n\t\t1. CREATE NEW Bank_Account";
        cout << "\n\n\t\t2. SHOW ALL Bank_Account HOLDERS LIST";
        cout << "\n\n\t\t3. CLOSE A Bank_Account";
        cout << "\n\n\t\t4. Updation of AN existing Bank_Account";
        cout << "\n\n\t\t5. Log Out Administrator Section";
        cout << "\n\n\n\t\tSelect Your Option (1-5): ";
    lable:
        cout << "\t";
        cin >> ch;
        try
        {
            if (ch < '1' || ch>'5')
                throw ch;
        }
        catch (char a)
        {
            (void)a; // silence "unreferenced local variable"
            cout << "\n\t\tChoose Correct Option:";
            goto lable;
        }
        switch (ch)
        {
        case '1':
            write_Bank_Account();
            break;
        case '2':
            display_all();
            break;
        case '3':
            system("CLS");
            cout << "\n\n\tPlease Enter The Bank_Account No. : ";
            cin >> num;
            delete_Bank_Account(num);
            break;
        case '4':
            system("CLS");
            cout << "\n\n\tPlease Enter The Bank_Account No. : ";
            cin >> num;
            Updation_Bank_Account(num);
            break;
        case '5':
            system("CLS");
            cout << "\n\n\tLogging Out of Administrator Section";
            return;
            break;
        default:
            goto lable;
        }
        cin.ignore();
        cin.get();
    } while (ch != '5');
}

void user()
{
    char ch;
    int num = check_user_pw();
    int amt;
    int target;
    if (!num)
    {
        cout << "\n\n\t\tCAN'T REMEMBER USERNAME OR PASSWORD TRY AGAIN LATER\n";
        return;
    }
    do
    {
        system("CLS");
        amt = 0;
        cout << "\n\n\t\t!!!!!!!!!!!!!!!!!";
        cout << "::Bank Account Holder::!!!!!!!!!!!!!!!!!";
        cout << "\n\t\t---------------------------------------------------------\n";
        cout << "\n\n\t\t1. Deposit Money";
        cout << "\n\n\t\t2. Withdraw Money";
        cout << "\n\n\t\t3. Balance Inquiry";
        cout << "\n\n\t\t4. Money Transfer[NEFT/RTGS]";
        cout << "\n\n\t\t5. Show PassBook";
        cout << "\n\n\t\t6. Log Out of your account";
        cout << "\n\n\n\t\tSelect Your Option (1-6): ";
    lable:
        cout << "\t";
        cin >> ch;
        try
        {
            if (ch < '1' || ch>'6')
                throw ch;
        }
        catch (char a)
        {
            (void)a; // silence "unreferenced local variable"
            cout << "\n\t\tChoose Correct Option:";
            goto lable;
        }
        switch (ch)
        {
        case '1':
            system("CLS");
            cout << "\n\n\tEnter amount to be Deposited:";
            cin >> amt;
            Balance_withdraw_deposit(num, 1, amt);
            break;
        case '2':
            system("CLS");
            cout << "\n\n\tEnter amount to be Withdrawn:";
            cin >> amt;
            Balance_withdraw_deposit(num, 2, amt);
            break;
        case '3':
            system("CLS");
            display_sp(num);
            break;
        case '4':
            system("cls");
            cout << "\n\n\t\tEnter the Account Number to Transfer Money:";
            cin >> target;
            transfer_money(num, target);
            break;
        case '5':
            system("CLS");
            passbook(num);
            break;
        case '6':
            system("CLS");
            cout << "\n\n\tThank You for Choosing Apna Bank";
            cout << "\n\n\tLogging Out of Your Account";
            return;
            break;
        default:
            goto lable;
        }
        cin.ignore();
        cin.get();
    } while (ch != '5');
}

int main()
{
    char ch;
    do
    {
        // system("CLS");
        // cout<<"\n\n\t\t!!!!!!!!!!!!!!!!!";
        // cout<<"::JANTA BANK::!!!!!!!!!!!!!!!!!";
        system("CLS");
        // cout<<"\n\n\t\t!!!!!!!!!!!!!!!!!";
        //// cout<<"::Apna BANK::!!!!!!!!!!!!!!!!!";
        std::cout << "\033[1;33m";
        std::string asciiArt =
            " __          ________ _      _____ ____  __  __ ______        _______ ____                   _____  _   _                   ____          _   _ _  __\n"
            " \\ \\        / /  ____| |    / ____/ __ \\|  \\/  |  ____|      |__   __/ __ \\            /\\   |  __ \\| \\ | |   /\\            |  _ \\   /\\   | \\ | | |/ /\n"
            "  \\ \\  /\\  / /| |__  | |   | |   | |  | | \\  / | |__            | | | |  | |          /  \\  | |__) |  \\| |  /  \\           | |_) | /  \\  |  \\| | ' /\n"
            "   \\ \\/  \\/ / |  __| | |   | |   | |  | | |\\/| |  __|           | | | |  | |         / /\\ \\ |  ___/| . ` | / /\\ \\          |  _ < / /\\ \\ | . ` |  <  \n"
            "    \\  /\\  /  | |____| |___| |___| |__| | |  | | |____          | | | |__| |        / ____ \\| |    | |\\  |/ ____ \\         | |_) / ____ \\| |\\  | . \\ \n"
            "     \\/  \\/   |______|______\\_____\\____/|_|  |_|______|         |_|  \\____/        /_/    \\_\\_|    |_| \\_/_/    \\_\\        |____/_/    \\_\\_| \\_|_|\\_\\";

        for (char c : asciiArt) {
            // Print each character
            std::cout << c;
            // Flush the output to ensure immediate display
            std::cout.flush();
            // Sleep for a short duration to slow down the printing speed
            // Adjust the sleep duration according to your preference
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        cout << "\n\t\t------------------------------------------------\n";
        cout << "\n\n\t\t1:Administrator Section";
        cout << "\n\n\t\t2:User Section";
        cout << "\n\n\t\t3:Shut Down the application";
        cout << "\n\n\t\tSelect Your Option (1-3): ";
    lable:
        cout << "\t\t";
        cin >> ch;
        try
        {
            if (ch < '1' || ch>'3')
                throw ch;
        }
        catch (char a)
        {
            (void)a; // silence "unreferenced local variable"
            cout << "\n\t\tChoose Correct Option:";
            goto lable;
        }

        switch (ch)
        {
        case '1':
            admin();
            break;
        case '2':
            user();
            break;
        case '3':
            system("CLS");
            cout << "\n\n\n\tApna Bank Application Closing";
            break;
        default:
            goto lable;
        }
        cin.ignore();
        cin.get();
    } while (ch != '3');
    return 0;
}
void write_Bank_Account()
{
    Bank_Account ac;
    ofstream outFile;
    outFile.open("Bank_Account.dat", ios::binary | ios::app);
    ac.create_Bank_Account();
    if (!isAccountNumberPresent(ac.getacno()))
        outFile.write(reinterpret_cast<char*> (&ac), sizeof(Bank_Account));
    outFile.close();
    // Create a new transaction file for the account
    outFile.open(to_string(ac.getacno()) + ".dat", ios::binary);
    outFile.close();
    fstream fil;
    fil.open(to_string(ac.getacno()) + ".dat", ios::binary | ios::app);
    if (!fil)
    {
        cout << "Personal Account File could not be open !! Press any Key...";
        return;
    }
    time_t now = time(0);
    char buf[26];
    safe_ctime(buf, sizeof(buf), &now);
    string t(buf);
    fil << ac.getBalance() << "  ";
    fil << "Credited  ";
    fil << t << "\n";
    fil.close();
}

void delete_Password(string username) {
    // Open the file containing the list of usernames and passwords
    ifstream inFile("Passwords.dat");

    // Create a temporary file to hold the updated list of Passwords
    ofstream tempFile("temp.dat");

    // Read each line of the file and write it to the temporary file if it doesn't match the given username
    string line, storedUsername, storedPassword;
    bool foundUsername = false;
    while (inFile >> storedUsername >> storedPassword)
    {
        if (storedUsername == username)
        {
            foundUsername = true;
        }
        else
        {
            tempFile << storedUsername << " " << storedPassword << endl;
        }
    }

    // Close the input and temporary files
    inFile.close();
    tempFile.close();

    // If the given username was found, replace the original file with the temporary file
    if (foundUsername)
    {
        remove("Passwords.dat");
        rename("temp.dat", "Passwords.dat");
    }

}

void delete_Bank_Account(int n)
{
    Bank_Account ac;
    bool flag = false;
    ifstream inFile;
    ofstream outFile;
    inFile.open("Bank_Account.dat", ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        return;
    }
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Bank_Account)))
    {
        if (ac.getacno() == n)
        {
            flag = true;
            break;
        }
    }
    if (flag == false)
    {
        cout << "\n\n\tBank_Account number does not exist";
        outFile.close();
        return;
    }

    outFile.open("Temp.dat", ios::binary);
    inFile.seekg(0, ios::beg);
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Bank_Account)))
    {
        if (ac.getacno() != n)
        {
            outFile.write(reinterpret_cast<char*> (&ac), sizeof(Bank_Account));
        }
    }
    inFile.close();
    outFile.close();
    remove("Bank_Account.dat");
    rename("Temp.dat", "Bank_Account.dat");

    delete_Password(to_string(n));

    string f = to_string(n) + ".dat";
    int l = static_cast<int>(f.length());
    char* removefile = new char[l + 1];
    safe_strcpy(removefile, static_cast<size_t>(l + 1), f.c_str());
    remove(removefile);
    delete[] removefile;
    cout << "\n\nRecord Deleted ..";
}


void display_sp(int n)
{
    Bank_Account ac;
    bool flag = false;
    ifstream inFile;
    inFile.open("Bank_Account.dat", ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        return;
    }
    cout << "\n\tACCOUNT DETAILS\n";
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Bank_Account)))
    {
        if (ac.getacno() == n)
        {
            ac.Display_Account();
            flag = true;
        }
    }
    inFile.close();
    if (flag == false)
        cout << "\n\n\tBank_Account number does not exist";
}


void display_all()
{
    system("CLS");
    Bank_Account ac;
    ifstream inFile;
    inFile.open("Bank_Account.dat", ios::binary);
    if (!inFile)
    {
        cout << "File could not be open !! Press any Key...";
        return;
    }
    cout << "\n\n\t\tBank_Account HOLDER LIST\n\n";
    cout << "------------------------------------------------------\n";
    cout << "|A/c no.      |NAME                |Type  |Balance   |\n";
    cout << "------------------------------------------------------\n";
    while (inFile.read(reinterpret_cast<char*> (&ac), sizeof(Bank_Account)))
    {
        ac.report();
    }
    cout << "------------------------------------------------------\n";
    inFile.close();
}
void Updation_Bank_Account(int n)
{
    bool found = false;
    Bank_Account ac;
    fstream File;
    File.open("Bank_Account.dat", ios::binary | ios::in | ios::out);
    if (!File)
    {
        cout << "File could not be open !! Press any Key...";
        return;
    }
    while (!File.eof() && found == false)
    {
        File.read(reinterpret_cast<char*> (&ac), sizeof(Bank_Account));
        if (ac.getacno() == n)
        {
            ac.Display_Account();
            cout << "\n\n\tPlease Enter The New Details of Bank_Account" << endl;
            ac.Updation();
            int pos = (-1) * static_cast<int>(sizeof(Bank_Account));
            File.seekp(pos, ios::cur);
            File.write(reinterpret_cast<char*> (&ac), sizeof(Bank_Account));
            cout << "\n\n\tRecord Updated";
            found = true;
        }
    }
    File.close();
    if (found == false)
        cout << "\n\n\tRecord Not Found ";
}

void Balance_withdraw_deposit(int n, int option, int amt)
{

    bool found = false;
    Bank_Account ac;
    fstream File;
    File.open("Bank_Account.dat", ios::binary | ios::in | ios::out);

    if (!File)
    {
        cout << "Account Records File could not be open !! Press any Key...";
        return;
    }
    while (!File.eof() && found == false)
    {
        File.read(reinterpret_cast<char*> (&ac), sizeof(Bank_Account));
        if (ac.getacno() == n)
        {
            ac.Display_Account();
            if (option == 1)
            {
                if (amt <= 0)
                {
                    cout << "\n\tInvalid Amount";
                    return;
                }
                ac.dep(amt);
            }
            if (option == 2)
            {

                if (amt <= 0)
                {
                    cout << "\n\tInvalid Amount";
                }
                int bal = ac.getBalance() - amt;
                if (bal < 0)
                {
                    cout << "Insufficience balance";
                    return;
                }
                else
                    ac.draw(amt);
            }
            int pos = (-1) * static_cast<int>(sizeof(ac));
            File.seekp(pos, ios::cur);
            File.write(reinterpret_cast<char*>(&ac), sizeof(Bank_Account));

            fstream fil;
            fil.open(to_string(n) + ".dat", ios::binary | ios::app);
            if (!fil)
            {
                cout << "Personal Account File could not be open !! Press any Key...";
                return;
            }

            time_t now = time(0);
            char buf[26];
            safe_ctime(buf, sizeof(buf), &now);
            string t(buf);
            fil << amt << "  ";
            if (option == 1)
            {
                fil << "Credited  ";
                fil << t << "\n";
            }

            if (option == 2)
            {
                fil << "Debited   ";
                fil << t << "\n";
            }
            cout << "\n\n\tRecord Updated";
            fil.close();
            found = true;
        }
    }
    File.close();
    if (found == false)
        cout << "\n\n\tRecord Not Found ";
}

void transfer_money(int source, int target)
{
    int amount;
    cout << "\n\t\tEnter amount to Transfer:";
    cin >> amount;
    if (!isAccountNumberPresent(target))
    {
        Balance_withdraw_deposit(source, 2, amount);
    }
    else
    {
        Balance_withdraw_deposit(source, 2, amount);
        Balance_withdraw_deposit(target, 1, amount);
    }
}

void passbook(int n)
{
    ifstream file;
    file.open(to_string(n) + ".dat", ios::binary);
    if (!file)
    {
        cout << "\nPassBook File Not Found\n";
        return;
    }
    else
    {
        display_sp(n);
        cout << "\n---------------------------------------------------------------\n";
        cout << "\n\n\n\t\t\tALL TRANSACTIONS\n\n";
        string line;
        while (getline(file, line))
        {
            cout << "\n\t" << line;
        }
    }
    file.close();
    return;
}
