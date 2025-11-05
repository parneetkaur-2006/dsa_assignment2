// PARNEET KAUR(2401360010)-THEORY ASSIGNMENT
#include <bits/stdc++.h>
using namespace std;

/* -------------------- PATIENT STRUCT -------------------- */
struct Patient {
    int PatientID;
    string PatientName;
    string AdmissionDate;
    string TreatmentDetails;

    Patient() = default;
    Patient(int id, const string& name, const string& date, const string& t)
        : PatientID(id), PatientName(name), AdmissionDate(date), TreatmentDetails(t) {}
};

/* -------------------- LINKED LIST NODE -------------------- */
struct Node {
    Patient data;
    Node* next;
    Node(const Patient& p): data(p), next(nullptr) {}
};

/* -------------------- PATIENT LINKED LIST -------------------- */
class PatientList {
private:
    Node* head;

public:
    PatientList(): head(nullptr) {}

    ~PatientList() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    void insertPatient(const Patient& p) {
        Node* node = new Node(p);
        if (!head) { head = node; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }

    bool deletePatient(int PatientID) {
        Node* cur = head;
        Node* prev = nullptr;
        while (cur) {
            if (cur->data.PatientID == PatientID) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    Patient* retrievePatient(int PatientID) {
        Node* cur = head;
        while (cur) {
            if (cur->data.PatientID == PatientID) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    void displayAll() {
        Node* cur = head;
        if (!cur) { cout << "No admitted patients currently.\n"; return; }
        cout << "\nAdmitted patients:\n";
        while (cur) {
            cout << "ID: " << cur->data.PatientID
                 << " | Name: " << cur->data.PatientName
                 << " | Date: " << cur->data.AdmissionDate
                 << " | Treatment: " << cur->data.TreatmentDetails << "\n";
            cur = cur->next;
        }
    }
};

/* -------------------- UNDO STACK -------------------- */
enum class ActionType { ADD, DELETE };

struct Action {
    ActionType type;
    Patient patientSnapshot;
    Action(ActionType t, const Patient& p) : type(t), patientSnapshot(p) {}
};

class UndoStack {
private:
    vector<Action> st;

public:
    void push(const Action& a) { st.push_back(a); }
    bool empty() const { return st.empty(); }
    Action pop() {
        Action a = st.back();
        st.pop_back();
        return a;
    }
};

/* -------------------- CIRCULAR QUEUE -------------------- */
class CircularEmergencyQueue {
private:
    vector<Patient> arr;
    int front, rear, capacity;

public:
    CircularEmergencyQueue(int cap=10): arr(cap), front(-1), rear(-1), capacity(cap) {}

    bool isFull() const { return front == (rear + 1) % capacity; }
    bool isEmpty() const { return front == -1; }

    bool enqueue(const Patient& p) {
        if (isFull()) return false;
        if (isEmpty()) { front = rear = 0; arr[rear] = p; return true; }
        rear = (rear + 1) % capacity;
        arr[rear] = p;
        return true;
    }

    bool dequeue(Patient &out) {
        if (isEmpty()) return false;
        out = arr[front];
        if (front == rear) front = rear = -1;
        else front = (front + 1) % capacity;
        return true;
    }

    void display() {
        if (isEmpty()) { cout << "Circular Queue empty\n"; return; }
        cout << "\nCircular Emergency Queue:\n";
        int i = front;
        while (true) {
            cout << "ID: " << arr[i].PatientID << " | Name: " << arr[i].PatientName << "\n";
            if (i == rear) break;
            i = (i + 1) % capacity;
        }
    }
};

/* -------------------- PRIORITY QUEUE -------------------- */
struct PriNode {
    Patient data;
    int priority;
    PriNode* next;
    PriNode(const Patient& p, int pri): data(p), priority(pri), next(nullptr) {}
};

class PriorityEmergencyQueue {
private:
    PriNode* head;

public:
    PriorityEmergencyQueue(): head(nullptr) {}

    void enqueue(const Patient& p, int priority) {
        PriNode* node = new PriNode(p, priority);

        if (!head || head->priority < priority) {
            node->next = head;
            head = node;
            return;
        }
        PriNode* cur = head;
        while (cur->next && cur->next->priority >= priority)
            cur = cur->next;

        node->next = cur->next;
        cur->next = node;
    }

    bool dequeue(Patient &out) {
        if (!head) return false;
        PriNode* node = head;
        out = node->data;
        head = head->next;
        delete node;
        return true;
    }

    void display() {
        if (!head) { cout << "Priority Queue empty\n"; return; }
        cout << "\nPriority Emergency Queue (high → low):\n";
        PriNode* cur = head;
        while (cur) {
            cout << "Priority: " << cur->priority
                 << " | ID: " << cur->data.PatientID
                 << " | Name: " << cur->data.PatientName << "\n";
            cur = cur->next;
        }
    }
};

/* -------------------- POLYNOMIAL CLASS -------------------- */
class Polynomial {
public:
    vector<double> coeffs;

    Polynomial(const vector<double>& c): coeffs(c) {}

    double evaluate(double x) const {
        double result = 0, power = 1;
        for (double c : coeffs) {
            result += c * power;
            power *= x;
        }
        return result;
    }

    void print() const {
        for (int i = coeffs.size() - 1; i >= 0; i--) {
            cout << coeffs[i];
            if (i > 0) cout << "x^" << i << " + ";
        }
        cout << "\n";
    }
};

/* -------------------- POSTFIX EVALUATION -------------------- */
pair<bool, double> evaluatePostfix(const string& expr) {
    stringstream ss(expr);
    string token;
    stack<double> st;

    while (ss >> token) {
        if (isdigit(token[0])) st.push(stod(token));
        else {
            if (st.size() < 2) return {false, 0};
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            if (token == "+") st.push(a + b);
            else if (token == "-") st.push(a - b);
            else if (token == "*") st.push(a * b);
            else if (token == "/") st.push(a / b);
            else return {false, 0};
        }
    }
    return {true, st.top()};
}

/* -------------------- MANAGEMENT SYSTEM -------------------- */
class PatientManagementSystem {
private:
    PatientList list;
    UndoStack undo;
    CircularEmergencyQueue cqueue;
    PriorityEmergencyQueue pqueue;

public:
    PatientManagementSystem(int cap=5) : cqueue(cap) {}

    void addPatientRecord(const Patient& p) {
        list.insertPatient(p);
        undo.push(Action(ActionType::ADD, p));
        cout << "\nPatient added (ID " << p.PatientID << ").";
    }

    void deletePatientRecord(int id) {
        Patient* p = list.retrievePatient(id);
        if (!p) { cout << "\nPatient not found."; return; }

        undo.push(Action(ActionType::DELETE, *p));
        list.deletePatient(id);
        cout << "\nPatient deleted (ID " << id << ").";
    }

    void undoOperation() {
        if (undo.empty()) { cout << "\nNothing to undo."; return; }

        Action a = undo.pop();
        if (a.type == ActionType::ADD) {
            list.deletePatient(a.patientSnapshot.PatientID);
            cout << "\nUndo: Removed added patient.";
        } else {
            list.insertPatient(a.patientSnapshot);
            cout << "\nUndo: Restored deleted patient.";
        }
    }

    void displayAll() { list.displayAll(); }

    void enqueueCircular(Patient p) { 
        if (cqueue.enqueue(p)) cout << "\nAdded to circular queue.";
        else cout << "\nCircular queue full!";
    }

    void dequeueCircular() {
        Patient p;
        if (cqueue.dequeue(p)) cout << "\nDequeued: " << p.PatientName;
        else cout << "\nCircular queue empty!";
    }

    void showCircular() { cqueue.display(); }

    void enqueuePriority(Patient p, int pri) {
        pqueue.enqueue(p, pri);
        cout << "\nAdded to priority queue.";
    }

    void dequeuePriority() {
        Patient p;
        if (pqueue.dequeue(p)) cout << "\nDequeued (priority): " << p.PatientName;
        else cout << "\nPriority queue empty!";
    }

    void showPriority() { pqueue.display(); }
};

/* -------------------- MAIN FUNCTION -------------------- */
int main() {

    PatientManagementSystem sys;

    Patient a(101, "Alice", "01/11/2025", "Fever");
    Patient b(102, "Rohan", "02/11/2025", "Fracture");
    Patient c(103, "Meera", "02/11/2025", "BP Issue");

    sys.addPatientRecord(a);
    sys.addPatientRecord(b);
    sys.addPatientRecord(c);

    sys.displayAll();

    sys.deletePatientRecord(102);
    sys.displayAll();

    sys.undoOperation();
    sys.displayAll();

    sys.enqueueCircular(Patient(201,"Emergency1","03/11/2025","Head injury"));
    sys.enqueueCircular(Patient(202,"Emergency2","03/11/2025","Burns"));
    sys.showCircular();
    sys.dequeueCircular();
    sys.showCircular();

    sys.enqueuePriority(Patient(301,"Critical1","03/11/2025","Cardiac arrest"),10);
    sys.enqueuePriority(Patient(302,"Serious","03/11/2025","Bleeding"),8);
    sys.showPriority();
    sys.dequeuePriority();
    sys.showPriority();

    cout << "\n\nPROGRAM FINISHED. Press Enter to exit...";
   
}

