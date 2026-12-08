#include <iostream>
#include <fstream>
using namespace std;

class Doctor {
public:
    int id;
    string name;
    string time[3] = {"10 AM", "11 AM", "12 PM"};
    bool booked[3] = {false, false, false};
    string patient[3];
    int appId[3] = {0, 0, 0};
};

class Clinic {
    Doctor d[2];
    int count = 1;

public:
    Clinic() {
        d[0].id = 101;
        d[0].name = "Amit";

        d[1].id = 102;
        d[1].name = "Ravi";
    }

    void showDoctors() {
        for (int i = 0; i < 2; i++) {
            cout << d[i].id << " " << d[i].name << endl;
        }
    }

    // Function Overloading 1
    void book(int id, int slot, string p) {
        for (int i = 0; i < 2; i++) {
            if (d[i].id == id && slot >= 1 && slot <= 3) {
                int j = slot - 1;

                if (d[i].booked[j]) {
                    cout << "Slot already booked!\n";
                    return;
                }

                d[i].booked[j] = true;
                d[i].patient[j] = p;
                d[i].appId[j] = count;

                ofstream f("appointments.txt", ios::app);
                f << count << " " << p << " "
                  << d[i].name << " " << d[i].time[j] << endl;
                f.close();

                cout << "Appointment Booked!";
                cout << "\nAppointment ID: " << count++ << endl;
                return;
            }
        }
        cout << "Invalid Doctor or Slot!\n";
    }

    // Function Overloading 2
    void book(string name, string time, string p) {
        for (int i = 0; i < 2; i++) {
            if (d[i].name == name) {
                for (int j = 0; j < 3; j++) {
                    if (d[i].time[j] == time) {
                        book(d[i].id, j + 1, p);
                        return;
                    }
                }
            }
        }
        cout << "Doctor or Time not found!\n";
    }

    void cancel(int id) {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                if (d[i].appId[j] == id && d[i].booked[j]) {
                    d[i].booked[j] = false;
                    d[i].appId[j] = 0;
                    d[i].patient[j] = "";
                    cout << "Appointment Cancelled!\n";
                    return;
                }
            }
        }
        cout << "Appointment Not Found!\n";
    }

    void schedule() {
        for (int i = 0; i < 2; i++) {
            cout << "\nDoctor: " << d[i].name << endl;

            for (int j = 0; j < 3; j++) {
                cout << d[i].time[j] << " : ";

                if (d[i].booked[j])
                    cout << d[i].patient[j] << " Booked";
                else
                    cout << "Available";

                cout << endl;
            }
        }
    }
};

int main() {
    Clinic c;
    int choice, id, slot;
    string name, time, patient;

    do {
        cout << "\n\n1. Show Doctors";
        cout << "\n2. Book Appointment";
        cout << "\n3. Cancel Appointment";
        cout << "\n4. Daily Schedule";
        cout << "\n5. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            c.showDoctors();
            break;

        case 2:
            cout << "Doctor ID: ";
            cin >> id;
            cout << "Slot (1-3): ";
            cin >> slot;
            cout << "Patient Name: ";
            cin >> patient;

            c.book(id, slot, patient);
            break;

        case 3:
            cout << "Appointment ID: ";
            cin >> id;
            c.cancel(id);
            break;

        case 4:
            c.schedule();
            break;

        case 5:
            cout << "Thank You!";
            break;

        default:
            cout << "Invalid Choice!";
        }

    } while (choice != 5);

    return 0;
}
