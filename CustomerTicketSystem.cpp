// PARNEET KAUR(2401360010)-LAB ASSIGNMENT
#include <bits/stdc++.h>
using namespace std;

/* --- Ticket ADT --- */
class Ticket {
public:
    int ticketID;
    string customerName;
    string issueDescription;
    int priority; // 1 = urgent, 2 = normal
    Ticket* next;

    Ticket(int id, string name, string issue, int pr) {
        ticketID = id;
        customerName = name;
        issueDescription = issue;
        priority = pr;
        next = nullptr;
    }
};

/* --- Singly Linked List --- */
class TicketList {
public:
    Ticket* head = nullptr;

    void insertTicket(Ticket* newTicket) {
        if (!head) head = newTicket;
        else {
            Ticket* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newTicket;
        }
        cout << "Ticket inserted successfully!\n";
    }

    // Delete ticket by ID
    Ticket* deleteTicket(int id) {
        if (!head) return nullptr;

        if (head->ticketID == id) {
            Ticket* temp = head;
            head = head->next;
            return temp;
        }

        Ticket* prev = nullptr;
        Ticket* curr = head;
        while (curr && curr->ticketID != id) {
            prev = curr;
            curr = curr->next;
        }

        if (!curr) return nullptr;
        prev->next = curr->next;
        return curr;
    }

    // Retrieve ticket by ID
    Ticket* retrieveTicket(int id) {
        Ticket* temp = head;
        while (temp) {
            if (temp->ticketID == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    // Display all tickets
    void displayTickets() {
        if (!head) {
            cout << "No tickets available.\n";
            return;
        }
        Ticket* temp = head;
        cout << "Current Ticket List:\n";
        while (temp) {
            cout << "ID: " << temp->ticketID
                 << " | Name: " << temp->customerName
                 << " | Priority: " << temp->priority
                 << " | Issue: " << temp->issueDescription << "\n";
            temp = temp->next;
        }
    }
};

/* --- Stack for Undo Operations --- */
class UndoStack {
public:
    stack<Ticket*> st;

    void push(Ticket* t) {
        st.push(t);
    }
    Ticket* pop() {
        if (st.empty()) return nullptr;
        Ticket* t = st.top();
        st.pop();
        return t;
    }
    bool isEmpty() {
        return st.empty();
    }
};

/* --- Priority Queue (Urgent Tickets First) --- */
class TicketPriorityQueue {
public:
    struct Compare {
        bool operator()(Ticket* a, Ticket* b) {
            return a->priority > b->priority;
        }
    };

    priority_queue<Ticket*, vector<Ticket*>, Compare> pq;

    void addTicket(Ticket* t) {
        pq.push(t);
    }

    void processTickets() {
        cout << "Processing tickets by priority:\n";
        while (!pq.empty()) {
            Ticket* t = pq.top();
            pq.pop();
            cout << "Processing Ticket ID: " << t->ticketID
                 << " | Priority: " << t->priority
                 << " | Issue: " << t->issueDescription << "\n";
        }
    }
};

/* --- Circular Queue (Round-Robin) --- */
class CircularQueue {
public:
    int size, front, rear, count;
    vector<Ticket*> queue;

    CircularQueue(int s) {
        size = s;
        queue.resize(s);
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(Ticket* t) {
        if (isFull()) {
            cout << "Queue is full!\n";
            return;
        }
        rear = (rear + 1) % size;
        queue[rear] = t;
        count++;
    }

    Ticket* dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return nullptr;
        }
        Ticket* t = queue[front];
        front = (front + 1) % size;
        count--;
        return t;
    }

    bool isFull() {
        return count == size;
    }

    bool isEmpty() {
        return count == 0;
    }

    void processRoundRobin() {
        cout << "Round-Robin Ticket Processing:\n";
        while (!isEmpty()) {
            Ticket* t = dequeue();
            cout << "Processing Ticket ID: " << t->ticketID
                 << " | Customer: " << t->customerName << "\n";
        }
    }
};

/* --- Polynomial Linked List (Billing History) --- */
class Term {
public:
    int coeff, exp;
    Term* next;
    Term(int c, int e) {
        coeff = c;
        exp = e;
        next = nullptr;
    }
};

class Polynomial {
public:
    Term* head = nullptr;

    void insertTerm(int c, int e) {
        Term* newTerm = new Term(c, e);
        if (!head) head = newTerm;
        else {
            Term* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newTerm;
        }
    }

    bool compare(Polynomial& p2) {
        Term* t1 = head;
        Term* t2 = p2.head;
        while (t1 && t2) {
            if (t1->coeff != t2->coeff || t1->exp != t2->exp)
                return false;
            t1 = t1->next;
            t2 = t2->next;
        }
        return t1 == nullptr && t2 == nullptr;
    }
};

/* --- Main Customer Support System --- */
int main() {
    TicketList ticketList;
    UndoStack undoStack;
    TicketPriorityQueue pq;
    CircularQueue cq(5);

    while (true) {
        cout << "\n=== CUSTOMER SUPPORT SYSTEM MENU ===\n";
        cout << "1. Add Ticket\n";
        cout << "2. Delete Ticket\n";
        cout << "3. Retrieve Ticket\n";
        cout << "4. Undo Last Operation\n";
        cout << "5. Process Priority Tickets\n";
        cout << "6. Round Robin Processing\n";
        cout << "7. Compare Billing Records\n";
        cout << "8. Display All Tickets\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: {
                int id, pr;
                string name, issue;

                cout << "Enter Ticket ID: ";
                cin >> id;
                cin.ignore();

                cout << "Enter Customer Name: ";
                getline(cin, name);

                cout << "Enter Issue Description: ";
                getline(cin, issue);

                cout << "Enter Priority (1=Urgent, 2=Normal): ";
                cin >> pr;

                Ticket* t = new Ticket(id, name, issue, pr);

                ticketList.insertTicket(t);
                undoStack.push(t);
                pq.addTicket(t);
                cq.enqueue(t);
                break;
            }

            case 2: {
                int delId;
                cout << "Enter Ticket ID to delete: ";
                cin >> delId;

                Ticket* deleted = ticketList.deleteTicket(delId);
                if (deleted) {
                    cout << "Deleted Ticket ID: " << deleted->ticketID << "\n";
                    undoStack.push(deleted);
                } else {
                    cout << "Ticket not found!\n";
                }
                break;
            }

            case 3: {
                int rid;
                cout << "Enter Ticket ID to retrieve: ";
                cin >> rid;

                Ticket* found = ticketList.retrieveTicket(rid);
                if (found)
                    cout << "Ticket Found: " << found->customerName
                         << " | Issue: " << found->issueDescription << "\n";
                else
                    cout << "Ticket not found!\n";
                break;
            }

            case 4: {
                if (!undoStack.isEmpty()) {
                    Ticket* last = undoStack.pop();
                    ticketList.deleteTicket(last->ticketID);
                    cout << "Undo successful for Ticket ID: " << last->ticketID << "\n";
                } else cout << "No operations to undo.\n";
                break;
            }

            case 5:
                pq.processTickets();
                break;

            case 6:
                cq.processRoundRobin();
                break;

            case 7: {
                Polynomial p1, p2;
                int c, e;

                cout << "Enter first billing record (3 terms):\n";
                for (int i = 0; i < 3; i++) {
                    cout << "Coeff: "; cin >> c;
                    cout << "Exp: "; cin >> e;
                    p1.insertTerm(c, e);
                }

                cout << "Enter second billing record (3 terms):\n";
                for (int i = 0; i < 3; i++) {
                    cout << "Coeff: "; cin >> c;
                    cout << "Exp: "; cin >> e;
                    p2.insertTerm(c, e);
                }

                if (p1.compare(p2))
                    cout << "Billing records are identical!\n";
                else
                    cout << "Billing records differ.\n";

                break;
            }

            case 8:
                ticketList.displayTickets();
                break;

            case 9:
                cout << "Exiting system. Goodbye!\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}
