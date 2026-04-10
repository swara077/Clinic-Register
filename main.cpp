/*
 * ============================================================
 *   CLINIC REGISTER — Hospital Patient & Visit Tracker
 *   OOP Mini Project in C++
 *   Uses: Classes, Encapsulation, File Handling (fstream), STL
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>

using namespace std;

// ============================================================
//  CLASS: Visit
//  Represents a single clinic visit record for a patient
// ============================================================
class Visit {
private:
    string patientID;
    string date;          // Format: YYYY-MM-DD
    string diagnosis;
    string prescription;

public:
    // Default constructor
    Visit() {}

    // Parameterized constructor
    Visit(const string& pid, const string& d,
          const string& diag, const string& pres)
        : patientID(pid), date(d), diagnosis(diag), prescription(pres) {}

    // ---- Getters ----
    string getPatientID()    const { return patientID; }
    string getDate()         const { return date; }
    string getDiagnosis()    const { return diagnosis; }
    string getPrescription() const { return prescription; }

    // ---- Display ----
    void display() const {
        cout << "  ┌─────────────────────────────────────────┐\n";
        cout << "  │ Date         : " << left << setw(26) << date         << "│\n";
        cout << "  │ Diagnosis    : " << left << setw(26) << diagnosis    << "│\n";
        cout << "  │ Prescription : " << left << setw(26) << prescription << "│\n";
        cout << "  └─────────────────────────────────────────┘\n";
    }

    // ---- Serialize to CSV line ----
    string toCSV() const {
        return patientID + "," + date + "," + diagnosis + "," + prescription;
    }

    // ---- Deserialize from CSV line ----
    static Visit fromCSV(const string& line) {
        stringstream ss(line);
        string pid, d, diag, pres;
        getline(ss, pid,  ',');
        getline(ss, d,    ',');
        getline(ss, diag, ',');
        getline(ss, pres);
        return Visit(pid, d, diag, pres);
    }
};


// ============================================================
//  CLASS: Patient
//  Represents a registered patient
// ============================================================
class Patient {
private:
    string patientID;
    string name;
    int    age;
    string phone;

public:
    // Default constructor
    Patient() : age(0) {}

    // Parameterized constructor
    Patient(const string& id, const string& n, int a, const string& ph)
        : patientID(id), name(n), age(a), phone(ph) {}

    // ---- Getters ----
    string getPatientID() const { return patientID; }
    string getName()      const { return name; }
    int    getAge()       const { return age; }
    string getPhone()     const { return phone; }

    // ---- Display ----
    void display() const {
        cout << "  PatientID : " << patientID << "\n";
        cout << "  Name      : " << name      << "\n";
        cout << "  Age       : " << age       << "\n";
        cout << "  Phone     : " << phone     << "\n";
    }

    // ---- Serialize to CSV line ----
    string toCSV() const {
        return patientID + "," + name + "," + to_string(age) + "," + phone;
    }

    // ---- Deserialize from CSV line ----
    static Patient fromCSV(const string& line) {
        stringstream ss(line);
        string id, n, ageStr, ph;
        getline(ss, id,     ',');
        getline(ss, n,      ',');
        getline(ss, ageStr, ',');
        getline(ss, ph);
        return Patient(id, n, stoi(ageStr), ph);
    }
};


// ============================================================
//  CLASS: HospitalSystem
//  Core system managing patients and visits
// ============================================================
class HospitalSystem {
private:
    vector<Patient> patients;   // STL vector of Patient objects
    vector<Visit>   visits;     // STL vector of Visit objects

    const string PATIENTS_FILE = "patients.txt";
    const string VISITS_FILE   = "visits.txt";

    // ---- Helper: check if PatientID already exists ----
    bool patientExists(const string& id) const {
        for (const auto& p : patients)
            if (p.getPatientID() == id) return true;
        return false;
    }

    // ---- Helper: find patient by ID ----
    Patient* findPatient(const string& id) {
        for (auto& p : patients)
            if (p.getPatientID() == id) return &p;
        return nullptr;
    }

    // ---- Helper: get today's date as YYYY-MM-DD ----
    string todayDate() const {
        time_t t = time(nullptr);
        tm* now  = localtime(&t);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", now);
        return string(buf);
    }

    // ---- Helper: get current YYYY-MM ----
    string currentYearMonth() const {
        string d = todayDate();
        return d.substr(0, 7); // "YYYY-MM"
    }

    // ---- Clear input buffer ----
    void clearInput() const {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // ---- Print separator ----
    void printLine(char c = '=', int len = 50) const {
        cout << string(len, c) << "\n";
    }

public:
    // Constructor — loads data from files on startup
    HospitalSystem() {
        loadPatients();
        loadVisits();
        cout << "\n  [System] Data loaded. "
             << patients.size() << " patient(s), "
             << visits.size()   << " visit(s).\n";
    }

    // ============================================================
    //  FILE HANDLING — Save / Load
    // ============================================================

    void savePatients() const {
        ofstream ofs(PATIENTS_FILE);
        if (!ofs) { cerr << "  [Error] Cannot write patients file.\n"; return; }
        for (const auto& p : patients)
            ofs << p.toCSV() << "\n";
    }

    void saveVisits() const {
        ofstream ofs(VISITS_FILE);
        if (!ofs) { cerr << "  [Error] Cannot write visits file.\n"; return; }
        for (const auto& v : visits)
            ofs << v.toCSV() << "\n";
    }

    void loadPatients() {
        ifstream ifs(PATIENTS_FILE);
        if (!ifs) return; // file may not exist yet
        string line;
        while (getline(ifs, line))
            if (!line.empty())
                patients.push_back(Patient::fromCSV(line));
    }

    void loadVisits() {
        ifstream ifs(VISITS_FILE);
        if (!ifs) return;
        string line;
        while (getline(ifs, line))
            if (!line.empty())
                visits.push_back(Visit::fromCSV(line));
    }

    // ============================================================
    //  OPERATION 1 — Register a new patient
    // ============================================================
    void registerPatient() {
        printLine();
        cout << "        REGISTER NEW PATIENT\n";
        printLine();

        string id, name, phone;
        int age;

        cout << "  Enter Patient ID   : "; cin >> id;
        clearInput();

        // Validation: unique ID
        if (patientExists(id)) {
            cout << "  [Error] Patient ID '" << id << "' already exists!\n";
            return;
        }

        cout << "  Enter Name         : "; getline(cin, name);

        // Validation: age range
        cout << "  Enter Age          : "; cin >> age;
        if (age <= 0 || age > 150) {
            cout << "  [Error] Invalid age entered.\n";
            clearInput(); return;
        }
        clearInput();

        // Validation: phone length
        cout << "  Enter Phone        : "; getline(cin, phone);
        if (phone.size() < 7) {
            cout << "  [Error] Phone number too short.\n";
            return;
        }

        Patient newPatient(id, name, age, phone);
        patients.push_back(newPatient);
        savePatients();

        cout << "\n  [Success] Patient registered successfully!\n";
    }

    // ============================================================
    //  OPERATION 2 — Add a visit record
    // ============================================================
    void addVisit() {
        printLine();
        cout << "         ADD VISIT RECORD\n";
        printLine();

        string id;
        cout << "  Enter Patient ID   : "; cin >> id;
        clearInput();

        // Validation: patient must exist
        if (!patientExists(id)) {
            cout << "  [Error] No patient found with ID '" << id << "'.\n";
            return;
        }

        string date, diagnosis, prescription;

        cout << "  Enter Date (YYYY-MM-DD) [leave blank for today]: ";
        getline(cin, date);
        if (date.empty()) date = todayDate();

        // Basic date format check
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
            cout << "  [Error] Invalid date format. Use YYYY-MM-DD.\n";
            return;
        }

        cout << "  Enter Diagnosis    : "; getline(cin, diagnosis);
        if (diagnosis.empty()) {
            cout << "  [Error] Diagnosis cannot be empty.\n";
            return;
        }

        cout << "  Enter Prescription : "; getline(cin, prescription);
        if (prescription.empty()) prescription = "None";

        Visit newVisit(id, date, diagnosis, prescription);
        visits.push_back(newVisit);
        saveVisits();

        cout << "\n  [Success] Visit record added!\n";
    }

    // ============================================================
    //  OPERATION 3 — Search patient + show visit history
    // ============================================================
    void searchPatient() {
        printLine();
        cout << "      SEARCH PATIENT & VISIT HISTORY\n";
        printLine();

        string id;
        cout << "  Enter Patient ID   : "; cin >> id;
        clearInput();

        Patient* p = findPatient(id);
        if (!p) {
            cout << "  [Error] Patient not found.\n";
            return;
        }

        cout << "\n  ── Patient Details ──\n";
        p->display();

        // Collect this patient's visits
        vector<Visit> pVisits;
        for (const auto& v : visits)
            if (v.getPatientID() == id)
                pVisits.push_back(v);

        cout << "\n  ── Visit History (" << pVisits.size() << " visit(s)) ──\n";
        if (pVisits.empty()) {
            cout << "  No visits recorded yet.\n";
        } else {
            int n = 1;
            for (const auto& v : pVisits) {
                cout << "  Visit #" << n++ << "\n";
                v.display();
            }
        }
    }

    // ============================================================
    //  REPORT 1 — Frequent visitors (more than N visits)
    // ============================================================
    void reportFrequentVisitors() {
        printLine();
        cout << "       REPORT: FREQUENT VISITORS\n";
        printLine();

        int n;
        cout << "  Show patients with more than how many visits? : ";
        cin >> n;
        clearInput();

        if (n < 0) { cout << "  [Error] Enter a non-negative number.\n"; return; }

        // Build visit count map using STL map
        map<string, int> visitCount;
        for (const auto& v : visits)
            visitCount[v.getPatientID()]++;

        bool found = false;
        cout << "\n  Patients with more than " << n << " visit(s):\n";
        printLine('-', 50);
        cout << left << setw(12) << "PatientID"
             << setw(22) << "Name"
             << setw(8)  << "Visits" << "\n";
        printLine('-', 50);

        for (const auto& p : patients) {
            int cnt = visitCount.count(p.getPatientID())
                      ? visitCount[p.getPatientID()] : 0;
            if (cnt > n) {
                cout << left << setw(12) << p.getPatientID()
                     << setw(22) << p.getName()
                     << setw(8)  << cnt << "\n";
                found = true;
            }
        }

        if (!found) cout << "  No patients found with more than " << n << " visit(s).\n";
        printLine('-', 50);
    }

    // ============================================================
    //  REPORT 2 — Total visits this month
    // ============================================================
    void reportMonthlyVisits() {
        printLine();
        cout << "     REPORT: TOTAL VISITS THIS MONTH\n";
        printLine();

        string ym = currentYearMonth(); // "YYYY-MM"
        int count = 0;

        for (const auto& v : visits)
            if (v.getDate().substr(0, 7) == ym)
                count++;

        cout << "  Current Month : " << ym   << "\n";
        cout << "  Total Visits  : " << count << "\n";
    }

    // ============================================================
    //  BONUS — List all registered patients
    // ============================================================
    void listAllPatients() {
        printLine();
        cout << "          ALL REGISTERED PATIENTS\n";
        printLine();

        if (patients.empty()) {
            cout << "  No patients registered yet.\n";
            return;
        }

        cout << left << setw(12) << "PatientID"
             << setw(22) << "Name"
             << setw(6)  << "Age"
             << setw(14) << "Phone" << "\n";
        printLine('-', 54);

        for (const auto& p : patients) {
            cout << left << setw(12) << p.getPatientID()
                 << setw(22) << p.getName()
                 << setw(6)  << p.getAge()
                 << setw(14) << p.getPhone() << "\n";
        }
        printLine('-', 54);
        cout << "  Total: " << patients.size() << " patient(s).\n";
    }
};


// ============================================================
//  MAIN — Menu-Driven System
// ============================================================
int main() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════╗\n";
    cout << "  ║        CLINIC REGISTER — v1.0                ║\n";
    cout << "  ║   Hospital Patient & Visit Tracker (C++ OOP) ║\n";
    cout << "  ╚══════════════════════════════════════════════╝\n";

    HospitalSystem system;   // Object creation in main()

    int choice;
    do {
        cout << "\n";
        cout << "  ╔══════════════ MAIN MENU ═══════════════╗\n";
        cout << "  ║  1. Register New Patient               ║\n";
        cout << "  ║  2. Add Visit Record                   ║\n";
        cout << "  ║  3. Search Patient & Visit History     ║\n";
        cout << "  ║  4. List All Patients                  ║\n";
        cout << "  ║─────────────── REPORTS ────────────────║\n";
        cout << "  ║  5. Frequent Visitors (> N visits)     ║\n";
        cout << "  ║  6. Total Visits This Month            ║\n";
        cout << "  ║────────────────────────────────────────║\n";
        cout << "  ║  0. Exit                               ║\n";
        cout << "  ╚════════════════════════════════════════╝\n";
        cout << "  Enter choice: ";

        // Input validation for menu
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [Error] Please enter a valid number.\n";
            continue;
        }

        cout << "\n";
        switch (choice) {
            case 1: system.registerPatient();       break;
            case 2: system.addVisit();              break;
            case 3: system.searchPatient();         break;
            case 4: system.listAllPatients();       break;
            case 5: system.reportFrequentVisitors();break;
            case 6: system.reportMonthlyVisits();   break;
            case 0: cout << "  Goodbye! Data saved.\n\n"; break;
            default: cout << "  [Error] Invalid option. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}