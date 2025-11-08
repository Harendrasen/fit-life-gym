#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

class Person {
protected:
    int id;
    string name;
    int age;
public:
    virtual void inputPerson() {
        cout << "\nEnter ID: "; cin >> id;
        cin.ignore();
        cout << "Enter Name: "; getline(cin, name);
        cout << "Enter Age: "; cin >> age;
        if(age <= 0 || age > 100) throw "Age must be between 1 and 100!";
    }

    virtual void displayPerson() const {
        cout << "ID: " << id << "\nName: " << name << "\nAge: " << age << endl;
    }
};

class Member : public Person {
protected:
    string membershipType;
    double feesPerMonth;
public:
    virtual void inputMember() {
        inputPerson();
        cin.ignore();
        cout << "Enter Membership Type (Basic/Premium): ";
        getline(cin, membershipType);
        cout << "Enter Fees per Month: "; cin >> feesPerMonth;
        if(feesPerMonth <= 0) throw "Fees per month must be positive!";
    }

    virtual void displayMember() const {
        displayPerson();
        cout << "Membership Type: " << membershipType << "\nFees/Month: " << feesPerMonth << " Rs\n";
    }

    virtual void saveToFile(ofstream &file) const {
        file << id << "," << name << "," << age << "," << membershipType << "," << feesPerMonth << "\n";
    }
};

class PremiumMember : public Member {
    double discount;
public:
    void inputPremiumMember() {
        cout << "\n--- Premium Member Details ---\n";
        inputPerson();
        membershipType = "Premium";
        cout << "Enter Fees per Month: "; cin >> feesPerMonth;
        cout << "Enter Discount Percentage: "; cin >> discount;
        if(feesPerMonth <= 0 || discount < 0 || discount > 100) throw "Invalid fee or discount!";
    }

    void displayMember() const override {
        cout << "\n--- Premium Member Info ---\n";
        displayPerson();
        cout << "Membership Type: Premium"
             << "\nBase Fee: " << feesPerMonth
             << "\nDiscount: " << discount << "%"
             << "\nFinal Fee: " << feesPerMonth * (1 - discount/100) << " Rs\n";
    }

    void saveToFile(ofstream &file) const override {
        file << id << "," << name << "," << age << ",Premium," << feesPerMonth << "," << discount << "\n";
    }
};
class Trainer : public Person {
    string specialization;
    double salary;
public:
    void inputTrainer() {
        inputPerson();
        cin.ignore();
        cout << "Enter Specialization (Yoga/Cardio/Weights): "; getline(cin, specialization);
        cout << "Enter Monthly Salary: "; cin >> salary;
        if(salary <= 0) throw "Salary must be greater than 0!";
    }

    void displayTrainer() const {
        displayPerson();
        cout << "Specialization: " << specialization << "\nSalary/Month: " << salary << " Rs\n";
    }

    void saveToFile(ofstream &file) const {
        file << id << "," << name << "," << age << "," << specialization << "," << salary << "\n";
    }
};
void saveMembersToFile(const vector<Member*> &members) {
    ofstream file("members.txt");
    for(auto &m : members) m->saveToFile(file);
    file.close();
    cout << "\n💾 Members saved successfully!\n";
}
void saveTrainersToFile(const vector<Trainer> &trainers) {
    ofstream file("trainers.txt");
    for(auto &t : trainers) t.saveToFile(file);
    file.close();
    cout << "\n💾 Trainers saved successfully!\n";
}
int main() {
    vector<Member*> members;
    vector<Trainer> trainers;
    int choice;

    do {
        cout << "\n===== Fit Life and Health =====";
        cout << "\n1. Add Basic Member\n2. Add Premium Member\n3. Add Trainer\n4. Show Members\n5. Show Trainers\n6. Save to File\n7. Exit\nChoice: ";
        cin >> choice;

        try {
            if(choice == 1) {
                Member* m = new Member();
                m->inputMember();
                members.push_back(m);
            }
            else if(choice == 2) {
                PremiumMember* pm = new PremiumMember();
                pm->inputPremiumMember();
                members.push_back(pm);
            }
            else if(choice == 3) {
                Trainer t;
                t.inputTrainer();
                trainers.push_back(t);
            }
            else if(choice == 4) {
                for(auto &m : members) m->displayMember();
            }
            else if(choice == 5) {
                for(auto &t : trainers) t.displayTrainer();
            }
            else if(choice == 6) {
                saveMembersToFile(members);
                saveTrainersToFile(trainers);
            }
            else if(choice == 7) cout << "\nExiting...\n";
            else cout << "\n❌ Invalid Choice!\n";
        }
        catch(const char* msg) {
            cout << "Exception: " << msg << endl;
        }

    } while(choice != 7);

    for(auto &m : members) delete m;
    return 0;
}
