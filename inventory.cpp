#include <iostream>
#include <iomanip>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>
using namespace std;

const int LOW_STOCK_THRESHOLD = 10;
const int MAX_NAME = 50;
const int MAX_SUPPLIER = 50;
const int MAX_DATE = 11; 

struct Item {
    int id;
    char name[MAX_NAME];
    int quantity;
    char supplier[MAX_SUPPLIER];
    char expiry[MAX_DATE];
    Item* next;
};

Item* head = nullptr;


void getCurrentDate(char* buffer) {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    snprintf(buffer, MAX_DATE, "%04d-%02d-%02d", now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
}



bool parseDate(const char* dateStr, tm &date) {
    int y, m, d;
    if (sscanf(dateStr, "%d-%d-%d", &y, &m, &d) != 3) return false;
    date = {};
    date.tm_year = y - 1900;
    date.tm_mon = m - 1;
    date.tm_mday = d;
    return true;
}


bool isDateWithin(const char* todayStr, const char* expiryStr, int days) {
    tm today_tm = {}, expiry_tm = {};
    if (!parseDate(todayStr, today_tm) || !parseDate(expiryStr, expiry_tm)) return false;

    time_t t_today = mktime(&today_tm);
    time_t t_expiry = mktime(&expiry_tm);

    double diff = difftime(t_expiry, t_today) / (60 * 60 * 24);
    return diff >= 0 && diff <= days;
}


void addItem() {
    Item* newItem = new Item;
    cout << "Enter Item ID: ";
    cin >> newItem->id;
    cout << "Enter Item Name: ";
    cin.ignore();
    cin.getline(newItem->name, MAX_NAME);
    cout << "Enter Quantity: ";
    cin >> newItem->quantity;
    cout << "Enter Supplier Name: ";
    cin.ignore();
    cin.getline(newItem->supplier, MAX_SUPPLIER);
    cout << "Enter Expiry Date (YYYY-MM-DD): ";
    cin.getline(newItem->expiry, MAX_DATE);

    newItem->next = head;
    head = newItem;
    cout << " Item added successfully!\n";

    if (newItem->quantity < LOW_STOCK_THRESHOLD) {
        cout << " Low stock: " << newItem->name << " (Quantity: " << newItem->quantity << ")\n";
    }
}


void viewInventory() {
    cout << left << setw(6) << "ID" << setw(20) << "Name" << setw(10) << "Qty"
         << setw(20) << "Supplier" << setw(12) << "Expiry" << endl;
    cout << string(68, '-') << endl;
    for (Item* curr = head; curr; curr = curr->next) {
        cout << left << setw(6) << curr->id << setw(20) << curr->name
             << setw(10) << curr->quantity << setw(20) << curr->supplier
             << setw(12) << curr->expiry << endl;
    }
}


void updateItem() {
    int id;
    cout << "Enter Item ID to update: ";
    cin >> id;

    Item* curr = head;
    while (curr) {
        if (curr->id == id) {
            cout << "1. Update Quantity\n2. Update Supplier\n3. Update Expiry Date\nChoose option: ";
            int choice;
            cin >> choice;
            cin.ignore();
            switch (choice) {
                case 1: {
                    cout << "Enter quantity to add (+) or subtract (-): ";
                    int qty;
                    cin >> qty;
                    curr->quantity += qty;
                    if (curr->quantity < 0) curr->quantity = 0;
                    break;
                }
                case 2: {
                    cout << "Enter new supplier name: ";
                    cin.getline(curr->supplier, MAX_SUPPLIER);
                    break;
                }
                case 3: {
                    cout << "Enter new expiry date (YYYY-MM-DD): ";
                    cin.getline(curr->expiry, MAX_DATE);
                    break;
                }
                default:
                    cout << " Invalid option.\n";
            }
            cout << " Item updated!\n";
            if (curr->quantity < LOW_STOCK_THRESHOLD) {
                cout << " Low stock: " << curr->name << " (Quantity: " << curr->quantity << ")\n";
            }
            return;
        }
        curr = curr->next;
    }
    cout << " Item not found.\n";
}


void deleteItem() {
    int id;
    cout << "Enter Item ID to delete: ";
    cin >> id;

    Item *curr = head, *prev = nullptr;
    while (curr) {
        if (curr->id == id) {
            if (prev) prev->next = curr->next;
            else head = curr->next;
            delete curr;
            cout << " Item deleted!\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << " Item not found.\n";
}


void searchItem() {
    cout << "Search by: 1. ID  2. Name\nChoose: ";
    int choice;
    cin >> choice;
    cin.ignore();
    if (choice == 1) {
        int id;
        cout << "Enter Item ID: ";
        cin >> id;
        for (Item* curr = head; curr; curr = curr->next) {
            if (curr->id == id) {
                cout << " Found: " << curr->name << ", Qty: " << curr->quantity
                     << ", Supplier: " << curr->supplier << ", Expiry: " << curr->expiry << endl;
                return;

            }
        }
    } else if (choice == 2) {
        char name[MAX_NAME];
        cout << "Enter Item Name: ";
        cin.ignore();
        cin.getline(name, MAX_NAME);
        for (Item* curr = head; curr; curr = curr->next) {
            if (strcmp(curr->name, name) == 0) {
                cout << " Found: ID: " << curr->id << ", Qty: " << curr->quantity
                     << ", Supplier: " << curr->supplier << ", Expiry: " << curr->expiry << endl;
                return;
            }
        }
    }
    cout << " Item not found.\n";
}


void lowStockAlert() {
    bool found = false;
    for (Item* curr = head; curr; curr = curr->next) {
        if (curr->quantity < LOW_STOCK_THRESHOLD) {
            cout << " Low stock: " << curr->name << " (Quantity: " << curr->quantity << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << ":> No low stock items.\n";
    }
}


void expiryAlert() {
    char today[MAX_DATE];
    getCurrentDate(today);
    cout << "Items expiring in the next 30 days:\n";
    bool found = false;
    for (Item* curr = head; curr; curr = curr->next) {
        if (isDateWithin(today, curr->expiry, 30)) {
            cout << " " << curr->name << " (ID: " << curr->id << ", Expiry: " << curr->expiry << ")\n";
            found = true;
        }
    }
    if (!found) cout << " No items expiring within 30 days.\n";
}


void saveToFile() {
    ofstream fout("inventory.txt");
    for (Item* curr = head; curr; curr = curr->next) {
        fout << curr->id << '\t' << curr->name << '\t' << curr->quantity << '\t'
             << curr->supplier << '\t' << curr->expiry << '\n';
    }
    fout.close();
}


void loadFromFile() {
    ifstream fin("inventory.txt");
    if (!fin) return;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        Item* newItem = new Item;
        ss >> newItem->id;
        ss.get(); 
        ss.getline(newItem->name, MAX_NAME, '\t');
        ss >> newItem->quantity;
        ss.get(); 
        ss.getline(newItem->supplier, MAX_SUPPLIER, '\t');
        ss.getline(newItem->expiry, MAX_DATE);
        newItem->next = head;
        head = newItem;
    }
    fin.close();
}


void freeMemory() {
    while (head) {
        Item* temp = head;
        head = head->next;
        delete temp;
    }
}


int main() {
    loadFromFile();
    int choice;
    do {
        cout << "\n--- Hospital Smart Inventory Management ---\n";
        cout << "1. Add New Item\n2. View Inventory\n3. Update Item\n4. Delete Item\n5. Search Item\n";
        cout << "6. Low Stock Alert\n7. Expiry Management\n8. Save & Exit\nChoose: ";
        cin >> choice;

        cin.ignore();
        switch (choice) {
            case 1: addItem(); break;
            case 2: viewInventory(); break;
            case 3: updateItem(); break;
            case 4: deleteItem(); break;
            case 5: searchItem(); break;
            case 6: lowStockAlert(); break;
            case 7: expiryAlert(); break;
            case 8: saveToFile(); cout << " Data saved,Exiting...\n"; break;
            default: cout << " Invalid option\n";
            
        }
    } while (choice != 8);
    freeMemory();
    return 0;
}