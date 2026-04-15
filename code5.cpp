#include <iostream>
#include <vector>
#include <fstream>
#include <cstdio>
#include <stdexcept>
#include <string> 

using namespace std;

     
class FoodItem {
public:
    int id;
    string name;
    double price;

    FoodItem(int i, string n, double p) {
        id = i;
        name = n;
        price = p;
    }
};

class Restaurant {
public:
    string name;
    vector<FoodItem> menu;

    Restaurant(string n) { name = n; }

    void loadMenu() {
        menu.clear();
        ifstream file(name + "_menu.txt");

        int id;
        string fname;
        double price;

        while (file >> id >> fname >> price)
            menu.push_back(FoodItem(id, fname, price));
    }

    void saveMenu() {
        ofstream file(name + "_menu.txt");
        for (auto &i : menu)
            file << i.id << " " << i.name << " " << i.price << endl;
    }
 mm,,
    void addFood(int id, string fname, double price) {
        loadMenu();
        menu.push_back(FoodItem(id, fname, price));
        saveMenu();
        cout << "Item added successfully!\n";
    }

    void editFood(int id) {
        loadMenu();

        for (auto &i : menu) {
            if (i.id == id) {
                cout << "New Name: ";
                cin >> i.name;
                cout << "New Price: ₹";
                cin >> i.price;

                saveMenu();
                cout << "Item updated!\n";
                return;
            }
        }

        cout << "Item not found!\n";
    }

    void deleteFood(int id) {
        loadMenu();

        for (int i = 0; i < menu.size(); i++) {
            if (menu[i].id == id) {
                menu.erase(menu.begin() + i);
                saveMenu();
                cout << "Item deleted!\n";
                return;
            }
        }

        cout << "Item not found!\n";
    }

    void showMenu() {
        loadMenu();
        cout << "\n--- " << name << " MENU ---\n";

        if (menu.empty()) {
            cout << "No items available\n";
            return;
        }

        for (auto &i : menu)
            cout << i.id << ". " << i.name << " - ₹" << i.price << endl;
    }

    FoodItem getFood(int id) {
        for (auto &i : menu)
            if (i.id == id)
                return i;

        throw runtime_error("Invalid Food ID");
    }
};

class CartItem {
public:
    FoodItem item;
    int qty;

    CartItem(FoodItem i, int q) : item(i), qty(q) {}
};

class Cart {
    vector<CartItem> items;

public:
    void addItem(FoodItem item, int q) {
        items.push_back(CartItem(item, q));
        cout << item.name << " (x" << q << ") added to cart!\n";
    }

    double total() {
        double sum = 0;
        for (auto &i : items)
            sum += i.item.price * i.qty;
        return sum;
    }

    void show() {
        cout << "\n--- YOUR CART ---\n";
        if (items.empty()) {
            cout << "Cart is empty\n";
            return;
        }

        for (auto &i : items)
            cout << i.item.name << " x" << i.qty
                 << " = ₹" << i.item.price * i.qty << endl;

        cout << "Total: ₹" << total() << endl;
    }

    void clear() { items.clear(); }
};

class Order {
    static int counter;

public:
    int id;
    string user, rest;
    double amt;
    string status;

    static void initCounter() {
        ifstream f("orders.txt");
        int maxId = 1000;
        int i;
        string u, r, s;
        double a;

        while (f >> i >> u >> r >> a >> s) {
            if (i > maxId) maxId = i;
        }
        counter = maxId;
    }

    Order(string u, string r, double a) {
        id = ++counter;
        user = u;
        rest = r;
        amt = a;
        status = "Placed";
    }

    void save() {
        ofstream f("orders.txt", ios::app);
        f << id << " " << user << " " << rest
          << " " << amt << " " << status << endl;
    }

    static void show() {
        ifstream f("orders.txt");
        string line;

        cout << "\n--- ALL ORDERS ---\n";
        while (getline(f, line))
            cout << line << endl;
    }

    static void update(int id, string st) {
        ifstream f("orders.txt");
        ofstream t("temp.txt");

        int i;
        string u, r, s;
        double a;
        bool found = false;

        while (f >> i >> u >> r >> a >> s) {
            if (i == id) {
                s = st;
                found = true;
            }
            t << i << " " << u << " " << r
              << " " << a << " " << s << endl;
        }

        f.close();
        t.close();
        remove("orders.txt");
        rename("temp.txt", "orders.txt");

        if (found) cout << "Order updated!\n";
        else cout << "Order ID not found.\n";
    }

    static void deleteDelivered() {
        ifstream f("orders.txt");
        ofstream t("temp.txt");

        int i;
        string u, r, s;
        double a;

        while (f >> i >> u >> r >> a >> s) {
            if (s != "Delivered")
                t << i << " " << u << " " << r
                  << " " << a << " " << s << endl;
        }

        f.close();
        t.close();
        remove("orders.txt");
        rename("temp.txt", "orders.txt");

        cout << "Delivered orders removed!\n";
    }

    static void track(string user) {
        ifstream f("orders.txt");

        int i;
        string u, r, s;
        double a;
        bool found = false;

        cout << "\n--- YOUR ORDERS ---\n";

        while (f >> i >> u >> r >> a >> s) {
            if (u == user) {
                cout << "ID: " << i << " | Rest: " << r << " | ₹" << a << " | Status: " << s << endl;
                found = true;
            }
        }
        if (!found) cout << "No orders found.\n";
    }
};

int Order::counter = 1000;

class Auth {
public:
    static void registerUser() {
        string role, u, p;
        
        cout << "Role (customer/agent/admin/restaurant): ";
        cin >> role;
        
        cout << "Username: ";
        cin >> u;

        ifstream check("users.txt");
        string cu, cp, cr;

        while (check >> cu >> cp >> cr) {
            if (cu == u) {
                cout << "User already exists!\n";
                return;
            }
        }

        cout << "Password: ";
        cin >> p;

        ofstream f("users.txt", ios::app);
        f << u << " " << p << " " << role << endl;

        if (role == "restaurant") {
            ofstream rf("restaurants.txt", ios::app);
            rf << u << endl;
        }

        cout << "Successfully registered! You can now log in.\n";
    }

    static string login(string &user) {
        string u, p;
        cout << "\n--- LOGIN ---\n";
        cout << "Username: ";
        cin >> u;
        cout << "Password: ";
        cin >> p;

        ifstream f("users.txt");
        string fu, fp, fr;

        while (f >> fu >> fp >> fr) {
            if (fu == u && fp == p) {
                user = fu;
                return fr;
            }
        }

        return "none";
    }
};

int main() {
    Order::initCounter(); 

    string user;
    string role = "none";

    while (role == "none") {
        cout << "\n--- WELCOME ---\n1 Login\n2 Register\n3 Exit\nChoice: ";
        int ch;
        cin >> ch;

        if (ch == 1) {
            role = Auth::login(user);
            if (role == "none") {
                cout << "Invalid credentials!\n";
            }
        } else if (ch == 2) {
            Auth::registerUser();
        } else {
            return 0;
        }
    }

    cout << "\nLogged in as " << user << " (" << role << ")\n";

    if (role == "customer") {
        Cart cart;
        ifstream rf("restaurants.txt");
        vector<string> restList;
        string rname;

        while (rf >> rname)
            restList.push_back(rname);

        if (restList.empty()) {
            cout << "No restaurants available right now.\n";
            return 0;
        }

        cout << "\n--- RESTAURANTS ---\n";
        for (int i = 0; i < restList.size(); i++)
            cout << i + 1 << ". " << restList[i] << endl;

        cout << "Select a restaurant by number: ";
        int r;
        cin >> r;

        if (r < 1 || r > restList.size()) {
            cout << "Invalid choice.\n";
            return 0;
        }

        Restaurant selected(restList[r - 1]);

        while (true) {
            cout << "\n1 Menu | 2 Add to Cart | 3 View Cart | 4 Checkout | 5 Track Orders | 6 Exit\nChoice: ";
            int c;
            cin >> c;

            if (c == 1) {
                selected.showMenu();
            }
            else if (c == 2) {
                int id, q;
                cout << "Enter Food ID: ";
                cin >> id;
                cout << "Enter Quantity: ";
                cin >> q;

                try {
                    selected.loadMenu();
                    cart.addItem(selected.getFood(id), q);
                } catch (...) {
                    cout << "Error: Invalid food ID\n";
                }
            }
            else if (c == 3) {
                cart.show();
            }
            else if (c == 4) {
                if (cart.total() == 0) {
                    cout << "Your cart is empty!\n";
                    continue;
                }

                Order o(user, selected.name, cart.total());
                o.save();
                cart.clear();
                cout << "Order Placed Successfully! Your Order ID is " << o.id << "\n";
            }
            else if (c == 5) {
                Order::track(user);
            }
            else break;
        }
    }

    else if (role == "restaurant") {
        Restaurant rest(user);

        while (true) {
            cout << "\n1 Add Food | 2 View Menu | 3 Edit Food | 4 Delete Food | 5 Exit\nChoice: ";
            int c;
            cin >> c;

            if (c == 1) {
                int id; string name; double price;
                cout << "Enter new Food ID: "; cin >> id;
                cout << "Enter Food Name (No spaces): "; cin >> name;
                cout << "Enter Price: ₹"; cin >> price;
                rest.addFood(id, name, price);
            }
            else if (c == 2) {
                rest.showMenu();
            }
            else if (c == 3) {
                int id;
                cout << "Enter Food ID to edit: "; cin >> id;
                rest.editFood(id);
            }
            else if (c == 4) {
                int id;
                cout << "Enter Food ID to delete: "; cin >> id;
                rest.deleteFood(id);
            }
            else break;
        }
    }

    else if (role == "agent") {
        while (true) {
            cout << "\n1 View All Orders | 2 Update Order Status | 3 Clean Up Delivered Orders | 4 Exit\nChoice: ";
            int c;
            cin >> c;

            if (c == 1) {
                Order::show();
            }
            else if (c == 2) {
                int id; string s;
                cout << "Enter Order ID: "; cin >> id;
                cout << "Enter New Status (e.g., Preparing, OutForDelivery, Delivered): "; cin >> s;
                Order::update(id, s);
            }
            else if (c == 3) {
                Order::deleteDelivered();
            }
            else break;
        }
    }

    else if (role == "admin") {
        Order::show();
        cout << "Admin privileges end here for now.\n";
    }

    return 0;
}