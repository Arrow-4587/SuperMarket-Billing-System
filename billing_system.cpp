#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <windows.h>   // for Sleep() and system("cls")
using namespace std;

class Bill {
private:
    string Item;
    int Rate, Quantity;

public:
    Bill() : Item(""), Rate(0), Quantity(0) {}

    void setItem(const string &item) { Item = item; }
    void setRate(int rate) { Rate = rate; }
    void setQuant(int quant) { Quantity = quant; }

    string getItem() const { return Item; }
    int getRate() const { return Rate; }
    int getQuant() const { return Quantity; }
};

// Save an item to the inventory file
void saveItem(const Bill &b) {
    ofstream out("Bill.txt", ios::app);
    if (!out) {
        cout << "\tError: Cannot open file!" << endl;
        return;
    }
    out << b.getItem() << "," << b.getRate() << "," << b.getQuant() << "\n";
    out.close();
}

// Add new items to the inventory
void addItem(Bill &b) {
    bool close = false;
    while (!close) {
        int choice;
        cout << "\t1. Add Item\n";
        cout << "\t2. Back to Main Menu\n";
        cout << "\tEnter Choice: ";
        cin >> choice;

        if (cin.fail()) {  // input validation
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\tInvalid input. Try again.\n";
            Sleep(2000);
            continue;
        }

        if (choice == 1) {
            system("cls");
            string item;
            int rate, quant;

            cout << "\tEnter Item Name: ";
            cin >> item;
            cout << "\tEnter Rate of Item: ";
            cin >> rate;
            cout << "\tEnter Quantity of Item: ";
            cin >> quant;

            b.setItem(item);
            b.setRate(rate);
            b.setQuant(quant);

            saveItem(b);
            cout << "\tItem Added Successfully!\n";
            Sleep(2000);
        } else if (choice == 2) {
            close = true;
            cout << "\tReturning to Main Menu...\n";
            Sleep(2000);
        }
    }
}

// Print and generate a bill
void printBill() {
    system("cls");
    int total = 0;
    bool close = false;

    while (!close) {
        int choice;
        cout << "\t1. Add Item to Bill\n";
        cout << "\t2. Close Session\n";
        cout << "\tEnter Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\tInvalid input. Try again.\n";
            Sleep(2000);
            continue;
        }

        if (choice == 1) {
            string item;
            int quant;
            cout << "\tEnter Item Name: ";
            cin >> item;
            cout << "\tEnter Quantity: ";
            cin >> quant;

            ifstream in("Bill.txt");
            ofstream out("Bill_temp.txt");

            if (!in || !out) {
                cout << "\tError: File problem!\n";
                Sleep(2000);
                continue;
            }

            string line;
            bool found = false;

            while (getline(in, line)) {
                stringstream ss(line);
                string itemName;
                int itemRate, itemQuant;
                char delim1, delim2;

                getline(ss, itemName, ',');
                ss >> itemRate >> delim1 >> itemQuant;

                if (item == itemName) {
                    found = true;
                    if (quant <= itemQuant) {
                        int amount = itemRate * quant;
                        cout << "\n\tItem | Rate | Quantity | Amount\n";
                        cout << "\t" << itemName << " | " << itemRate
                             << " | " << quant << " | " << amount << endl;

                        int newQuant = itemQuant - quant;
                        out << itemName << "," << itemRate << "," << newQuant << "\n";
                        total += amount;
                    } else {
                        cout << "\tSorry, not enough stock available!\n";
                        out << line << "\n"; // keep original
                    }
                } else {
                    out << line << "\n"; // unchanged item
                }
            }

            if (!found) {
                cout << "\tItem Not Found!\n";
            }

            in.close();
            out.close();
            remove("Bill.txt");
            rename("Bill_temp.txt", "Bill.txt");

            Sleep(2000);
        } else if (choice == 2) {
            close = true;
            cout << "\tClosing Billing Session...\n";
            Sleep(2000);
        }
    }

    system("cls");
    cout << "\n\n\tTotal Bill ----------------- : " << total << endl;
    cout << "\tThanks For Shopping!\n";
    Sleep(3000);
}

// Main function
int main() {
    Bill b;
    bool exit = false;

    while (!exit) {
        system("cls");
        int val;

        cout << "\tWelcome To Super Market Billing System\n";
        cout << "\t**************************************\n";
        cout << "\t1. Add Item\n";
        cout << "\t2. Print Bill\n";
        cout << "\t3. Exit\n";
        cout << "\tEnter Choice: ";
        cin >> val;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\tInvalid input. Try again.\n";
            Sleep(2000);
            continue;
        }

        if (val == 1) {
            system("cls");
            addItem(b);
        } else if (val == 2) {
            printBill();
        } else if (val == 3) {
            exit = true;
            cout << "\tGoodbye!\n";
            Sleep(2000);
        } else {
            cout << "\tInvalid Choice. Try again.\n";
            Sleep(2000);
        }
    }
    return 0;
}
