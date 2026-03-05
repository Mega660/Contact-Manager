#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// ================== CONTACT CLASS ==================
class Contact {
public:
    string name;
    string phone;
    string email;
    string address;

    Contact() {}
    Contact(string n, string p, string e, string a)
        : name(n), phone(p), email(e), address(a) {}

    string toFileString() const {
        return name + "," + phone + "," + email + "," + address;
    }

    void display() const {
        cout << "Name: " << name << "\n"
             << "Phone: " << phone << "\n"
             << "Email: " << email << "\n"
             << "Address: " << address << "\n";
    }
};

// ================== FILE FUNCTIONS ==================
void saveContacts(const vector<Contact>& contacts) {
    ofstream file("contacts.txt");
    for (const auto& c : contacts) {
        file << c.toFileString() << endl;
    }
}

void loadContacts(vector<Contact>& contacts) {
    ifstream file("contacts.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);

        string name = line.substr(0, pos1);
        string phone = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string email = line.substr(pos2 + 1, pos3 - pos2 - 1);
        string address = line.substr(pos3 + 1);

        contacts.push_back(Contact(name, phone, email, address));
    }
}

// ================== MAIN ==================
int main() {
    vector<Contact> contacts;
    loadContacts(contacts);

    int choice;
    do {
        cout << "\n=== CONTACT MANAGEMENT SYSTEM ===\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Edit Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Exit\n";
        cout << "Choose option: ";
        cin >> choice;
        cin.ignore(); // clear newline from input buffer

        if (choice == 1) {
            string name, phone, email, address;
            cout << "Enter Name: ";
            getline(cin, name);
            cout << "Enter Phone: ";
            getline(cin, phone);
            cout << "Enter Email: ";
            getline(cin, email);
            cout << "Enter Address: ";
            getline(cin, address);

            contacts.push_back(Contact(name, phone, email, address));
            saveContacts(contacts);
            cout << "Contact added successfully.\n";
        }
        else if (choice == 2) {
            cout << "\n--- All Contacts ---\n";
            for (size_t i = 0; i < contacts.size(); i++) {
                cout << i + 1 << ".\n";
                contacts[i].display();
                cout << "----------------------\n";
            }
        }
        else if (choice == 3) {
            string query;
            cout << "Enter name or phone to search: ";
            getline(cin, query);
            bool found = false;
            for (const auto& c : contacts) {
                if (c.name.find(query) != string::npos || c.phone.find(query) != string::npos) {
                    c.display();
                    cout << "----------------------\n";
                    found = true;
                }
            }
            if (!found) cout << "No contact found.\n";
        }
        else if (choice == 4) {
            string query;
            cout << "Enter name of contact to edit: ";
            getline(cin, query);
            bool found = false;
            for (auto& c : contacts) {
                if (c.name == query) {
                    cout << "Editing Contact: " << c.name << "\n";
                    cout << "Enter new Phone: ";
                    getline(cin, c.phone);
                    cout << "Enter new Email: ";
                    getline(cin, c.email);
                    cout << "Enter new Address: ";
                    getline(cin, c.address);
                    saveContacts(contacts);
                    cout << "Contact updated successfully.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Contact not found.\n";
        }
        else if (choice == 5) {
            string query;
            cout << "Enter name of contact to delete: ";
            getline(cin, query);
            bool found = false;
            for (auto it = contacts.begin(); it != contacts.end(); ++it) {
                if (it->name == query) {
                    contacts.erase(it);
                    saveContacts(contacts);
                    cout << "Contact deleted successfully.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Contact not found.\n";
        }
        else if (choice != 6) {
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    cout << "Exiting Contact Management System...\n";
    return 0;
}