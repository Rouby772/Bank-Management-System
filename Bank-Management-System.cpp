#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <vector>
#include <cstdio>
#include <fstream>

using namespace std;

const string file_path = "clients.txt";
void show_main_menu_screen();
void show_transactions_menu_screen();

struct st_client_data
{
    string acc_num;
    string pin_code;
    string name;
    string phone_num;
    double acc_balance;
    bool mark_to_delete = false;
};

enum en_options { show_clients = 1, add_clients = 2, delete_client = 3, update_client = 4, find_client = 5, transactions = 6, e_exit = 7 };

enum en_trans_options { deposit = 1, withdraw = 2, e_total_balances = 3, main_menu = 4 };
vector <string> split_string_to_vector(string s1, string delim)
{
    short pos = 0;
    string sword;
    short counter = 0;
    vector <string> v_tokens;

    while ((pos = s1.find(delim)) != std::string::npos)
    {
        sword = s1.substr(0, pos);
        if (sword != "")
        {
            v_tokens.push_back(sword);
        }
        s1.erase(0, pos + delim.length());
    }

    if (s1 != "")
    {
        v_tokens.push_back(s1);
    }
    return v_tokens;
}

string read_acc_num()
{
    string acc_num;
    cout << "Enter Account Number: \n";
    getline(cin >> ws, acc_num);

    return acc_num;
}

st_client_data fill_stuct(vector <string> v_data)
{
    st_client_data st_data;
    st_data.acc_num = v_data[0];
    st_data.pin_code = v_data[1];
    st_data.name = v_data[2];
    st_data.phone_num = v_data[3];
    st_data.acc_balance = stod(v_data[4]);

    return st_data;
}

vector <st_client_data> read_data_from_file()
{
    st_client_data st_data;
    vector <st_client_data> st_clients;
    fstream file;
    string line;
    file.open(file_path, ios::in);
    if (file.is_open())
    {
        while (getline(file, line))
        {
            st_data = fill_stuct(split_string_to_vector(line, "#//#"));
            st_clients.push_back(st_data);
        }
        file.close();
    }
    return st_clients;
}

void print_clients_record(st_client_data data)
{
    cout << "| " << setw(15) << left << data.acc_num;
    cout << "| " << setw(10) << left << data.pin_code;
    cout << "| " << setw(20) << left << data.name;
    cout << "| " << setw(12) << left << data.phone_num;
    cout << "| " << setw(12) << left << data.acc_balance;
}

void print_clients_info(vector <st_client_data> v_client)
{

    cout << "\t\t\tClient List (" << v_client.size() << ") Client(s)\n";
    cout << "---------------------------------------------------------------------------\n";
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(20) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n---------------------------------------------------------------------------\n";
    for (st_client_data& client : v_client)
    {
        print_clients_record(client);
        cout << endl;
    }
    cout << "---------------------------------------------------------------------------\n";
}

void print_client_info(st_client_data data)
{
    cout << "**********************\n";
    cout << "     Client Info :    \n";
    cout << "**********************\n";
    cout << "Account Number  : " << data.acc_num << endl;
    cout << "PIN Code        : " << data.pin_code << endl;
    cout << "Name            : " << data.name << endl;
    cout << "Phone Number    : " << data.phone_num << endl;
    cout << "Account Balance : " << data.acc_balance << endl;
    cout << "**********************\n";
}

void print_clients_record_shortcut(st_client_data data)
{
    cout << "| " << setw(15) << left << data.acc_num;
    cout << "| " << setw(20) << left << data.name;
    cout << "| " << setw(12) << left << data.acc_balance;
}

void print_clients_info_shortcut(vector <st_client_data> v_client, double& t_balances)
{
    if (v_client.size() == 0)
    {
        cout << "NO Clients Available In The System !!\n";
    }
    else
    {
        cout << "\t\t\tClient List (" << v_client.size() << ") Client(s)\n";
        cout << "---------------------------------------------------------------------------\n";
        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(15) << "Balance";
        cout << "\n---------------------------------------------------------------------------\n";
        for (st_client_data& client : v_client)
        {
            t_balances += client.acc_balance;
            print_clients_record_shortcut(client);
            cout << endl;
        }
        cout << "---------------------------------------------------------------------------\n";
    }
}

bool client_exist_by_acc_num(string acc_num)
{
    vector<st_client_data> v_data = read_data_from_file();

    for (st_client_data& i : v_data)
    {
        if (i.acc_num == acc_num)
        {
            return 1;
        }
    }
    return 0;
}

short read_main_menu_answer()
{
    short answer;
    do
    {
        cout << "Choose What Do You Want To Do [1 to 7]\n";
        cin >> answer;
    } while (answer < 1 || answer > 7);
    return answer;
}

short read_transactions_menu_answer()
{
    short answer;
    do
    {
        cout << "Choose What Do You Want To Do [1 to 4]\n";
        cin >> answer;
    } while (answer < 1 || answer > 4);
    return answer;
}

double read_deposit_amount()
{
    double d_amount;
    cout << "Enter Deposit Amount :  \n";
    cin >> d_amount;
    return d_amount;
}

double read_withdraw_amount()
{
    double w_amount;
    cout << "Enter Withdraw Amount :  \n";
    cin >> w_amount;
    return w_amount;
}

string convert_record_to_line(st_client_data info, string delim)
{
    string st_line;
    st_line = info.acc_num + delim;
    st_line += info.pin_code + delim;
    st_line += info.name + delim;
    st_line += info.phone_num + delim;
    st_line += to_string(info.acc_balance);
    return st_line;
}

st_client_data read_client_data()
{
    st_client_data st_data;
    cout << "Enter Account Number : \n";
    getline(cin >> ws, st_data.acc_num);
    while (client_exist_by_acc_num(st_data.acc_num))
    {
        cout << "Client With [" << st_data.acc_num << "] Already Exist .. Enter Another Account Number : ";
        getline(cin >> ws, st_data.acc_num);
    }

    cout << "\nPlease Enter Client Data :\n";
    cout << "Enter PIN Code        :   ";
    getline(cin >> ws, st_data.pin_code);
    cout << "Enter Name            :   ";
    getline(cin, st_data.name);
    cout << "Enter phone Number    :   ";
    getline(cin, st_data.phone_num);
    cout << "Enter Account Balance :   ";
    cin >> st_data.acc_balance;

    return st_data;
}

void save_data_to_file(vector <st_client_data> v_clients)
{
    st_client_data st_data;
    fstream file;
    file.open("clients.txt", ios::out);
    if (file.is_open())
    {
        for (st_client_data& c : v_clients)
        {
            if (c.mark_to_delete == false)
            {
                string s = convert_record_to_line(c, "#//#");
                file << s << endl;
            }
        }
    }
    file.close();
}

void add_data_line_to_file(st_client_data st_data)
{
    fstream file;
    file.open(file_path, ios::app);
    if (file.is_open())
    {
        string s = convert_record_to_line(st_data, "#//#");
        file << s << endl;
    }
    file.close();
}

bool find_client_by_acc_num(string acc_num, st_client_data& st_client, vector <st_client_data> v_data)
{
    for (st_client_data& i : v_data)
    {
        if (i.acc_num == acc_num)
        {
            st_client = i;
            return 1;
        }
    }
    return 0;
}

bool mark_client_to_delete(string acc_num, st_client_data& client, vector <st_client_data>& v_clients)
{
    for (st_client_data& c : v_clients)
    {
        if (c.acc_num == acc_num)
        {
            c.mark_to_delete = true;
            return 1;
        }
    }
    return 0;
}

bool delete_client_data(vector < st_client_data>& v_clients)
{
    st_client_data client;
    bool i = false;
    char answer = 'y';
    do {
        cout << "\nEnter Account Number  :   ";
        getline(cin >> ws, client.acc_num);
        if (i = find_client_by_acc_num(client.acc_num, client, v_clients))
        {
            print_client_info(client);
            cout << "Are You Sure You Want To Delete This Client ? (Y/N) : ";
            cin >> answer;
            if (answer == 'Y' || answer == 'y')
            {
                mark_client_to_delete(client.acc_num, client, v_clients);
                save_data_to_file(v_clients);
                v_clients = read_data_from_file();
                cout << "\n\nClient Deleted Successfully.\n";
                return 1;
            }
            else
            {
                return 0;
            }
        }
        else
        {
            cout << "\nClient With Account Number [" << client.acc_num << "] Not Found !!\n";
        }
    } while (i == 0);
}

st_client_data update_client_record(string acc_num)
{
    st_client_data st_data;
    cout << "\nPlease Enter Client Data :\n";
    st_data.acc_num = acc_num;
    cout << "Enter PIN Code        :   ";
    getline(cin >> ws, st_data.pin_code);
    cout << "Enter Name            :   ";
    getline(cin, st_data.name);
    cout << "Enter phone Number    :   ";
    getline(cin, st_data.phone_num);
    cout << "Enter Account Balance :   ";
    cin >> st_data.acc_balance;

    return st_data;
}

bool update_client_data(vector < st_client_data>& v_clients)
{
    bool i = false;
    st_client_data st_data;
    char answer = 'y';
    do {
        cout << "\nEnter Account Number  :   ";
        getline(cin >> ws, st_data.acc_num);
        if (i = find_client_by_acc_num(st_data.acc_num, st_data, v_clients))
        {
            print_client_info(st_data);
            cout << "Are You Sure You Want To Update This Client data ? (Y/N) : ";
            cin >> answer;
            if (answer == 'Y' || answer == 'y')
            {
                for (st_client_data& i : v_clients)
                {
                    if (st_data.acc_num == i.acc_num)
                    {
                        i = update_client_record(st_data.acc_num);
                        break;
                    }
                }
                save_data_to_file(v_clients);
                cout << "\n\nClient Updated Successfully.\n";
                return 1;
            }
            else
            {
                return 0;
            }

        }
        else
        {
            cout << "\nClient With Account Number [" << st_data.acc_num << "] Not Found !!\n";
        }
    } while (i == 0);
}

bool update_acc_balance(string acc_num, int deposit_amount, st_client_data client, vector < st_client_data>& v_clients)
{
    for (st_client_data& i : v_clients)
    {
        if (i.acc_num == acc_num)
        {
            i.acc_balance += deposit_amount;
            save_data_to_file(v_clients);
            cout << "done Successfully ... New Balance is : " << i.acc_balance << endl;
            return 1;
        }
    }
    return 0;
}

void deposit_acc(vector <st_client_data> v_data)
{

    st_client_data st_data;

    char answer = 'Y';
    int deposit_amount = 0;

    string acc_num = read_acc_num();
    while (!find_client_by_acc_num(acc_num, st_data, v_data))
    {
        cout << "Client With [" << acc_num << "] Does Not Exist. \n";
        acc_num = read_acc_num();
    }

    print_client_info(st_data);
    deposit_amount = read_deposit_amount();

    cout << "Are you sure you want perform this transaction ? (Y/N) :  ";
    cin >> answer;
    if (toupper(answer) == 'Y')
    {
        update_acc_balance(acc_num, deposit_amount, st_data, v_data);
    }
}

void withdraw_acc(vector <st_client_data> v_data)
{

    st_client_data st_data;

    char answer = 'Y';
    int withdraw_amount = 0;

    string acc_num = read_acc_num();
    while (!find_client_by_acc_num(acc_num, st_data, v_data))
    {
        cout << "Client With [" << acc_num << "] Does Not Exist. \n";
        acc_num = read_acc_num();
    }
    print_client_info(st_data);
    withdraw_amount = read_withdraw_amount();

    while (withdraw_amount > st_data.acc_balance)
    {
        cout << "Amount Exceeds The balance .. You can Withdraw up to : " << st_data.acc_balance << endl;
        withdraw_amount = read_withdraw_amount();
    }

    cout << "Are you sure you want perform this transaction ? (Y/N) :  ";
    cin >> answer;
    if (toupper(answer) == 'Y')
    {
        update_acc_balance(acc_num, -1 * withdraw_amount, st_data, v_data);
    }

}

void total_balances(vector <st_client_data> v_data)
{
    st_client_data st_data;
    double t_balances = 0;
    print_clients_info_shortcut(v_data, t_balances);

    cout << "\n\t\t\t**********************************************************\n";
    cout << "\t\t\t\t\tTotal Balances =  " << t_balances << endl;
    cout << "\t\t\t**********************************************************\n\n";

}

void add_new_client()
{
    st_client_data st_data = read_client_data();
    add_data_line_to_file(st_data);
}

void add_new_clients()
{
    char add_more = 'y';
    do {
        cout << "\nAdding New Client : \n";
        add_new_client();
        cout << "Client Added Successfully ... Do You Want To Add More Clients ? (Y/N)  :  ";
        cin >> add_more;
    } while (toupper(add_more) == 'Y');
}

void go_back_to_main_menu()
{
    cout << "Press Any Key To Continue To Main Menu....\n";
    system("pause>0");
    show_main_menu_screen();
}

void show_Add_new_clients_screen()
{
    cout << "***************************\n";
    cout << "    Add Client Screen      \n";
    cout << "***************************\n";
    add_new_clients();
}

void show_delete_client_screen()
{
    cout << "***************************\n";
    cout << "    Delete Client Screen   \n";
    cout << "***************************\n";
    vector <st_client_data> v_data = read_data_from_file();
    delete_client_data(v_data);
}

void show_all_clients_screen()
{
    cout << "***************************\n";
    cout << "    Show Clients Screen     \n";
    cout << "***************************\n";
    vector <st_client_data> v_client_data = read_data_from_file();
    print_clients_info(v_client_data);
}

void show_update_client_screen()
{
    cout << "*********************************\n";
    cout << "    Update Clients Info Screen     \n";
    cout << "*********************************\n";
    vector <st_client_data> v_client_data = read_data_from_file();
    update_client_data(v_client_data);
}

void show_find_client_screen()
{
    cout << "***************************\n";
    cout << "    Find Client Screen     \n";
    cout << "***************************\n";
    st_client_data st_data;
    vector <st_client_data> v_client_data = read_data_from_file();
    string acc_num = read_acc_num();
    if (find_client_by_acc_num(acc_num, st_data, v_client_data))
    {
        print_client_info(st_data);
    }
    else
    {
        cout << "\nClient With Account Number [" << acc_num << "] Not Found !!\n";
    }
}

void show_program_end_screen()
{
    cout << "***************************\n";
    cout << "    Program End Screen     \n";
    cout << "***************************\n";
}

void go_back_to_transaction_menu()
{
    cout << "Press Any Key To Continue To Transaction Menu....\n";
    system("pause>0");
    show_transactions_menu_screen();
}

void show_deposit_screen()
{
    cout << "***************************\n";
    cout << "    Deposit Screen     \n";
    cout << "***************************\n";
    vector <st_client_data> v_client_data = read_data_from_file();
    deposit_acc(v_client_data);
}

void show_whithdraw_screen()
{
    cout << "***************************\n";
    cout << "    Withdraw Screen     \n";
    cout << "***************************\n";
    vector <st_client_data> v_client_data = read_data_from_file();
    withdraw_acc(v_client_data);
}

void show_Total_balances_screen()
{
    cout << "***************************\n";
    cout << "   Total Balances Screen     \n";
    cout << "***************************\n";
    vector <st_client_data> v_client_data = read_data_from_file();
    total_balances(v_client_data);
}

void perform_main_menu_option(en_trans_options en_trans_option)
{
    switch (en_trans_option)
    {
    case en_trans_options::deposit:
        system("cls");
        show_deposit_screen();
        go_back_to_transaction_menu();
        break;

    case en_trans_options::withdraw:
        system("cls");
        show_whithdraw_screen();
        go_back_to_transaction_menu();
        break;

    case en_trans_options::e_total_balances:
        system("cls");
        show_Total_balances_screen();
        go_back_to_transaction_menu();
        break;

    case en_trans_options::main_menu:
        system("cls");
        show_main_menu_screen();
        break;

    }
}

void show_transactions_menu_screen()
{
    system("cls");
    cout << "**************************************\n";
    cout << "       Transactions Menu Screen             \n";
    cout << "**************************************\n";
    cout << "   [1] Deposit.\n";
    cout << "   [2] Withdraw.\n";
    cout << "   [3] Total Balances.\n";
    cout << "   [4] Main Menu.\n";
    cout << "**************************************\n";
    perform_main_menu_option(en_trans_options(read_transactions_menu_answer()));
}

void perform_main_menu_option(en_options en_option)
{
    switch (en_option)
    {
    case en_options::show_clients:
        system("cls");
        show_all_clients_screen();
        go_back_to_main_menu();
        break;

    case en_options::add_clients:
        system("cls");
        show_Add_new_clients_screen();
        go_back_to_main_menu();
        break;

    case en_options::delete_client:
        system("cls");
        show_delete_client_screen();
        go_back_to_main_menu();
        break;

    case en_options::update_client:
        system("cls");
        show_update_client_screen();
        go_back_to_main_menu();
        break;


    case en_options::find_client:
        system("cls");
        show_find_client_screen();
        go_back_to_main_menu();
        break;

    case en_options::transactions:
        system("cls");
        show_transactions_menu_screen();
        break;

    case en_options::e_exit:
        system("cls");
        show_program_end_screen();
        break;

    }
}

void show_main_menu_screen()
{
    system("cls");
    cout << "**************************************\n";
    cout << "         Main Menu Screen             \n";
    cout << "**************************************\n";
    cout << "   [1] Show Clients List.\n";
    cout << "   [2] Add New Client.\n";
    cout << "   [3] Delete Client.\n";
    cout << "   [4] Update Client Info.\n";
    cout << "   [5] Find Client.\n";
    cout << "   [6] Transactions.\n";
    cout << "   [7] Exit.\n";
    cout << "**************************************\n";
    perform_main_menu_option(en_options(read_main_menu_answer()));
}

int main()
{
    show_main_menu_screen();
    system("pause>0");
    return 0;
}
