#include<bits/stdc++.h>
using namespace std;

int getInteger(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Wrong input! Please enter again.\n";

        cin.clear();
        cin.ignore(1000, '\n');
    }
}

class Patient {
public:
    int id;
    string name;
    int age;

    Patient() {
        id = 0;
        name = "";
        age = 0;
    }

    void input() {
        id = getInteger("Enter Patient ID: ");

        while (id <= 0) {
            cout << "Invalid ID! Enter a positive ID.\n";
            id = getInteger("Enter Patient ID: ");
        }

        cin.ignore(1000, '\n');

        while (true) {
            cout << "Enter Patient Name: ";
            getline(cin, name);

            bool valid = true;

            if (name.empty()) {
                valid = false;
            }

            for (int i = 0; i < name.length(); i++) {
                if (!isalpha(name[i]) && name[i] != ' ') {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                break;
            }

            cout << "Wrong input! Please enter a valid name using letters only.\n";
        }

        age = getInteger("Enter Patient Age: ");

        while (age <= 0 || age > 110) {
            cout << "Invalid Age! Enter age between 1 and 110.\n";
            age = getInteger("Enter Patient Age: ");
        }
    }

    void display() {
        cout << id << "\t" << name << "\t" << age;
    }
};

class EmptyQueueException {
};

template <class T>
class PriorityQueue {
    T* arr;
    int* priority;

    int capacity;
    int front;
    int count;

    void resize() {
        int newCapacity = capacity * 2;

        T* newArr = new T[newCapacity];
        int* newPriority = new int[newCapacity];

        for (int i = 0; i < count; i++) {
            int index = (front + i) % capacity;

            newArr[i] = arr[index];
            newPriority[i] = priority[index];
        }

        delete[] arr;
        delete[] priority;

        arr = newArr;
        priority = newPriority;

        capacity = newCapacity;
        front = 0;

        cout << "\nQueue capacity increased to "
             << capacity << endl;
    }

public:

    PriorityQueue(int size) {
        capacity = size;
        front = 0;
        count = 0;

        arr = new T[capacity];
        priority = new int[capacity];
    }

    void enqueue(T patient, int severity) {

        if (count == capacity) {
            resize();
        }

        int rear = (front + count) % capacity;

        arr[rear] = patient;
        priority[rear] = severity;

        count++;

        cout << "\nPatient added successfully!\n";
    }

    void dequeue() {

        if (count == 0) {
            throw EmptyQueueException();
        }

        int pos = 0;

        for (int i = 1; i < count; i++) {
            int current = (front + i) % capacity;
            int best = (front + pos) % capacity;

            if (priority[current] < priority[best]) {
                pos = i;
            }
        }

        int index = (front + pos) % capacity;

        cout << "\nPatient Being Served\n";
        cout << "ID: " << arr[index].id << endl;
        cout << "Name: " << arr[index].name << endl;
        cout << "Age: " << arr[index].age << endl;

        if (priority[index] == 1)
            cout << "Condition: Critical\n";
        else if (priority[index] == 2)
            cout << "Condition: Serious\n";
        else
            cout << "Condition: Moderate\n";

        for (int i = pos; i < count - 1; i++) {
            int current = (front + i) % capacity;
            int next = (front + i + 1) % capacity;

            arr[current] = arr[next];
            priority[current] = priority[next];
        }

        count--;
    }

    void display() {

        if (count == 0) {
            cout << "\nNo patient available!\n";
            return;
        }

        cout << "\nID\tName\tAge\tSeverity\n";

        for (int i = 0; i < count; i++) {
            int index = (front + i) % capacity;

            arr[index].display();

            if (priority[index] == 1)
                cout << "\tCritical\n";
            else if (priority[index] == 2)
                cout << "\tSerious\n";
            else
                cout << "\tModerate\n";
        }

        cout << "\nTotal Patients: " << count << endl;
        cout << "Current Capacity: " << capacity << endl;
    }

    ~PriorityQueue() {
        delete[] arr;
        delete[] priority;

        cout << "\nMemory released successfully!\n";
    }
};

int main() {

    PriorityQueue<Patient> hospital(3);

    int choice;

    do {
        cout << "\n===== EMERGENCY TRIAGE SYSTEM =====\n";
        cout << "1. Add Patient\n";
        cout << "2. Serve Patient\n";
        cout << "3. Display Patients\n";
        cout << "4. Exit\n";

        choice = getInteger("\nEnter your choice: ");

        if (choice == 1) {

            Patient p;
            int severity;

            p.input();

            cout << "\nSelect Patient Condition:\n";
            cout << "1. Critical (Highest Priority)\n";
            cout << "2. Serious (Medium Priority)\n";
            cout << "3. Moderate (Lowest Priority)\n";

            severity = getInteger("\nEnter Severity (1-3): ");

            while (severity < 1 || severity > 3) {
                cout << "Invalid choice! Select between 1 and 3.\n";
                severity = getInteger("Enter Severity (1-3): ");
            }

            hospital.enqueue(p, severity);
        }

        else if (choice == 2) {

            try {
                hospital.dequeue();
            }
            catch (EmptyQueueException) {
                cout << "\nNo patient available.\n";
            }
        }

        else if (choice == 3) {
            hospital.display();
        }

        else if (choice == 4) {
            cout << "\nExiting Hospital System...\n";
        }

        else {
            cout << "\nInvalid choice! Please select 1 to 4.\n";
        }

    } while (choice != 4);

    return 0;
}