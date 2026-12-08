#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <map>
#include <limits>
#include <cstdlib>

using namespace std;

// ---------- Input helpers ----------
int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            cout << "\nEnd of input. Exiting.\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}

string readLine(const string &prompt) {
    cout << prompt;
    string input;
    getline(cin, input);
    return input;
}

// ---------- Contact ----------
class Contact {
private:
    string username;
    vector<string> phoneNumbers;
    vector<string> emailAdresses;
public:
    Contact() {}
    explicit Contact(string username) : username(username) {}

    string getUsername() const { return username; }
    const vector<string>& getPhoneNumbers() const { return phoneNumbers; }
    const vector<string>& getEmails() const { return emailAdresses; }

    void addPhoneno(const string &phone);
    void addEmail(const string &email);

    bool hasPhone(const string &phone) const;
    bool hasEmail(const string &email) const;

    bool editPhone(const string &oldPhone, const string &newPhone);
    bool editEmail(const string &oldEmail, const string &newEmail);

    bool deletePhone(const string &phone);
    bool deleteEmail(const string &email);

    friend ofstream& operator<<(ofstream& ofs, const Contact& contact);
    friend ifstream& operator>>(ifstream& ifs, Contact& contact);
    friend ostream& operator<<(ostream& out, const Contact& contact);
};

// ---------- AddressBook ----------
class AddressBook {
private:
    map<string, Contact> contacts;
    bool saveToFile() const;
public:
    AddressBook();

    void addContact();
    void searchByName();
    void searchByPhone();
    void searchByEmail();

    void editByName();
    void editByPhone();
    void editByEmail();

    void deleteByName();
    void deleteByPhone();
    void deleteByEmail();

    void listAllContacts();
    void save();

    ~AddressBook();
};

// ---------- main ----------
int main() {
    AddressBook book;
    int choice;
    do {
        cout << "\n******** ADDRESS BOOK ********\n";
        cout << "1. Add Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. Edit Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. List All Contacts\n";
        cout << "6. Save Address Book\n";
        cout << "7. Exit\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1:
                book.addContact();
                break;
            case 2: {
                int ch = readInt("\n1.Search by Name\n2.Search by Phone\n3.Search by Email\nEnter choice: ");
                if (ch == 1) book.searchByName();
                else if (ch == 2) book.searchByPhone();
                else if (ch == 3) book.searchByEmail();
                else cout << "Invalid Choice\n";
                break;
            }
            case 3: {
                int ch = readInt("\n1.Edit by Name\n2.Edit by Phone\n3.Edit by Email\nEnter choice: ");
                if (ch == 1) book.editByName();
                else if (ch == 2) book.editByPhone();
                else if (ch == 3) book.editByEmail();
                else cout << "Invalid Choice\n";
                break;
            }
            case 4: {
                int ch = readInt("\n1.Delete by Name\n2.Delete by Phone\n3.Delete by Email\nEnter choice: ");
                if (ch == 1) book.deleteByName();
                else if (ch == 2) book.deleteByPhone();
                else if (ch == 3) book.deleteByEmail();
                else cout << "Invalid Choice\n";
                break;
            }
            case 5:
                book.listAllContacts();
                break;
            case 6:
                book.save();
                break;
            case 7:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid Choice\n";
        }
    } while (choice != 7);
    return 0;
}

// ---------- Contact implementation ----------
void Contact::addPhoneno(const string &phone) {
    if (!hasPhone(phone)) phoneNumbers.push_back(phone);
}

void Contact::addEmail(const string &email) {
    if (!hasEmail(email)) emailAdresses.push_back(email);
}

bool Contact::hasPhone(const string &phone) const {
    for (const auto &p : phoneNumbers)
        if (p == phone) return true;
    return false;
}

bool Contact::hasEmail(const string &email) const {
    for (const auto &e : emailAdresses)
        if (e == email) return true;
    return false;
}

bool Contact::editPhone(const string &oldPhone, const string &newPhone) {
    for (auto &p : phoneNumbers) {
        if (p == oldPhone) { p = newPhone; return true; }
    }
    return false;
}

bool Contact::editEmail(const string &oldEmail, const string &newEmail) {
    for (auto &e : emailAdresses) {
        if (e == oldEmail) { e = newEmail; return true; }
    }
    return false;
}

bool Contact::deletePhone(const string &phone) {
    for (auto it = phoneNumbers.begin(); it != phoneNumbers.end(); ++it) {
        if (*it == phone) { phoneNumbers.erase(it); return true; }
    }
    return false;
}

bool Contact::deleteEmail(const string &email) {
    for (auto it = emailAdresses.begin(); it != emailAdresses.end(); ++it) {
        if (*it == email) { emailAdresses.erase(it); return true; }
    }
    return false;
}

ostream& operator<<(ostream& out, const Contact& contact) {
    out << "\nUserName: " << contact.username << '\n';
    out << "PhoneNumbers:\n";
    for (const auto &p : contact.phoneNumbers) out << p << '\n';
    out << "EmailAdresses:\n";
    for (const auto &e : contact.emailAdresses) out << e << '\n';
    return out;
}

ofstream& operator<<(ofstream& ofs, const Contact& contact) {
    ofs << contact.username << '\n';
    ofs << contact.phoneNumbers.size() << '\n';
    for (const auto &p : contact.phoneNumbers) ofs << p << '\n';
    ofs << contact.emailAdresses.size() << '\n';
    for (const auto &e : contact.emailAdresses) ofs << e << '\n';
    return ofs;
}

ifstream& operator>>(ifstream& ifs, Contact& contact) {
    string uname;
    if (!(ifs >> uname)) return ifs;            // no more data
    contact.username = uname;

    int phoneCount;
    if (!(ifs >> phoneCount)) { ifs.setstate(ios::failbit); return ifs; }
    contact.phoneNumbers.clear();
    for (int i = 0; i < phoneCount; ++i) {
        string phone;
        if (!(ifs >> phone)) { ifs.setstate(ios::failbit); return ifs; }
        contact.phoneNumbers.push_back(phone);
    }

    int emailCount;
    if (!(ifs >> emailCount)) { ifs.setstate(ios::failbit); return ifs; }
    contact.emailAdresses.clear();
    for (int i = 0; i < emailCount; ++i) {
        string email;
        if (!(ifs >> email)) { ifs.setstate(ios::failbit); return ifs; }
        contact.emailAdresses.push_back(email);
    }
    return ifs;
}

// ---------- AddressBook implementation ----------
AddressBook::AddressBook() {
    ifstream infile("AddressBook.data");
    if (!infile) {
        cout << "No previous AddressBook data found.\n";
        return;
    }
    Contact contact;
    while (infile >> contact) {
        contacts[contact.getUsername()] = contact;
    }
    infile.close();
}

bool AddressBook::saveToFile() const {
    ofstream outfile("AddressBook.data");
    if (!outfile) return false;
    for (const auto &p : contacts) outfile << p.second;
    outfile.close();
    return true;
}

void AddressBook::save() {
    if (saveToFile()) cout << "Data Saved\n";
    else cout << "Error: could not save data.\n";
}

AddressBook::~AddressBook() {
    if (!saveToFile())
        cerr << "Warning: could not auto-save address book on exit.\n";
}

void AddressBook::addContact() {
    string username = readLine("Enter user name: ");
    if (username.empty()) { cout << "Username cannot be empty.\n"; return; }
    if (contacts.find(username) != contacts.end()) {
        cout << "A contact with this username already exists.\n";
        return;
    }
    Contact person(username);

    int count = readInt("How many Phone nos ? : ");
    for (int i = 0; i < count; ++i) {
        string phone = readLine("Enter phoneno " + to_string(i + 1) + ": ");
        if (!phone.empty()) person.addPhoneno(phone);
    }
    count = readInt("How many Emails ? : ");
    for (int i = 0; i < count; ++i) {
        string email = readLine("Enter Email " + to_string(i + 1) + ": ");
        if (!email.empty()) person.addEmail(email);
    }
    contacts[username] = person;
    cout << "Contact Added Successfully\n";
}

void AddressBook::searchByName() {
    string username = readLine("Enter the username: ");
    auto itr = contacts.find(username);
    if (itr != contacts.end()) cout << itr->second;
    else cout << "Contact Not Found\n";
}

void AddressBook::searchByPhone() {
    string phoneno = readLine("Enter the phoneno: ");
    for (const auto &p : contacts) {
        if (p.second.hasPhone(phoneno)) { cout << p.second; return; }
    }
    cout << "Contact Not Found\n";
}

void AddressBook::searchByEmail() {
    string email = readLine("Enter the Email: ");
    for (const auto &p : contacts) {
        if (p.second.hasEmail(email)) { cout << p.second; return; }
    }
    cout << "Contact Not Found\n";
}

void AddressBook::editByName() {
    string username = readLine("Enter the Username: ");
    auto itr = contacts.find(username);
    if (itr == contacts.end()) { cout << "Contact Not Found\n"; return; }
    Contact &c = itr->second;

    int ch = readInt("What to edit? 1.Phone 2.Email 3.Both: ");
    if (ch == 1 || ch == 3) {
        string oldPhone = readLine("Enter the old phone no: ");
        string newPhone = readLine("Enter the new phone no: ");
        if (c.editPhone(oldPhone, newPhone)) cout << "Phone updated\n";
        else cout << "Old phone no was not found\n";
    }
    if (ch == 2 || ch == 3) {
        string oldEmail = readLine("Enter the old email: ");
        string newEmail = readLine("Enter the new email: ");
        if (c.editEmail(oldEmail, newEmail)) cout << "Email updated\n";
        else cout << "Old email was not found\n";
    }
    if (ch != 1 && ch != 2 && ch != 3) cout << "Invalid choice\n";
}

void AddressBook::editByPhone() {
    string phoneno = readLine("Enter the phoneno: ");
    for (auto &p : contacts) {
        if (p.second.hasPhone(phoneno)) {
            Contact &c = p.second;
            int ch = readInt("What to edit? 1.Phone 2.Email 3.Both: ");
            if (ch == 1 || ch == 3) {
                string newPhone = readLine("Enter the new phone no: ");
                if (c.editPhone(phoneno, newPhone)) cout << "Phone updated\n";
                else cout << "Old phone no was not found\n";
            }
            if (ch == 2 || ch == 3) {
                string oldEmail = readLine("Enter the old email: ");
                string newEmail = readLine("Enter the new email: ");
                if (c.editEmail(oldEmail, newEmail)) cout << "Email updated\n";
                else cout << "Old email was not found\n";
            }
            if (ch != 1 && ch != 2 && ch != 3) cout << "Invalid choice\n";
            return;
        }
    }
    cout << "Contact Not Found\n";
}

void AddressBook::editByEmail() {
    string email = readLine("Enter the email: ");
    for (auto &p : contacts) {
        if (p.second.hasEmail(email)) {
            Contact &c = p.second;
            int ch = readInt("What to edit? 1.Phone 2.Email 3.Both: ");
            if (ch == 1 || ch == 3) {
                string oldPhone = readLine("Enter the old phone no: ");
                string newPhone = readLine("Enter the new phone no: ");
                if (c.editPhone(oldPhone, newPhone)) cout << "Phone updated\n";
                else cout << "Old phone no was not found\n";
            }
            if (ch == 2 || ch == 3) {
                string newEmail = readLine("Enter the new email: ");
                if (c.editEmail(email, newEmail)) cout << "Email updated\n";
                else cout << "Old email was not found\n";
            }
            if (ch != 1 && ch != 2 && ch != 3) cout << "Invalid choice\n";
            return;
        }
    }
    cout << "Contact Not Found\n";
}

void AddressBook::deleteByName() {
    string username = readLine("Enter the Username: ");
    if (contacts.erase(username)) cout << "Contact Deleted\n";
    else cout << "Contact Not Found\n";
}

void AddressBook::deleteByPhone() {
    string phoneno = readLine("Enter the phoneno: ");
    for (auto itr = contacts.begin(); itr != contacts.end(); ++itr) {
        if (itr->second.hasPhone(phoneno)) {
            contacts.erase(itr);
            cout << "Contact Deleted\n";
            return;
        }
    }
    cout << "Contact Not Found\n";
}

void AddressBook::deleteByEmail() {
    string email = readLine("Enter the email: ");
    for (auto itr = contacts.begin(); itr != contacts.end(); ++itr) {
        if (itr->second.hasEmail(email)) {
            contacts.erase(itr);
            cout << "Contact Deleted\n";
            return;
        }
    }
    cout << "Contact Not Found\n";
}

void AddressBook::listAllContacts() {
    if (contacts.empty()) { cout << "No contacts to display.\n"; return; }
    for (const auto &p : contacts) {
        cout << p.second;
        cout << "----------------------------\n";
    }
}