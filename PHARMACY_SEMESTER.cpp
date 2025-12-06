#include <iostream>
#include <conio.h>
#include <windows.h>
#include <iomanip>
using namespace std;

string Medicine[1000];
int Price[1000];
int Qty[1000];
int total_medicine = 0;
string reviews[200];
int num = 0;

void SetColor(unsigned short color);
int safeInput();
void phar_gui();
void loadDefaultMedicines();
bool phar_owner();
void owner_options();
void add_medicine();
void phar_customer();
void viewStock();
void searchMed();
void RemoveMed();
void LowStock();
void updateMed();
void SeeReviews()
{
    if (num == 0)
    {
        cout << "No Reviews Yet." << endl;
        cout << "Press Any Key to Exit....";
        getch();
    }
    for (int i = 0; i < num; i++)
    {
        cout << "\n\n\nUser " << i + 1 << ": " << reviews[i] << endl;
    }
    cout << "Press Any Key to Exit....";
    getch();
}
void PlaceOrder()
{
    system("cls");
    phar_gui();

    if (total_medicine == 0)
    {
        cout << "\n\t\tNo medicines available!\n\n";
        cout << "Press any key...";
        _getch();
        return;
    }

    string orderName[100];
    int orderQty[100];
    int orderCount = 0;
    double totalBill = 0;

    cout << "\t\t\t  PLACE YOUR ORDER\n";
    cout << "\t\t\t══════════════════════════\n\n";
    viewStock();

    char choice;
    do
    {
        cout << "\nEnter Medicine Name: ";
        cin.ignore();
        getline(cin, orderName[orderCount]);

        bool found = false;
        for (int i = 0; i < total_medicine; i++)
        {
            if (Medicine[i] == orderName[orderCount])
            {
                cout << "Available Stock: " << Qty[i] << " units\n";
                cout << "Enter Quantity: ";
                int qty;
                cin >> qty;

                if (qty <= 0)
                {
                    cout << "Invalid quantity!\n";
                    break;
                }
                if (qty > Qty[i])
                {
                    cout << "Only " << Qty[i] << " units available!\n";
                    break;
                }

                orderQty[orderCount] = qty;
                double itemTotal = qty * Price[i];
                totalBill += itemTotal;

                cout << qty << " x " << Medicine[i] << " = Rs." << itemTotal << endl;
                cout << "Added to cart!\n";

                Qty[i] -= qty;
                orderCount++;
                found = true;
                break;
            }
        }

        if (!found)
            cout << "Medicine not found!\n";

        cout << "\nAdd another medicine? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    if (orderCount > 0)
    {
        system("cls");
        phar_gui();
        SetColor(10);
        cout << "\n\t\t\t  FINAL BILL\n";
        cout << "\t\t\t══════════════════════════\n";
        SetColor(14);

        cout << fixed << setprecision(2);
        cout << "   Item                         Qty    Amount\n";
        cout << "   -------------------------------------------\n";

        for (int i = 0; i < orderCount; i++)
        {
            for (int j = 0; j < total_medicine; j++)
            {
                if (Medicine[j] == orderName[i])
                {
                    cout << "   " << left << setw(25) << orderName[i]
                         << setw(6) << orderQty[i]
                         << "Rs." << (orderQty[i] * Price[j]) << endl;
                    break;
                }
            }
        }

        cout << "   -------------------------------------------\n";
        SetColor(10);
        cout << "   TOTAL AMOUNT:                Rs." << totalBill << endl;
        SetColor(11);
        cout << "\n   Thank you for your purchase!\n";
        cout << "   Visit again at Pharmacy+!\n\n";
        SetColor(14);
    }
    else
    {
        cout << "\nNo items ordered.\n";
    }

    cout << "Press any key to continue...";
    _getch();
}

int main()
{
    loadDefaultMedicines();
    while (true)
    {
        system("chcp 65001 >nul");
        system("cls");

        phar_gui();

        cout << "Who You Are?\n";
        cout << "1. Owner\n2. Customer\n3. Exit\nEnter: ";
        int n = safeInput();

        while (n != 1 && n != 2 && n != 3)
        {
            cout << "Invalid input! Enter 1, 2 or 3: ";
            n = safeInput();
        }

        if (n == 1)
        {
            if (phar_owner())
                owner_options();
        }
        else if (n == 2)
            phar_customer();
        else
            return 0;
    }
}

void phar_gui()
{
    system("cls");
    SetColor(9);
    cout << "\t\t██████╗ ██╗  ██╗ █████╗ ██████╗ ███╗   ███╗ █████╗  ██████╗██╗   ██╗\n";
    cout << "\t\t██╔══██╗██║  ██║██╔══██╗██╔══██╗████╗ ████║██╔══██╗██╔════╝╚██╗ ██╔╝\n";
    cout << "\t\t██████╔╝███████║███████║██████╔╝██╔████╔██║███████║██║      ╚████╔╝ \n";
    cout << "\t\t██╔═══╝ ██╔══██║██╔══██║██╔══██╗██║╚██╔╝██║██╔══██║██║       ╚██╔╝  \n";
    cout << "\t\t██║     ██║  ██║██║  ██║██║  ██║██║ ╚═╝ ██║██║  ██║╚██████╗   ██║    \n\n\n";
    SetColor(14);
}

void SetColor(unsigned short color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int safeInput()
{
    int x;
    while (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Enter a number: ";
    }
    return x;
}

void loadDefaultMedicines()
{
    if (total_medicine > 10)
        return;

    Medicine[0] = "Paracetamol";
    Price[0] = 45;
    Qty[0] = 250;
    Medicine[1] = "Amoxicillin";
    Price[1] = 180;
    Qty[1] = 80;
    Medicine[2] = "Crocin";
    Price[2] = 65;
    Qty[2] = 150;
    Medicine[3] = "Panadol";
    Price[3] = 120;
    Qty[3] = 90;
    Medicine[4] = "Brufen";
    Price[4] = 95;
    Qty[4] = 200;
    Medicine[5] = "Flagyl";
    Price[5] = 110;
    Qty[5] = 60;
    Medicine[6] = "Augmentin";
    Price[6] = 420;
    Qty[6] = 40;
    Medicine[7] = "Disprin";
    Price[7] = 55;
    Qty[7] = 300;
    Medicine[8] = "ORS Powder";
    Price[8] = 35;
    Qty[8] = 500;
    Medicine[9] = "Rantac";
    Price[9] = 78;
    Qty[9] = 120;

    total_medicine = 10;
}

bool phar_owner()
{
    system("cls");
    phar_gui();

    string password;
    char ch;
    int attempts = 3;

    while (attempts > 0)
    {
        cout << "\nEnter Password (" << attempts << " attempts left): ";
        password = "";

        while ((ch = getch()) != '\r')
        {
            if (ch == '\b' && !password.empty())
            {
                password.pop_back();
                cout << "\b \b";
            }
            else if (ch != '\b')
            {
                password += ch;
                cout << '*';
            }
        }
        cout << endl;

        if (password == "CS-81-2025")
        {
            SetColor(10);
            cout << "ACCESS GRANTED!\n\n";
            SetColor(14);
            cout << "Press any key to continue...";
            getch();
            return true;
        }
        else
        {
            SetColor(12);
            cout << "Incorrect Password!\n";
            SetColor(14);
            attempts--;
        }
    }
    SetColor(12);
    cout << "Access Denied!\n";
    SetColor(14);
    Sleep(2000);
    return false;
}

void owner_options()
{
    while (true)
    {
        system("cls");
        phar_gui();
        SetColor(10);
        cout << "\t\t\tOWNER DASHBOARD\n\n";
        SetColor(7);
        cout << "   [1] Add Medicine\n";
        cout << "   [2] View Stock\n";
        cout << "   [3] Search Medicine\n";
        cout << "   [4] Update Stock/Price\n";
        cout << "   [5] Remove Medicine\n";
        cout << "   [6] Low Stock Alert (<10)\n";
        cout << "   [7] See Reviews\n";
        cout << "   [8] Logout & Exit\n";
        cout << "   Select [1-8]: ";

        int n = safeInput();

        if (n == 1)
            add_medicine();
        else if (n == 2)
            viewStock();
        else if (n == 3)
            searchMed();
        else if (n == 4)
            updateMed();
        else if (n == 5)
            RemoveMed();
        else if (n == 6)
            LowStock();
        else if (n == 7)
            SeeReviews();
        else if (n == 8)
        {
            SetColor(10);
            cout << "\nThanks for using Pharmacy+ System!\n";
            SetColor(14);
            Sleep(1500);
            return;
        }
        else
        {
            cout << "Invalid option!\n";
            Sleep(800);
        }
    }
}

void add_medicine()
{
    while (true)
    {
        system("cls");
        phar_gui();

        cout << "\nEnter Medicine Name: ";
        getline(cin, Medicine[total_medicine]);

        bool exists = false;
        for (int i = 0; i < total_medicine; i++)
        {
            if (Medicine[i] == Medicine[total_medicine])
            {
                cout << "\nAlready exists! Try another name.\n";
                exists = true;
                break;
            }
        }
        if (exists)
        {
            cout << "Press any key to try again...";
            _getch();
            continue;
        }

        cout << "Enter Price: ";
        Price[total_medicine] = safeInput();
        cout << "Enter Quantity: ";
        Qty[total_medicine] = safeInput();

        total_medicine++;
        cout << "\nMedicine added!\n";

        if (total_medicine >= 1000)
        {
            cout << "Inventory full!\n";
            _getch();
            return;
        }

        cout << "\nPress 0 to stop, any key to add more: ";
        if (getch() == '0')
            return;
    }
}

void phar_customer()
{
    while (true)
    {
        system("cls");
        phar_gui();
        SetColor(11);
        cout << "\t\t\tCustomer Features:\n\n\n"
             << endl;
        cout << "\t\t1. View Available Medicines" << endl;
        cout << "\t\t2. Search for Medicine" << endl;
        cout << "\t\t3. Place Order" << endl;
        cout << "\t\t4. Give Reviews" << endl;
        cout << "\t\t5. About us." << endl;

        cout << "\t\t0. Log Out" << endl;
        int choice;
        cout << "   Choice: ";
        cin >> choice;
        if (choice == 1)
            viewStock();
        else if (choice == 2)
            searchMed();
        else if (choice == 3)
            PlaceOrder();
        else if (choice == 4)
        {

            cout << "Enter Your Reviews Here: ";
            cin.ignore();
            getline(cin, reviews[num]);
            num++;
        }
        else if (choice == 0)
            return;
        else
        {
            cout << "Invalid choice!\n";
            Sleep(800);
        }
    }
}

void viewStock()
{
    system("cls");
    phar_gui();
    cout << "  ---- ------------------------ ---------  --------\n";
    cout << "  No.  Medicine Name             Price       Quantity\n";
    cout << "  ---- ------------------------ ---------  --------\n";

    if (total_medicine == 0)
    {
        cout << "\n\t\t     No medicines in stock.\n\n";
    }
    else
    {
        for (int i = 0; i < total_medicine; i++)
        {
            cout << "  " << setw(3) << right << i + 1 << ". ";
            cout << left << setw(25) << Medicine[i].substr(0, 24);
            cout << "Rs." << setw(8) << Price[i];
            cout << setw(12) << Qty[i] << endl;
        }
    }
    cout << "\n  Total Medicines: " << total_medicine << endl;
    cout << "  Press any key to go back...";
    _getch();
}

void searchMed()
{
    system("cls");
    phar_gui();
    string search;
    cout << "Enter medicine name: ";
    cin.ignore();
    getline(cin, search);

    bool found = false;
    for (int i = 0; i < total_medicine; i++)
    {
        if (Medicine[i] == search)
        {
            SetColor(10);
            cout << "\nFOUND!\n";
            cout << "Name    : " << Medicine[i] << endl;
            cout << "Price   : Rs." << Price[i] << endl;
            cout << "Stock   : " << Qty[i] << endl;
            SetColor(14);
            found = true;
            break;
        }
    }
    if (!found)
    {
        SetColor(12);
        cout << "\nMedicine not found!\n";
        SetColor(14);
    }
    cout << "\nPress any key...";
    _getch();
}

void RemoveMed()
{
    system("cls");
    phar_gui();

    if (total_medicine == 0)
    {
        cout << "\nNo medicines to remove!\n";
        _getch();
        return;
    }

    string name;
    cout << "\nEnter medicine name to remove: ";
    cin.ignore();
    getline(cin, name);

    bool found = false;
    for (int i = 0; i < total_medicine; i++)
    {
        if (Medicine[i] == name)
        {
            cout << "\nFound: " << Medicine[i] << endl;
            cout << "Delete? (y/n): ";
            char c = _getch();
            cout << c << endl;

            if (c == 'y' || c == 'Y')
            {
                for (int j = i; j < total_medicine - 1; j++)
                {
                    Medicine[j] = Medicine[j + 1];
                    Price[j] = Price[j + 1];
                    Qty[j] = Qty[j + 1];
                }
                total_medicine--;
                SetColor(10);
                cout << "Removed successfully!\n";
                SetColor(14);
            }
            else
            {
                cout << "Cancelled.\n";
            }
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Not found!\n";
    cout << "\nPress any key...";
    _getch();
}

void LowStock()
{
    system("cls");
    phar_gui();
    cout << "------------------------------\n";
    cout << " LOW STOCK MEDICINES (<10)\n";
    cout << "------------------------------\n";

    bool any = false;
    for (int i = 0; i < total_medicine; i++)
    {
        if (Qty[i] < 10)
        {
            cout << Medicine[i] << "\t\t" << Qty[i] << endl;
            any = true;
        }
    }
    if (!any)
        cout << "All medicines in good stock!\n";
    cout << "\nPress any key...";
    _getch();
}

void updateMed()
{
    system("cls");
    phar_gui();
    string search;
    cout << "Enter medicine name to update: ";
    cin.ignore();
    getline(cin, search);

    bool found = false;
    for (int i = 0; i < total_medicine; i++)
    {
        if (Medicine[i] == search)
        {
            SetColor(10);
            cout << "\nMedicine Found!\n";
            cout << "Current Price: " << Price[i] << endl;
            cout << "Current Stock: " << Qty[i] << endl;

            cout << "\nEnter new price: ";
            Price[i] = safeInput();
            cout << "Enter new stock: ";
            Qty[i] = safeInput();

            cout << "UPDATED SUCCESSFULLY!\n";
            SetColor(14);
            found = true;
            break;
        }
    }
    if (!found)
    {
        SetColor(12);
        cout << "\nMedicine not found!\n";
        SetColor(14);
    }
    cout << "\nPress any key...";
    _getch();
}