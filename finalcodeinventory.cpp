#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

// ================= ADMIN CLASS =================
class Admin
{
private:
    string username = "admin";
    string password = "123456";

public:
    bool login()
    {
        string u, p;
        int attempts = 0;

        while (attempts < 3)
        {
            cout << "\n--- Admin Login ---\n";
            cout << "Username: ";
            cin >> u;
            cout << "Password: ";
            cin >> p;

            if (u == username && p == password)
            {
                cout << "Login successful!\n";
                return true;
            }

            attempts++;
            cout << "Incorrect credentials! Attempts left: " << (3 - attempts) << "\n";
        }

        cout << "Login error! Access denied.\n";
        return false;
    }
};

// ================= ABSTRACT BASE CLASS =================
class Product
{
protected:
    int id;
    string name;
    int quantity;
    float price;

public:
    virtual void input() = 0;
    virtual void display() const = 0;
    virtual void save(ofstream &file) = 0;

    virtual int getId() const { return id; }
    virtual int getQuantity() const { return quantity; }
    virtual string getName() const { return name; }
    virtual float getPrice() const { return price; }

    virtual void updateStock(int q) { quantity = q; }

    virtual ~Product() {}
};

// ================= SUPPLIER CLASS =================
class Supplier
{
private:
    string supplierName;
    string contact;

public:
    void inputSupplier()
    {
        cin.ignore();
        cout << "Enter Supplier Name: ";
        getline(cin, supplierName);
        cout << "Enter Contact Info: ";
        getline(cin, contact);
    }

    void displaySupplier() const
    {
        cout << "Supplier: " << supplierName << " | Contact: " << contact << endl;
    }
};

// ================= ITEM CLASS =================
class Item : public Product
{
protected:
    Supplier supplier;

public:
    void input() override
    {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Quantity: ";
        cin >> quantity;
        cout << "Enter Price: ";
        cin >> price;

        cout << "--- Supplier Info ---\n";
        supplier.inputSupplier();
    }

    void display() const override
    {
        cout << "ID: " << id << " | Name: " << name
             << " | Qty: " << quantity << " | Price: " << price << endl;
        supplier.displaySupplier();
    }

    void save(ofstream &file) override
    {
        file << id << endl
             << name << endl
             << quantity << endl
             << price << endl;
    }
};

// ================= DISCOUNTED ITEM =================
class DiscountedItem : public Item
{
private:
    float discount;

public:
    DiscountedItem() : discount(0) {}

    void input() override
    {
        Item::input();
        cout << "Enter Discount (%): ";
        cin >> discount;
    }

    void display() const override
    {
        float finalPrice = price - (price * discount / 100);
        cout << "[Discounted] ";
        Item::display();
        cout << "Final Price: " << finalPrice << endl;
    }
};

// ================= INVENTORY =================
class Inventory
{
private:
    Product **items;
    int capacity;
    int count;

    void resize()
    {
        capacity *= 2;
        Product **newItems = new Product *[capacity];

        for (int i = 0; i < count; i++)
            newItems[i] = items[i];

        delete[] items;
        items = newItems;
    }

public:
    Inventory()
    {
        capacity = 10;
        count = 0;
        items = new Product *[capacity];
    }

    void addItem()
    {
        if (count == capacity)
            resize();

        int type;
        cout << "1. Normal Item\n2. Discounted Item\nChoose: ";
        cin >> type;

        Product *p = (type == 2) ? (Product *)new DiscountedItem() : (Product *)new Item();
        p->input();

        items[count++] = p;

        ofstream file("inventory.txt", ios::app);
        p->save(file);
        file.close();

        cout << "Item Added!\n";
    }

    void displayItems() const
    {
        if (count == 0)
        {
            cout << "No items available\n";
            return;
        }

        for (int i = 0; i < count; i++)
            items[i]->display();
    }

    void searchItem() const
    {
        int id;
        cout << "Enter ID: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (items[i]->getId() == id)
            {
                items[i]->display();
                return;
            }
        }
        cout << "Item not found\n";
    }

    void searchByName() const
    {
        cin.ignore();
        string searchName;
        cout << "Enter Name: ";
        getline(cin, searchName);

        bool found = false;

        for (int i = 0; i < count; i++)
        {
            // if (items[i]->getName().find(searchName) != string::npos)
            if (items[i]->getName() == searchName)
            {
                items[i]->display();
                found = true;
            }
        }

        if (!found)
            cout << "Item not found\n";
    }

    void updateStock()
    {
        int id, qty;
        cout << "Enter ID: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (items[i]->getId() == id)
            {
                cout << "New Quantity: ";
                cin >> qty;
                items[i]->updateStock(qty);
                cout << "Updated!\n";
                return;
            }
        }
        cout << "Item not found\n";
    }

    void deleteItem()
    {
        int id;
        cout << "Enter ID to delete: ";
        cin >> id;

        for (int i = 0; i < count; i++)
        {
            if (items[i]->getId() == id)
            {
                delete items[i];

                for (int j = i; j < count - 1; j++)
                    items[j] = items[j + 1];

                count--;
                cout << "Item deleted!\n";
                return;
            }
        }
        cout << "Item not found\n";
    }

    void trackStock() const
    {
        cout << "\n--- Stock Tracking ---\n";
        for (int i = 0; i < count; i++)
            cout << items[i]->getName() << " -> Qty: " << items[i]->getQuantity() << endl;
    }

    void lowStockAlert() const
    {
        cout << "\n--- Low Stock Alerts (Qty < 5) ---\n";
        bool found = false;

        for (int i = 0; i < count; i++)
        {
            if (items[i]->getQuantity() < 5)
            {
                items[i]->display();
                found = true;
            }
        }

        if (!found)
            cout << "No low stock items\n";
    }

    void sortByPrice()
    {
        for (int i = 0; i < count - 1; i++)
        {
            for (int j = 0; j < count - i - 1; j++)
            {
                if (items[j]->getPrice() > items[j + 1]->getPrice())
                {
                    swap(items[j], items[j + 1]);
                }
            }
        }
        cout << "Sorted by price!\n";
    }

    void sortByQuantity()
    {
        for (int i = 0; i < count - 1; i++)
        {
            for (int j = 0; j < count - i - 1; j++)
            {
                if (items[j]->getQuantity() > items[j + 1]->getQuantity())
                {
                    swap(items[j], items[j + 1]);
                }
            }
        }
        cout << "Sorted by quantity!\n";
    }

    void generateReport() const
    {
        cout << "\n--- Inventory Report ---\n";

        int totalItems = count;
        int totalQty = 0;
        float totalValue = 0;

        for (int i = 0; i < count; i++)
        {
            totalQty += items[i]->getQuantity();
            totalValue += items[i]->getQuantity() * items[i]->getPrice();
        }

        cout << "Total Products: " << totalItems << endl;
        cout << "Total Quantity: " << totalQty << endl;
        cout << "Total Inventory Value: " << totalValue << endl;
    }

    void saveAll()
    {
        ofstream file("inventory.txt");

        for (int i = 0; i < count; i++)
            items[i]->save(file);

        file.close();
        cout << "Data saved!\n";
    }

    ~Inventory()
    {
        for (int i = 0; i < count; i++)
            delete items[i];

        delete[] items;
    }
};

// ================= MAIN =================
int main()
{
    Admin admin;

    if (!admin.login())
    {
        return 0; // stop program if login fails
    }

    Inventory inv;
    int choice;

    do
    {
        cout << "\n===== INVENTORY SYSTEM =====\n";
        cout << "1. Add Item\n2. Display Items\n3. Search Item BY ID\n4. Search Item by Name\n5. Update Stock\n6. Delete Item\n7. Track Stock\n8. Low Stock Alerts\n9. Sort by Price\n10. Sort by Quantity\n11. Generate Report\n12. Save All\n13. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            inv.addItem();
            break;
        case 2:
            inv.displayItems();
            break;
        case 3:
            inv.searchItem();
            break;
        case 4:
            inv.searchByName();
            break;
        case 5:
            inv.updateStock();
            break;
        case 6:
            inv.deleteItem();
            break;
        case 7:
            inv.trackStock();
            break;
        case 8:
            inv.lowStockAlert();
            break;
        case 9:
            inv.sortByPrice();
            break;
        case 10:
            inv.sortByQuantity();
            break;
        case 11:
            inv.generateReport();
            break;
        case 12:
            inv.saveAll();
            break;
        case 13:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 13);

    return 0;
}
