#include <iostream>
using namespace std;

struct Product {
    int id;
    string name;
    int price;
    Product* next;
    Product(int i, const string& n, int p) : id(i), name(n), price(p), next(NULL) {}
};
struct Cart {
    string name;
    int price;
    Cart* prev;
    Cart* next;
    Cart(const string& n, int p) : name(n), price(p), prev(NULL), next(NULL) {}
};
struct Circular {
    string name;
    Circular* next;
    Circular(const string& n) : name(n), next(NULL) {}
};
void showProducts(Product* head) {
    cout << "\nAvailable Products (Singly Linked List):\n";
    Product* temp = head;
    while (temp != NULL) {
        cout << " " << temp->id << ". " << temp->name << " - Rs " << temp->price << '\n';
        temp = temp->next;
    }
}
void showCart(Cart* head) {
    cout << "\nCart Items (Doubly Linked List):\n";
    if (!head) {
        cout << "(Cart is empty)\n";
        return;
    }
    int total = 0;
    Cart* temp = head;
    while (temp != NULL) {
        cout << " - " << temp->name << " - Rs " << temp->price << '\n';
        total += temp->price;
        temp = temp->next;
    }
    cout << "-----------------------------\n";
    cout << "Total = Rs " << total << '\n';
}
void addToCart(Cart*& head, const string& name, int price) {
    Cart* newNode = new Cart(name, price);
    if (!head) {
        head = newNode;
        return;
    }
    Cart* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}
void removeFromCart(Cart*& head, const string& name) {
    Cart* temp = head;
    while (temp && temp->name != name)
        temp = temp->next;

    if (!temp) {
        cout << "Item not found in cart!\n";
        return;
    }

    if (temp->prev)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next)
        temp->next->prev = temp->prev;

    delete temp;
    cout << "Removed " << name << " from cart!\n";
}
void circularListDemo() {
    cout << "\nCircular Linked List (Repeating Items):\n";
    string items[] = {"Macaron", "Cookie", "Chocolate"};
    const int n = sizeof(items) / sizeof(items[0]);

    Circular* head = NULL;
    Circular* tail = NULL;

    for (int i = 0; i < n; ++i) {
        Circular* newNode = new Circular(items[i]);
        if (!head)
            head = tail = newNode;
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
if (tail) tail->next = head;

    if (head) {
        Circular* temp = head;
        for (int i = 0; i < 7; ++i) {
            cout << temp->name;
            if (i < 6) cout << " -> ";
            temp = temp->next;
        }
        cout << " (back to start)\n";
    }
    if (head) {
        tail->next = NULL; 
        Circular* cur = head;
        while (cur) {
            Circular* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }
}

int main() {
    Product* head = new Product(1, "Cupcake", 100);
    head->next = new Product(2, "Donut", 120);
    head->next->next = new Product(3, "Ice_Cream", 200);
    head->next->next->next = new Product(4, "Macaron", 150);

    Cart* cart = NULL;
    int choice;

    cout << "Cute Shopping Cart using Linked Lists\n";
    showProducts(head);

    while (true) {
        cout << "\nEnter product number to add to cart (0 to stop): ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 0)
            break;

        Product* temp = head;
        while (temp && temp->id != choice)
            temp = temp->next;

        if (temp) {
            addToCart(cart, temp->name, temp->price);
            cout << "Added " << temp->name << " to cart!\n";
        } else {
            cout << "Invalid choice!\n";
        }
    }

    showCart(cart);

    // Remove option
    char rem;
    cout << "\nDo you want to remove an item? (y/n): ";
    cin >> rem;
    if (rem == 'y' || rem == 'Y') {
        string name;
        cout << "Enter item name to remove (e.g. Donut): ";
        cin >> name;
        removeFromCart(cart, name);
        showCart(cart);
    }

    circularListDemo();

    while (cart) {
        Cart* nxt = cart->next;
        delete cart;
        cart = nxt;
    }

    while (head) {
        Product* nxt = head->next;
        delete head;
        head = nxt;
    }

    cout << "\nProgram finished successfully!\n";
    return 0;
}

