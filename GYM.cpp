#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ===== LOGIN SYSTEM =====
bool login()
{
    string user, pass;

    cout << "\n===== GYM LOGIN SYSTEM =====\n";
    cout << "Enter Username: ";
    cin >> user;

    cout << "Enter Password: ";
    cin >> pass;

    if(user == "admin" && pass == "1234")
    {
        cout << "\nLogin Successful!\n";
        return true;
    }
    else
    {
        cout << "\nInvalid Username or Password!\n";
        return false;
    }
}

// ===== MEMBER CLASS =====
class Member
{
public:
    int id;
    string name;
    int age;
    string plan;
    int fee;
    int duration;
    string status;

    void input()
    {
        cout << "\nEnter Member ID: ";
        cin >> id;

        cout << "Enter Member Name: ";
        cin >> name;

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Membership Plan (Basic/Gold/Premium): ";
        cin >> plan;

        cout << "Enter Duration (Months): ";
        cin >> duration;

        if(plan == "Basic")
            fee = 1000 * duration;
        else if(plan == "Gold")
            fee = 2000 * duration;
        else if(plan == "Premium")
            fee = 3000 * duration;
        else
            fee = 0;

        status = "Active";
    }

    void display()
    {
        cout << "\n--------------------------------";
        cout << "\nMember ID : " << id;
        cout << "\nName      : " << name;
        cout << "\nAge       : " << age;
        cout << "\nPlan      : " << plan;
        cout << "\nDuration  : " << duration << " Months";
        cout << "\nFee       : " << fee;
        cout << "\nStatus    : " << status;
        cout << "\n--------------------------------\n";
    }
};

// ===== ADD MEMBER =====
void addMember()
{
    Member m;

    m.input();

    ofstream file("members.txt", ios::app);

    if(!file)
    {
        cout << "File could not be opened!\n";
        return;
    }

    file << m.id << " "
         << m.name << " "
         << m.age << " "
         << m.plan << " "
         << m.fee << " "
         << m.duration << " "
         << m.status << endl;

    file.close();

    cout << "\nMember Added Successfully!\n";
}

// ===== VIEW MEMBERS =====
void viewMembers()
{
    Member m;
    ifstream file("members.txt");

    if (!file)
    {
        cout << "No member records found!\n";
        return;
    }

    cout << "\n========== MEMBERS LIST ==========\n";

    while (file >> m.id >> m.name >> m.age >> m.plan >> m.fee >> m.duration >> m.status)
    {
        m.display();
    }

    file.close();
}
// ===== SEARCH MEMBER BY ID =====
void searchMember()
{
    int searchId;
    bool found = false;
    Member m;

    cout << "Enter Member ID to Search: ";
    cin >> searchId;

    ifstream file("members.txt");

    while (file >> m.id >> m.name >> m.age >> m.plan >> m.fee >> m.duration >> m.status)
    {
        if (m.id == searchId)
        {
            cout << "\n===== MEMBER FOUND =====\n";
            m.display();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nMember Not Found!\n";
}
// ===== SEARCH MEMBER BY NAME =====
void searchMemberByName()
{
    string searchName;
    bool found = false;
    Member m;

    cout << "Enter Member Name: ";
    cin >> searchName;

    ifstream file("members.txt");

    while (file >> m.id >> m.name >> m.age >> m.plan >> m.fee >> m.duration >> m.status)
    {
        if (m.name == searchName)
        {
            cout << "\n===== MEMBER FOUND =====\n";
            m.display();
            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "\nMember Not Found!\n";
}
// ===== UPDATE MEMBER =====
void updateMember()
{
    int searchId;
    bool found = false;

    cout << "Enter Member ID to Update: ";
    cin >> searchId;

    Member m;
    ifstream file("members.txt");
    ofstream temp("temp.txt");

    while (file >> m.id >> m.name >> m.age >> m.plan >> m.fee >> m.duration >> m.status)
    {
        if (m.id == searchId)
        {
            found = true;

            cout << "\nEnter New Details\n";

            cout << "Enter Name: ";
            cin >> m.name;

            cout << "Enter Age: ";
            cin >> m.age;

            cout << "Enter Plan (Basic/Gold/Premium): ";
            cin >> m.plan;

            cout << "Enter Duration (Months): ";
            cin >> m.duration;

            if(m.plan=="Basic")
                m.fee=1000*m.duration;
            else if(m.plan=="Gold")
                m.fee=2000*m.duration;
            else if(m.plan=="Premium")
                m.fee=3000*m.duration;
        }

        temp << m.id << " "
             << m.name << " "
             << m.age << " "
             << m.plan << " "
             << m.fee << " "
             << m.duration << " "
             << m.status << endl;
    }

    file.close();
    temp.close();

    remove("members.txt");
    rename("temp.txt","members.txt");

    if(found)
        cout<<"\nMember Updated Successfully!\n";
    else
        cout<<"\nMember Not Found!\n";
}
// ===== DELETE MEMBER =====
void deleteMember()
{
    int searchId;
    bool found=false;

    cout<<"Enter Member ID to Delete: ";
    cin>>searchId;

    Member m;
    ifstream file("members.txt");
    ofstream temp("temp.txt");

    while(file>>m.id>>m.name>>m.age>>m.plan>>m.fee>>m.duration>>m.status)
    {
        if(m.id==searchId)
        {
            found=true;
        }
        else
        {
            temp<<m.id<<" "
                <<m.name<<" "
                <<m.age<<" "
                <<m.plan<<" "
                <<m.fee<<" "
                <<m.duration<<" "
                <<m.status<<endl;
        }
    }

    file.close();
    temp.close();

    remove("members.txt");
    rename("temp.txt","members.txt");

    if(found)
        cout<<"\nMember Deleted Successfully!\n";
    else
        cout<<"\nMember Not Found!\n";
}
// ===== CANCEL MEMBERSHIP =====
void cancelMembership()
{
    int searchId;
    bool found=false;

    cout<<"Enter Member ID: ";
    cin>>searchId;

    Member m;
    ifstream file("members.txt");
    ofstream temp("temp.txt");

    while(file>>m.id>>m.name>>m.age>>m.plan>>m.fee>>m.duration>>m.status)
    {
        if(m.id==searchId)
        {
            found=true;
            m.status="Cancelled";
        }

        temp<<m.id<<" "
            <<m.name<<" "
            <<m.age<<" "
            <<m.plan<<" "
            <<m.fee<<" "
            <<m.duration<<" "
            <<m.status<<endl;
    }

    file.close();
    temp.close();

    remove("members.txt");
    rename("temp.txt","members.txt");

    if(found)
        cout<<"\nMembership Cancelled Successfully!\n";
    else
        cout<<"\nMember Not Found!\n";
}
// ===== TOTAL MEMBERS =====
int countMembers()
{
    Member m;
    int count=0;

    ifstream file("members.txt");

    while(file>>m.id>>m.name>>m.age>>m.plan>>m.fee>>m.duration>>m.status)
    {
        count++;
    }

    file.close();

    return count;
}
// ===== PAYMENT CLASS =====
class Payment
{
public:
    int paymentID;
    int memberID;
    string memberName;
    string plan;
    int amount;
    string paymentMethod;
    string paymentStatus;
    string paymentDate;

    void input()
    {
        cout << "\n===== ADD PAYMENT =====\n";

        cout << "Enter Payment ID: ";
        cin >> paymentID;

        cout << "Enter Member ID: ";
        cin >> memberID;

        cout << "Enter Member Name: ";
        cin >> memberName;

        cout << "Enter Membership Plan (Basic/Gold/Premium): ";
        cin >> plan;

        cout << "Enter Amount: ";
        cin >> amount;

        cout << "Enter Payment Method (Cash/UPI/Card): ";
        cin >> paymentMethod;

        cout << "Enter Payment Status (Paid/Pending): ";
        cin >> paymentStatus;

        cout << "Enter Payment Date (DD-MM-YYYY): ";
        cin >> paymentDate;
    }

    void display()
    {
        cout << "\n----------------------------------";
        cout << "\nPayment ID      : " << paymentID;
        cout << "\nMember ID       : " << memberID;
        cout << "\nMember Name     : " << memberName;
        cout << "\nPlan            : " << plan;
        cout << "\nAmount          : Rs. " << amount;
        cout << "\nPayment Method  : " << paymentMethod;
        cout << "\nPayment Status  : " << paymentStatus;
        cout << "\nPayment Date    : " << paymentDate;
        cout << "\n----------------------------------\n";
    }
};
// ===== ADD PAYMENT =====
void addPayment()
{
    Payment p;

    p.input();

    ofstream file("payments.txt", ios::app);

    if(!file)
    {
        cout << "Unable to Open File!\n";
        return;
    }

    file << p.paymentID << " "
         << p.memberID << " "
         << p.memberName << " "
         << p.plan << " "
         << p.amount << " "
         << p.paymentMethod << " "
         << p.paymentStatus << " "
         << p.paymentDate << endl;

    file.close();

    cout << "\nPayment Added Successfully!\n";
}
// ===== VIEW PAYMENTS =====
void viewPayments()
{
    Payment p;

    ifstream file("payments.txt");

    if(!file)
    {
        cout << "No Payment Records Found!\n";
        return;
    }

    cout << "\n========== PAYMENT RECORDS ==========\n";

    while(file >> p.paymentID
               >> p.memberID
               >> p.memberName
               >> p.plan
               >> p.amount
               >> p.paymentMethod
               >> p.paymentStatus
               >> p.paymentDate)
    {
        p.display();
    }

    file.close();
}
// ===== SEARCH PAYMENT =====
void searchPayment()
{
    int searchID;
    bool found = false;
    Payment p;

    cout << "Enter Payment ID to Search: ";
    cin >> searchID;

    ifstream file("payments.txt");

    if(!file)
    {
        cout << "Payment File Not Found!\n";
        return;
    }

    while(file >> p.paymentID
               >> p.memberID
               >> p.memberName
               >> p.plan
               >> p.amount
               >> p.paymentMethod
               >> p.paymentStatus
               >> p.paymentDate)
    {
        if(p.paymentID == searchID)
        {
            cout << "\n===== PAYMENT FOUND =====\n";
            p.display();
            found = true;
            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nPayment Record Not Found!\n";
}
// ===== UPDATE PAYMENT =====
void updatePayment()
{
    int searchID;
    bool found = false;

    cout << "Enter Payment ID to Update: ";
    cin >> searchID;

    Payment p;

    ifstream file("payments.txt");
    ofstream temp("temp.txt");

    while(file >> p.paymentID
               >> p.memberID
               >> p.memberName
               >> p.plan
               >> p.amount
               >> p.paymentMethod
               >> p.paymentStatus
               >> p.paymentDate)
    {
        if(p.paymentID == searchID)
        {
            found = true;

            cout << "\nEnter New Payment Details\n";

            cout << "Member ID: ";
            cin >> p.memberID;

            cout << "Member Name: ";
            cin >> p.memberName;

            cout << "Membership Plan: ";
            cin >> p.plan;

            cout << "Amount: ";
            cin >> p.amount;

            cout << "Payment Method (Cash/UPI/Card): ";
            cin >> p.paymentMethod;

            cout << "Payment Status (Paid/Pending): ";
            cin >> p.paymentStatus;

            cout << "Payment Date (DD-MM-YYYY): ";
            cin >> p.paymentDate;
        }

        temp << p.paymentID << " "
             << p.memberID << " "
             << p.memberName << " "
             << p.plan << " "
             << p.amount << " "
             << p.paymentMethod << " "
             << p.paymentStatus << " "
             << p.paymentDate << endl;
    }

    file.close();
    temp.close();

    remove("payments.txt");
    rename("temp.txt","payments.txt");

    if(found)
        cout << "\nPayment Updated Successfully!\n";
    else
        cout << "\nPayment Record Not Found!\n";
}
// ===== DELETE PAYMENT =====
void deletePayment()
{
    int searchID;
    bool found = false;

    cout << "Enter Payment ID to Delete: ";
    cin >> searchID;

    Payment p;

    ifstream file("payments.txt");
    ofstream temp("temp.txt");

    while(file >> p.paymentID
               >> p.memberID
               >> p.memberName
               >> p.plan
               >> p.amount
               >> p.paymentMethod
               >> p.paymentStatus
               >> p.paymentDate)
    {
        if(p.paymentID == searchID)
        {
            found = true;
        }
        else
        {
            temp << p.paymentID << " "
                 << p.memberID << " "
                 << p.memberName << " "
                 << p.plan << " "
                 << p.amount << " "
                 << p.paymentMethod << " "
                 << p.paymentStatus << " "
                 << p.paymentDate << endl;
        }
    }

    file.close();
    temp.close();

    remove("payments.txt");
    rename("temp.txt","payments.txt");

    if(found)
        cout << "\nPayment Deleted Successfully!\n";
    else
        cout << "\nPayment Record Not Found!\n";
}
// ===== PAYMENT MENU =====
void paymentMenu()
{
    int choice;

    do
    {
        cout << "\n========== PAYMENT MODULE ==========\n";
        cout << "1. Add Payment\n";
        cout << "2. View Payments\n";
        cout << "3. Search Payment\n";
        cout << "4. Update Payment\n";
        cout << "5. Delete Payment\n";
        cout << "6. Back\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addPayment();
                break;

            case 2:
                viewPayments();
                break;

            case 3:
                searchPayment();
                break;

            case 4:
                updatePayment();
                break;

            case 5:
                deletePayment();
                break;

            case 6:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);
}
// ===== MONTHLY REVENUE =====
void monthlyRevenue()
{
    Payment p;
    int total = 0;

    ifstream file("payments.txt");

    if(!file)
    {
        cout << "Payment File Not Found!\n";
        return;
    }

    while(file >> p.paymentID
               >> p.memberID
               >> p.memberName
               >> p.plan
               >> p.amount
               >> p.paymentMethod
               >> p.paymentStatus
               >> p.paymentDate)
    {
        if(p.paymentStatus == "Paid")
        {
            total += p.amount;
        }
    }

    file.close();

    cout << "\n========== MONTHLY REVENUE ==========\n";
    cout << "Total Revenue = Rs. " << total << endl;
}
// ===== FEE CALCULATOR =====
int calculateFee(string plan, int duration)
{
    int fee = 0;

    if(plan == "Basic")
        fee = 1000 * duration;
    else if(plan == "Gold")
        fee = 2000 * duration;
    else if(plan == "Premium")
        fee = 3000 * duration;
    else
        cout << "Invalid Plan!\n";

    return fee;
}
// ===== MAIN FUNCTION =====
int main()
{
    if(!login())
    {
        cout << "Access Denied!\n";
        return 0;
    }

    int choice;

    do
    {
        cout << "\n========== GYM MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Member\n";
        cout << "2. View Members\n";
        cout << "3. Search Member by ID\n";
        cout << "4. Search Member by Name\n";
        cout << "5. Update Member\n";
        cout << "6. Delete Member\n";
        cout << "7. Cancel Membership\n";
        cout << "8. Fee Calculator\n";
        cout << "9. Total Members\n";
        cout << "10. Payment Module\n";
        cout << "11. Monthly Revenue\n";
        cout << "12. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addMember();
                break;

            case 2:
                viewMembers();
                break;

            case 3:
                searchMember();
                break;

            case 4:
                searchMemberByName();
                break;

            case 5:
                updateMember();
                break;

            case 6:
                deleteMember();
                break;

            case 7:
                cancelMembership();
                break;

            case 8:
            {
                string plan;
                int duration;

                cout << "Enter Plan (Basic/Gold/Premium): ";
                cin >> plan;

                cout << "Enter Duration (Months): ";
                cin >> duration;

                cout << "\nTotal Fee = Rs. "
                     << calculateFee(plan, duration)
                     << endl;

                break;
            }

            case 9:
                cout << "\nTotal Members = "
                     << countMembers()
                     << endl;
                break;

            case 10:
                paymentMenu();      
                break;

            case 11:
                monthlyRevenue();   
                break;

            case 12:
                cout << "\nThank You for Using Gym Management System.\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 12);

    return 0;
}