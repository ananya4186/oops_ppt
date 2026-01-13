#include <iostream>
#include <string>
using namespace std;

/* Custom Exception Class */
class MedicineException {
    string msg;
public:
    MedicineException(string m) : msg(m) {}
    string getMsg() { return msg; }
};

/* Medicine Class */
class Medicine {
    string name;
    int days;
    bool morning, afternoon, night;

public:
    Medicine() : days(0), morning(false), afternoon(false), night(false) {}

    Medicine(string n, int d, bool m, bool a, bool ni) {
        name = n;
        days = d;
        morning = m;
        afternoon = a;
        night = ni;
    }

    string getName() { return name; }
    int getDays() { return days; }

    void reduceDay() {
        if (days > 0) days--;
    }

    void showReminder() {
        cout << "Medicine: " << name << " | ";
        if (morning) cout << "Morning ";
        if (afternoon) cout << "Afternoon ";
        if (night) cout << "Night ";
        cout << "| Days Left: " << days << endl;
    }

    string getSchedule() {
        string s = "";
        if (morning) s += "Morning ";
        if (afternoon) s += "Afternoon ";
        if (night) s += "Night ";
        return s;
    }
};

/* Patient Class */
class Patient {
    string name;
    int age;
    Medicine meds[10];
    int count;

public:
    Patient(string n, int a) {
        if (a <= 0)
            throw MedicineException("Invalid age!");
        name = n;
        age = a;
        count = 0;
    }

    void addMedicine(Medicine m) {
        if (count >= 10)
            throw MedicineException("Medicine limit reached!");
        meds[count++] = m;
    }

    void showTodayMedicines() {
        if (count == 0)
            throw MedicineException("No medicines assigned!");

        cout << "\n--- TODAY'S MEDICINES ---\n";
        for (int i = 0; i < count; i++)
            if (meds[i].getDays() > 0)
                meds[i].showReminder();
    }

    void showHistory() {
        cout << "\n--- MEDICINE HISTORY ---\n";
        cout << "Patient: " << name << " | Age: " << age << endl;
        for (int i = 0; i < count; i++) {
            cout << meds[i].getName()
                 << " | Schedule: " << meds[i].getSchedule()
                 << " | Days Left: " << meds[i].getDays() << endl;
        }
    }

    void nextDay() {
        for (int i = 0; i < count; i++)
            meds[i].reduceDay();
    }
};

/* Main Function */
int main() {
    try {
        string pname;
        int age;

        cout << "Enter Patient Name: ";
        getline(cin, pname);

        cout << "Enter Age: ";
        cin >> age;
        if (cin.fail()) throw MedicineException("Age must be a number!");

        Patient patient(pname, age);
        int choice;

        do {
            cout << "\n===== MEDICINE REMINDER SYSTEM =====\n";
            cout << "1. Add Medicine\n";
            cout << "2. Show Today's Medicines\n";
            cout << "3. Show History\n";
            cout << "4. Next Day\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail())
                throw MedicineException("Invalid menu input!");

            try {
                if (choice == 1) {
                    string mname;
                    int days, m, a, n;

                    cout << "Medicine Name: ";
                    cin >> mname;

                    cout << "Number of Days: ";
                    cin >> days;
                    if (days <= 0)
                        throw MedicineException("Days must be greater than 0!");

                    cout << "Morning dose? (1/0): ";
                    cin >> m;
                    cout << "Afternoon dose? (1/0): ";
                    cin >> a;
                    cout << "Night dose? (1/0): ";
                    cin >> n;

                    if ((m != 0 && m != 1) || (a != 0 && a != 1) || (n != 0 && n != 1))
                        throw MedicineException("Dose input must be 0 or 1!");

                    if (m == 0 && a == 0 && n == 0)
                        throw MedicineException("At least one dose must be selected!");

                    Medicine med(mname, days, m, a, n);
                    patient.addMedicine(med);

                    cout << "Medicine added successfully!\n";
                }
                else if (choice == 2)
                    patient.showTodayMedicines();
                else if (choice == 3)
                    patient.showHistory();
                else if (choice == 4) {
                    patient.nextDay();
                    cout << "Day updated.\n";
                }
                else if (choice != 5)
                    throw MedicineException("Invalid menu choice!");
            }
            catch (MedicineException e) {
                cout << "Error: " << e.getMsg() << endl;
            }

        } while (choice != 5);

        cout << "Stay Healthy! Program Ended.\n";
    }
    catch (MedicineException e) {
        cout << "Fatal Error: " << e.getMsg() << endl;
    }

    return 0;
}
