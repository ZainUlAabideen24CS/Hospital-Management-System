#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <algorithm>
#include <fstream>
#include <regex>

using namespace std;

class Person {
protected:
    string name;
    string gender;
    int age;
public:
    Person(string n = "", int a = 0, string g = "") : name(n), age(a), gender(g) {}
    virtual void display() const = 0;
    virtual int getID() const = 0;
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
};

bool isValidName(const string &str) {
    for (char c : str)
        if (!isalpha(c) && !isspace(c)) return false;
    return !str.empty();
}

bool isValidGender(const string &gender) {
    string g = gender;
    transform(g.begin(), g.end(), g.begin(), ::tolower);
    return g == "male" || g == "female" || g == "other";
}

bool isValidAge(int age) {
    return age > 0 && age <= 120;
}

bool isValidDate(const string &date) {
    regex dateRegex(R"(\b(0[1-9]|[12][0-9]|3[01])[- /.](0[1-9]|1[012])[- /.](\d{4})\b)");
    return regex_match(date, dateRegex);
}

class Patient : public Person {
    int patientID;
public:
    string disease;
    Patient(int id = 0, string n = "", int a = 0, string g = "", string d = "") : Person(n, a, g), patientID(id), disease(d) {}
    void display() const override {
        cout << "Patient ID: " << patientID << "\nName: " << name << "\nAge: " << age << "\nGender: " << gender << "\nDisease: " << disease << "\n\n";
    }
    int getID() const override { return patientID; }
};

class Doctor : public Person {
    int doctorID;
public:
    string specialization;
    Doctor(int id = 0, string n = "", int a = 0, string g = "", string s = "") : Person(n, a, g), doctorID(id), specialization(s) {}
    void display() const override {
        cout << "Doctor ID: " << doctorID << "\nName: " << name << "\nAge: " << age << "\nGender: " << gender << "\nSpecialization: " << specialization << "\n\n";
    }
    int getID() const override { return doctorID; }
};

class Appointment {
public:
    int appointID;
    int patientID;
    int doctorID;
    string date;
    Appointment(int aid = 0, int pid = 0, int did = 0, string d = "") : appointID(aid), patientID(pid), doctorID(did), date(d) {}
    void display() const {
        cout << "Appointment ID: " << appointID << "\nPatient ID: " << patientID << "\nDoctor ID: " << doctorID << "\nDate: " << date << "\n\n";
    }
};

class Hospital {
    Patient patients[100];
    Doctor doctors[50];
    Appointment appointments[200];
    int patientCount = 0;
    int doctorCount = 0;
    int appointmentCount = 0;
    int aid = 1;

public:
    Hospital() {
        loadPatients();
        loadDoctors();
        loadAppointments();
    }

    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void loadPatients() {
        ifstream file("patients.txt");
        if (!file) return;
        int id, age;
        string name, gender, disease;
        while (file >> id) {
            file.ignore();
            getline(file, name);
            file >> age;
            file.ignore();
            getline(file, gender);
            getline(file, disease);
            patients[patientCount++] = Patient(id, name, age, gender, disease);
        }
        file.close();
    }

    void savePatients() const {
        ofstream file("patients.txt");
        for (int i = 0; i < patientCount; ++i) {
            file << patients[i].getID() << '\n' << patients[i].getName() << '\n' << patients[i].getAge() << '\n'
                 << patients[i].getGender() << '\n' << patients[i].disease << '\n';
        }
        file.close();
    }

    void saveDischargedPatient(const Patient &p) {
        ofstream file("discharged_patients.txt", ios::app);
        file << p.getID() << '\n' << p.getName() << '\n' << p.getAge() << '\n' << p.getGender() << '\n' << p.disease << '\n';
        file.close();
    }

    void loadDoctors() {
        ifstream file("doctors.txt");
        if (!file) return;
        int id, age;
        string name, gender, spec;
        while (file >> id) {
            file.ignore();
            getline(file, name);
            file >> age;
            file.ignore();
            getline(file, gender);
            getline(file, spec);
            doctors[doctorCount++] = Doctor(id, name, age, gender, spec);
        }
        file.close();
    }

    void saveDoctors() const {
        ofstream file("doctors.txt");
        for (int i = 0; i < doctorCount; ++i) {
            file << doctors[i].getID() << '\n' << doctors[i].getName() << '\n' << doctors[i].getAge() << '\n'
                 << doctors[i].getGender() << '\n' << doctors[i].specialization << '\n';
        }
        file.close();
    }

    void loadAppointments() {
        ifstream file("appointments.txt");
        if (!file) return;
        int aid_, pid, did;
        string date_;
        while (file >> aid_ >> pid >> did) {
            file.ignore();
            getline(file, date_);
            appointments[appointmentCount++] = Appointment(aid_, pid, did, date_);
            aid = max(aid, aid_ + 1);
        }
        file.close();
    }

    void saveAppointments() const {
        ofstream file("appointments.txt");
        for (int i = 0; i < appointmentCount; ++i) {
            file << appointments[i].appointID << ' ' << appointments[i].patientID << ' ' << appointments[i].doctorID << '\n'
                 << appointments[i].date << '\n';
        }
        file.close();
    }

    void addPatient() {
        if (patientCount >= 100) { cout << "Patient limit reached.\n"; return; }

        int id, age;
        string name, gender, disease;

        cout << "Enter Patient ID: ";
        cin >> id;
        if (cin.fail() || id <= 0) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Invalid ID!\n"; return;
        }

        for (int i = 0; i < patientCount; ++i)
            if (patients[i].getID() == id) {
                cout << "Patient ID already exists!\n"; return;
            }

        cin.ignore();
        cout << "Enter Name: "; getline(cin, name);
        if (!isValidName(name)) { cout << "Invalid name!\n"; return; }

        cout << "Enter Age: "; cin >> age;
        if (cin.fail() || !isValidAge(age)) {
            cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid age!\n"; return;
        }
        cin.ignore();

        cout << "Enter Gender (Male/Female/Other): "; getline(cin, gender);
        if (!isValidGender(gender)) { cout << "Invalid gender!\n"; return; }

        cout << "Enter Disease: "; getline(cin, disease);
        if (!isValidName(disease)) { cout << "Invalid disease!\n"; return; }

        patients[patientCount++] = Patient(id, name, age, gender, disease);
        savePatients();
        clearScreen();
        cout << "Patient added successfully!\n";
    }

    void dischargePatient() {
        int id;
        cout << "Enter Patient ID to discharge: ";
        cin >> id;
        if (cin.fail()) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Invalid input!\n"; return;
        }

        for (int i = 0; i < patientCount; ++i) {
            if (patients[i].getID() == id) {
                saveDischargedPatient(patients[i]);
                for (int j = i; j < patientCount - 1; ++j)
                    patients[j] = patients[j + 1];
                patientCount--;
                savePatients();
                clearScreen();
                cout << "Patient discharged and saved to file successfully!\n";
                return;
            }
        }
        cout << "Patient ID not found!\n";
    }

    void addDoctor() {
        if (doctorCount >= 50) { cout << "Doctor limit reached.\n"; return; }

        int id, age;
        string name, gender, specialization;

        cout << "Enter Doctor ID: ";
        cin >> id;
        if (cin.fail() || id <= 0) {
            cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid ID!\n"; return;
        }

        for (int i = 0; i < doctorCount; ++i)
            if (doctors[i].getID() == id) {
                cout << "Doctor ID already exists!\n"; return;
            }

        cin.ignore();
        cout << "Enter Name: "; getline(cin, name);
        if (!isValidName(name)) { cout << "Invalid name!\n"; return; }

        cout << "Enter Age: "; cin >> age;
        if (cin.fail() || !isValidAge(age)) {
            cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid age!\n"; return;
        }
        cin.ignore();

        cout << "Enter Gender (Male/Female/Other): "; getline(cin, gender);
        if (!isValidGender(gender)) { cout << "Invalid gender!\n"; return; }

        cout << "Enter Specialization: "; getline(cin, specialization);
        if (!isValidName(specialization)) { cout << "Invalid specialization!\n"; return; }

        doctors[doctorCount++] = Doctor(id, name, age, gender, specialization);
        saveDoctors();
        clearScreen();
        cout << "Doctor added successfully!\n";
    }

    void deleteDoctor() {
        int id;
        cout << "Enter Doctor ID to delete: ";
        cin >> id;
        if (cin.fail()) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Invalid input!\n"; return;
        }

        for (int i = 0; i < doctorCount; ++i) {
            if (doctors[i].getID() == id) {
                for (int j = i; j < doctorCount - 1; ++j)
                    doctors[j] = doctors[j + 1];
                doctorCount--;
                saveDoctors();
                clearScreen();
                cout << "Doctor deleted successfully!\n";
                return;
            }
        }
        cout << "Doctor ID not found!\n";
    }

    void makeAppointment() {
        if (appointmentCount >= 200) { cout << "Appointment limit reached.\n"; return; }

        int pid, did;
        string date;

        cout << "Enter Patient ID: "; cin >> pid;
        if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid Patient ID!\n"; return; }

        cout << "Enter Doctor ID: "; cin >> did;
        if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Invalid Doctor ID!\n"; return; }
        cin.ignore();

        bool patientFound = false, doctorFound = false;
        for (int i = 0; i < patientCount; ++i)
            if (patients[i].getID() == pid) patientFound = true;
        for (int i = 0; i < doctorCount; ++i)
            if (doctors[i].getID() == did) doctorFound = true;

        if (!patientFound) { cout << "Patient not found!\n"; return; }
        if (!doctorFound) { cout << "Doctor not found!\n"; return; }

        cout << "Enter Appointment Date (DD-MM-YYYY): ";
        getline(cin, date);
        if (!isValidDate(date)) {
            cout << "Invalid date format!\n"; return;
        }

        appointments[appointmentCount++] = Appointment(aid++, pid, did, date);
        saveAppointments();
        clearScreen();
        cout << "Appointment scheduled successfully!\n";
    }

    void searchPatient() {
        int id;
        cout << "Enter Patient ID to search: ";
        cin >> id;

        for (int i = 0; i < patientCount; ++i) {
            if (patients[i].getID() == id) {
                patients[i].display();
                return;
            }
        }
        cout << "Patient not found.\n";
    }

    void showAllPatients() const {
        if (patientCount == 0) {
            cout << "No patients available.\n";
            return;
        }
        cout << "All Patients:\n";
        for (int i = 0; i < patientCount; ++i) {
            patients[i].display();
        }
    }

    void showAllDoctors() const {
        if (doctorCount == 0) {
            cout << "No doctors available.\n";
            return;
        }
        cout << "All Doctors:\n";
        for (int i = 0; i < doctorCount; ++i) {
            doctors[i].display();
        }
    }

    void showAllAppointments() const {
        if (appointmentCount == 0) {
            cout << "No appointments scheduled.\n";
            return;
        }
        cout << "All Appointments:\n";
        for (int i = 0; i < appointmentCount; ++i) {
            appointments[i].display();
        }
    }

    void showMenu() {
        int choice;
        do {
            clearScreen();
            cout << "Hospital Management System\n";
            cout << "1. Add Patient\n";
            cout << "2. Discharge Patient\n";
            cout << "3. Add Doctor\n";
            cout << "4. Delete Doctor\n";
            cout << "5. Make Appointment\n";
            cout << "6. Search Patient\n";
            cout << "7. Show All Patients\n";
            cout << "8. Show All Doctors\n";
            cout << "9. Show All Appointments\n";
            cout << "10. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            clearScreen();

            switch (choice) {
                case 1: addPatient(); break;
                case 2: dischargePatient(); break;
                case 3: addDoctor(); break;
                case 4: deleteDoctor(); break;
                case 5: makeAppointment(); break;
                case 6: searchPatient(); break;
                case 7: showAllPatients(); break;
                case 8: showAllDoctors(); break;
                case 9: showAllAppointments(); break;
                case 10: cout << "Exiting...\n"; break;
                default: cout << "Invalid choice! Try again.\n";
            }

            if (choice != 10) {
                cout << "\nPress Enter to return to menu...";
                cin.ignore();
                cin.get();
            }

        } while (choice != 10);
    }
};

int main() {
    Hospital hospital;
    hospital.showMenu();
    return 0;
}
