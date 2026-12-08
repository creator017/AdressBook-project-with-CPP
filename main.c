#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<map>
#include<limits>

using namespace std;

string getLineInput()
{
    string input;

    // Remove the leftover newline from previous cin >>
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Read the entire line including spaces
    getline(cin, input);

    return input;
}

class Contact 
{
    private:
        
        string username;
        vector<string> phoneNumbers;
        vector<string> emailAdresses;
    public:
        Contact(){}
        Contact(string username);
        string getUsername()const
        {
            return username;
        }
        vector<string> getPhoneNumbers()const
        {
            return phoneNumbers;
        }
        vector<string> getEmails()const
        {
            return emailAdresses;
        }
        void addPhoneno(string phone);
        void addEmail(string email);
        //void display();

        bool hasPhone(string phone);
        bool hasEmail(string email);
        
        void editPhone(string oldPhone, string newPhone);
        void editEmail(string oldEmail,string newEmail);

        void deletePhone(string phone);
        void deleteEmail(string email);

        //file operations 
        friend ofstream & operator<<(ofstream &ofs,Contact & contact);
        friend ifstream & operator>>(ifstream& ifs, Contact & contact);
        friend ostream & operator<<(ostream &out,Contact & contact);

        
};


class AddressBook
{
    private:
        // username->contact object
        map<string,Contact> contacts;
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
// ------------------------------------
// start of MAIN() 
// ------------------------------------
int main()
{
    AddressBook book;

    int choice;

    do
    {
        cout<<"\n******** ADDRESS BOOK ********\n";

        cout<<"1. Add Contact\n";
        cout<<"2. Search Contact\n";
        cout<<"3. Edit Contact\n";
        cout<<"4. Delete Contact\n";
        cout<<"5. List All Contacts\n";
        cout<<"6. Save Address Book\n";
        cout<<"7. Exit\n";

        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                book.addContact();
                break;

            case 2:
            {
                int ch;

                cout<<"\n1.Search by Name";
                cout<<"\n2.Search by Phone";
                cout<<"\n3.Search by Email";
                cout<<"\nEnter choice: ";
                cin>>ch;

                if(ch==1)
                    book.searchByName();

                else if(ch==2)
                    book.searchByPhone();

                else if(ch==3)
                    book.searchByEmail();

                break;
            }

            case 3:
            {
                int ch;

                cout<<"\n1.Edit by Name";
                cout<<"\n2.Edit by Phone";
                cout<<"\n3.Edit by Email";
                cout<<"\nEnter choice: ";
                cin>>ch;

                if(ch==1)
                    book.editByName();

                else if(ch==2)
                    book.editByPhone();

                else if(ch==3)
                    book.editByEmail();

                break;
            }

            case 4:
            {
                int ch;

                cout<<"\n1.Delete by Name";
                cout<<"\n2.Delete by Phone";
                cout<<"\n3.Delete by Email";
                cout<<"\nEnter choice: ";
                cin>>ch;

                if(ch==1)
                    book.deleteByName();

                else if(ch==2)
                    book.deleteByPhone();

                else if(ch==3)
                    book.deleteByEmail();

                break;
            }

            case 5:
                book.listAllContacts();
                break;

            case 6:
                book.save();
                break;

            case 7:
                cout<<"Exiting...\n";
                break;

            default:
                cout<<"Invalid Choice\n";
        }

    }while(choice != 7);

    return 0;
}
Contact::Contact(string username)
{
    this->username=username;
}
void Contact::addPhoneno(string phone)
{
    phoneNumbers.push_back(phone);
}
void Contact::addEmail(string email)
{
    emailAdresses.push_back(email);
}
bool Contact::hasPhone(string phone)
{
    for(int i= 0;i<phoneNumbers.size();i++)
    {
        if(phoneNumbers[i]==phone)
            return true;
        
    }
    return false;
}
bool Contact::hasEmail(string email)
{
    for(int i=0;i<emailAdresses.size();i++)
    {
        if(emailAdresses[i]==email)
            return true;
    }
    return false;
}
void Contact::editPhone(string oldPhone, string newPhone)
{
    for(int i=0;i<phoneNumbers.size();i++)
    {
        if(phoneNumbers[i]==oldPhone)
        {
            phoneNumbers[i]=newPhone;

            cout<<"phoneNo updated\n";
            return ;
        }
    }
    cout<<"Old phone no was not found\n";
}
        
void Contact::editEmail(string oldEmail,string newEmail)
{
    for(int i=0;i<emailAdresses.size();i++)
    {
        if(emailAdresses[i]==oldEmail)
        {
            emailAdresses[i]=newEmail;

            cout<<"email updated\n";
            return ;
        }
    }
    cout<<"Old email was not found\n";
}

void Contact::deletePhone(string phone)
{
    for(int i=0;i<phoneNumbers.size();i++)
    {
        if(phoneNumbers[i]==phone)
        {
            // because erase expects an iterator not the index it 
            //moves the iterator by i positions
            phoneNumbers.erase(phoneNumbers.begin()+i);

            cout<<"Phone no deleted \n";

            return ;
        }
    }
    cout<<"Phone no Not Found\n";
}
        
void Contact::deleteEmail(string email)
{
    for(int i=0;i<emailAdresses.size();i++)
    {
        if(emailAdresses[i]==email)
        {
            emailAdresses.erase(emailAdresses.begin()+i);

            cout<<"Email Deleted \n";
            return ;
        }
    }
    cout<<"Email not Found\n";
}
ostream& operator<<(ostream& out,Contact & contact)
{
    out<<"\nUserName:"<<contact.username<<'\n';
    out<<"PhoneNumbers:\n";
    for(int i=0;i<contact.phoneNumbers.size();i++)
    {
        out<<contact.phoneNumbers[i]<<'\n';
    }
    out<<"EmailAdresses:\n";
    for(int i=0;i<contact.emailAdresses.size();i++)
    {
        out<<contact.emailAdresses[i]<<'\n';
    }
    return out;
}
ofstream& operator<<(ofstream&ofs,Contact&contact)
{
    ofs<<contact.username<<'\n';
    //save count of phonenos
    ofs<<contact.phoneNumbers.size()<<'\n';
    for(int i=0;i<contact.phoneNumbers.size();i++)
    {
        ofs<<contact.phoneNumbers[i]<<'\n';
    }
    //save count of emails
    ofs<<contact.emailAdresses.size()<<'\n';
    for(int i=0;i<contact.emailAdresses.size();i++)
    {
        ofs<<contact.emailAdresses[i]<<'\n';
    }
    return ofs;
}
ifstream& operator>>(ifstream& ifs,Contact&contact)
{   
    //vairables to store the count of each vector<string> 
    int phoneCount;
    int emailCount;
    if(!(ifs >> contact.username))
    {
        return ifs;
    }
    ifs>>phoneCount;
    contact.phoneNumbers.clear();

    for(int i=0;i<phoneCount;i++)
    {   // taking each phone no and then adding it to the  vector<string>phonenumbers
        string phone;
        ifs>>phone;
        contact.phoneNumbers.push_back(phone);
    }
    ifs>>emailCount;
    //clean the preexisting data or garbage value inside the vector<string> emailAdresses
    contact.emailAdresses.clear();
    for(int i=0;i<emailCount;i++)
    {
        string email;
        ifs>>email;
        contact.emailAdresses.push_back(email);
    }
    return ifs;
}

AddressBook::AddressBook()
{
    Contact contact;

    ifstream infile;
    infile.open("AddressBook.data");

    if(!infile)
    {
        cout<<"Not previous Addressbook data found";
    }

    while(infile>>contact)
    {
        contacts.insert({contact.getUsername(),contact});
    }
    infile.close();
}
void AddressBook::addContact()
{
    string username;
    string phone;
    string email;
    cout<<"Enter user name: ";
    username = getLineInput();
    Contact person(username);

    int count;
    cout<<"How many Phone nos ? :";
    cin>>count;

    for(int i=0;i<count;i++)
    {
        cout<<"Enter phoneno:"<<i+1<<" :";
        cin>>phone;
        person.addPhoneno(phone);
    }
    cout<<"How many Emails ? :";
    cin>>count;
    for(int i=0;i<count;i++)
    {
        cout<<"Enter Email :"<<i+1<<" :";
        cin>>email;
        person.addEmail(email);
    }
    contacts.insert({username,person});
    cout<<"Contact Added Successuflly \n";
}
void AddressBook::searchByName()
{
    string username;

    cout<<"Enter the username :";
    username = getLineInput();
    auto itr = contacts.find(username);
    if(itr!=contacts.end())
    {
        cout<<itr->second;
    }
    else 
        cout<<"Contact Not Found :\n";
}
void AddressBook::searchByPhone()
{
    string phoneno;
    cout<<"Enter the phoneno :";
    cin>>phoneno;

    for(auto itr=contacts.begin();itr!=contacts.end();itr++)
    {
        if(itr->second.hasPhone(phoneno))
        {
            cout<<itr->second;
            return ;
        }
    }
    cout<<"Contact Not Found \n";
}
void AddressBook::searchByEmail()
{
    string email;

    cout<<"Enter the Email :";
    cin>>email;

    for(auto itr=contacts.begin();itr!=contacts.end();itr++)
    {
        if(itr->second.hasEmail(email))
        {
            cout<<itr->second;
            return;
        }
    }
    cout<<" Contact Not Found \n";
}
void AddressBook::editByName()
{
    string username;
    cout<<"Enter the Username: ";
    username = getLineInput();
    auto itr=contacts.find(username);

    if(itr==contacts.end())
    {
        cout<<"Contact Not Found :\n";
        return ;
    }
    string oldphone,newphone;

    cout<<"Enter the old phone no:";
    cin>>oldphone;
    cout<<"Enter the new phone no:";
    cin>>newphone;
    itr->second.editPhone(oldphone,newphone);
    cout<<"Phone no edited \n";
    string oldemail,newemail;

    cout<<"Enter the old email:";
    cin>>oldemail;
    cout<<"Enter the new email:";
    cin>>newemail;
    itr->second.editEmail(oldemail,newemail);
    cout<<"Email adress edited \n";


}
void AddressBook::editByPhone()
{
    string phoneno;
    cout<<"Enter the phoneno: ";
    cin>>phoneno;
    
    for(auto itr=contacts.begin();itr!=contacts.end();itr++)
    {
        if(itr->second.hasPhone(phoneno))
        {
            string newphone;

    
            cout<<"Enter the new phone no:";
            cin>>newphone;
            itr->second.editPhone(phoneno,newphone);
            cout<<"Phone no edited \n";
            string oldemail,newemail;

            cout<<"Enter the old email:";
            cin>>oldemail;
            cout<<"Enter the new email:";
            cin>>newemail;
            itr->second.editEmail(oldemail,newemail);
            cout<<"Email adress edited \n";
            return ;
        }
        
    }
    cout<<"Contact Not Found\n";
}
void AddressBook::editByEmail()
{
    string email;
    cout<<"Enter the email: ";
    cin>>email;
    
    for(auto itr=contacts.begin();itr!=contacts.end();itr++)
    {
        if(itr->second.hasEmail(email))
        {
            string oldphone,newphone;

            cout<<"Enter the old phone no:";
            cin>>oldphone;
            cout<<"Enter the new phone no:";
            cin>>newphone;
            itr->second.editPhone(oldphone,newphone);
            cout<<"Phone no edited \n"; 
            
            string newemail;

            cout<<"Enter the new email:";
            cin>>newemail;
            itr->second.editEmail(email,newemail);
            cout<<"Email adress edited \n";
            return ;
        }
        
    }
    cout<<"Contact Not Found\n";
}

void AddressBook::deleteByName()
{
    string username;
    cout<<"Enter the Username: ";
    username = getLineInput();
    auto itr=contacts.find(username);

    if(itr==contacts.end())
    {
        cout<<"Contact Not Found :\n";
        return ;
    }
    contacts.erase(itr);
    cout<<"Contact Deleted\n";
    
}
void AddressBook::deleteByPhone()
{
    string phoneno;
    cout<<"Enter the phoneno: ";
    cin>>phoneno;
    
    for(auto itr=contacts.begin();itr!=contacts.end();itr++)
    {
        if(itr->second.hasPhone(phoneno))
        {
            contacts.erase(itr);
            cout<<"Contact Deleted\n";
            return ;

        }
        
    }
    cout<<"Contact Not Found\n";
}
void AddressBook::deleteByEmail()
{
    string email;
    cout<<"Enter the email: ";
    cin>>email;
    
    for(auto itr=contacts.begin();itr!=contacts.end();itr++)
    {
        if(itr->second.hasEmail(email))
        {
            contacts.erase(itr);
            cout<<"Contact Deleted\n";
            return;

        }
        
    }
    cout<<"Contact Not Found\n";
}
void AddressBook::listAllContacts()
{
    auto itr = contacts.begin();
    for(itr;itr!=contacts.end();itr++)
    {
        cout<<itr->second;
        cout<<"----------------------------\n";
    }
}
void AddressBook::save()
{
    ofstream outfile("AddressBook.data");
    auto itr = contacts.begin();
    for(itr;itr!=contacts.end();itr++)
    {
        outfile<<itr->second;
        
    }
    outfile.close();
    cout<<"Data Saved \n";
}
AddressBook::~AddressBook()
{
    save();
}


