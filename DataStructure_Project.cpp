#include <iostream>
#include <string>
using namespace std;

// Contact Structure
struct Contact_GX {
    string name;
    string phone;
    string email;

    Contact_GX* prev;
    Contact_GX* next;

    Contact_GX(string n, string p, string e) {
        name = n;
        phone = p;
        email = e;

        prev = nullptr;
        next = nullptr;
    }
};

// Doubly Linked List
class ContactList_GX {
private:
    Contact_GX* head;
    Contact_GX* tail;

public:
    ContactList_GX() {
        head = nullptr;
        tail = nullptr;
    }

    // Add Contact in alphabetical order
    void addContact(Contact_GX* contact) {

        if (contact == nullptr) {
            return;
        }

        if (head == nullptr) {
            head = contact;
            tail = contact;
            return;
        }

        if (contact->name < head->name) {
            contact->next = head;
            head->prev = contact;
            head = contact;
            return;
        }

        Contact_GX* current = head;

        while (current->next != nullptr &&
            current->next->name < contact->name) {
            current = current->next;
        }

        contact->next = current->next;
        contact->prev = current;

        if (current->next != nullptr) {
            current->next->prev = contact;
        }
        else {
            tail = contact;
        }

        current->next = contact;
    }

    // Display all contacts
    void displayAll() {

        if (head == nullptr) {
            cout << "Contact List is empty." << endl;
            return;
        }

        Contact_GX* current = head;

        cout << "\n===== All Contacts (A-Z) =====\n";

        while (current != nullptr) {

            cout << "Name: " << current->name << endl;
            cout << "Phone: " << current->phone << endl;
            cout << "Email: " << current->email << endl;

            cout << "----------------------\n";

            current = current->next;
        }
    }

    // Delete Contact from the list
    void deleteContact(Contact_GX* contact) {

        if (contact == nullptr) {
            return;
        }

        if (contact == head) {
            head = contact->next;
        }
        else {
            contact->prev->next = contact->next;
        }

        if (contact == tail) {
            tail = contact->prev;
        }
        else {
            contact->next->prev = contact->prev;
        }

        contact->prev = nullptr;
        contact->next = nullptr;
    }
};

int main() {

    ContactList_GX list;

    Contact_GX* c1 = new Contact_GX("Mohamed", "0101", "m@gmail.com");
    Contact_GX* c2 = new Contact_GX("Ahmed", "0102", "a@gmail.com");
    Contact_GX* c3 = new Contact_GX("Sara", "0103", "s@gmail.com");

    list.addContact(c1);
    list.addContact(c2);
    list.addContact(c3);

    list.displayAll();

    list.deleteContact(c2);
    delete c2;

    cout << "\nAfter Deletion:\n";

    list.displayAll();

    delete c1;
    delete c3;

    return 0;
}