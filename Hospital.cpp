#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Address {
    string city;
    string state;
    int pincode;
};

class Patient;
void displayPatient(const Patient &p);

class Patient {
protected:
    int id;
    string name;
    int age;
    Address addr;
    static int totalPatients;
    const static string hospitalName;

public:
    Patient() {
        id = ++totalPatients;
        name = "";
        age = 0;
        addr.city = "";
        addr.state = "";
        addr.pincode = 0;
        cout << "Patient object created!" << endl;
    }

    Patient(string pname, int page, string city, string state, int pin) {
        id = ++totalPatients;
        name = pname;
        age = page;
        addr.city = city;
        addr.state = state;
        addr.pincode = pin;
    }

    virtual ~Patient() {
        cout << "Patient object with ID " << id << " destroyed!" << endl;
    }

    void input() {
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter City: ";
        cin >> addr.city;
        cout << "Enter State: ";
        cin >> addr.state;
        cout << "Enter Pincode: ";
        cin >> addr.pincode;
    }

    virtual void show() const {
        cout << "ID: " << id << ", Name: " << name << ", Age: " << age << endl;
    }

    void show(bool full) const {
        if (full) {
            cout << "ID: " << id << ", Name: " << name << ", Age: " << age
                 << ", City: " << addr.city
                 << ", State: " << addr.state
                 << ", Pincode: " << addr.pincode << endl;
        } else {
            show();
        }
    }

    static void showTotalPatients() {
        cout << "Total Patients Registered: " << totalPatients << endl;
    }

    static string getHospitalName() {
        return hospitalName;
    }

    virtual void writeToFile(ofstream &file) const {
        file << "ID: " << id << "\n"
             << "Name: " << name << "\n"
             << "Age: " << age << "\n"
             << "City: " << addr.city << "\n"
             << "State: " << addr.state << "\n"
             << "Pincode: " << addr.pincode << "\n";
    }

    friend void displayPatient(const Patient &p);
};

int Patient::totalPatients = 0;
const string Patient::hospitalName = "CityCare Hospital";

void displayPatient(const Patient &p) {
    cout << "[Friend] Patient: " << p.name << " (ID: " << p.id << ")" << endl;
}

class InPatient : public Patient {
private:
    int roomNumber;
    int daysStayed;
    double billAmount;

public:
    InPatient() : Patient(), roomNumber(0), daysStayed(0), billAmount(0.0) {}

    void input() {
        Patient::input();
        cout << "Enter Room Number: ";
        cin >> roomNumber;
        cout << "Enter Days Stayed: ";
        cin >> daysStayed;
        billAmount = daysStayed * 500.0;
    }

    void show() const override {
        Patient::show();
        cout << "Room: " << roomNumber << ", Days: " << daysStayed
             << ", Bill: " << billAmount << endl;
    }

    double getBill() const {
        return billAmount;
    }
};

class DischargedPatient : public InPatient {
private:
    string dischargeDate;
    string reason;
    static int totalDischarged;

public:
    DischargedPatient() : InPatient() {
        dischargeDate = "";
        reason = "";
    }

    void input() {
        InPatient::input();
        cout << "Enter Discharge Date (DD/MM/YYYY): ";
        cin >> dischargeDate;
        cout << "Enter Reason for Discharge: ";
        cin.ignore();
        getline(cin, reason);
        totalDischarged++;
    }

    void show() const override {
        InPatient::show();
        cout << "Discharge Date: " << dischargeDate
             << ", Reason: " << reason << endl;
    }

    static void showTotalDischarged() {
        cout << "Total Patients Discharged: " << totalDischarged << endl;
    }

    void writeToFile(ofstream &file) const override {
        InPatient::writeToFile(file);
        file << "Discharge Date: " << dischargeDate << "\n"
             << "Reason: " << reason << "\n";
    }
};

int DischargedPatient::totalDischarged = 0;

template <typename T>
void showData(const T &data) {
    cout << "Data: " << data << endl;
}

class Hospital {
private:
    Patient **patients;
    int capacity;
    int count;

public:
    Hospital(int cap) {
        capacity = cap;
        count = 0;
        patients = new Patient *[capacity];
        for (int i = 0; i < capacity; i++)
            patients[i] = nullptr;
        cout << "Hospital system initialized with capacity: " << capacity << endl;
    }

    ~Hospital() {
        for (int i = 0; i < count; i++)
            delete patients[i];
        delete[] patients;
        cout << "Hospital system memory released!" << endl;
    }

    void addPatient(bool inpatient = false, bool discharged = false) {
        if (count < capacity) {
            if (discharged) {
                patients[count] = new DischargedPatient();
            } else if (inpatient) {
                patients[count] = new InPatient();
            } else {
                patients[count] = new Patient();
            }
            patients[count]->input();
            count++;
        } else {
            cout << "Hospital full! Cannot add more patients." << endl;
        }
    }

    void showPatients(bool full = false) const {
        cout << "\n--- Patient List (" << Patient::getHospitalName() << ") ---\n";
        for (int i = 0; i < count; i++) {
            patients[i]->show(full);
        }
    }

    void saveToFile() const {
        ofstream file("patients.txt", ios::out);
        if (!file) {
            cout << "Error opening file!" << endl;
            return;
        }

        for (int i = 0; i < count; i++) {
            file << "Patient " << i + 1 << ":\n";
            patients[i]->writeToFile(file);
            file << "\n";
        }

        file.close();
        cout << " Patient data saved to 'patients.txt'\n";
    }
};

int main() {
    int n;
    cout << "Enter Hospital Capacity: ";
    cin >> n;

    Hospital h(n);

    int choice;
    do {
        cout << "\n--- Hospital Management Menu ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Add In-Patient\n";
        cout << "3. Add Discharged Patient\n";
        cout << "4. Show All Patients (Basic)\n";
        cout << "5. Show All Patients (Full)\n";
        cout << "6. Show Total Patients\n";
        cout << "7. Show Total Discharged Patients\n";
        cout << "8. Save Data to File\n";
        cout << "9. Template Demo\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            h.addPatient(false, false);
            break;
        case 2:
            h.addPatient(true, false);
            break;
        case 3:
            h.addPatient(false, true);
            break;
        case 4:
            h.showPatients(false);
            break;
        case 5:
            h.showPatients(true);
            break;
        case 6:
            Patient::showTotalPatients();
            break;
        case 7:
            DischargedPatient::showTotalDischarged();
            break;
        case 8:
            h.saveToFile();
            break;
        case 9:
            showData(123);
            showData(45.67);
            showData("Template Successful");
            break;
        case 10:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 10);

    return 0;
}
