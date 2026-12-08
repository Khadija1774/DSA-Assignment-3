
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

// STUDENT AND ASSIGNMENT INFORMATION
const string STUDENT_NAME = "Khadija Batool";
const string ROLL_NUMBER = "F24-1774";

const int RR = 74;
const int T = 7;
const int U = 4;

const int N = 8 + (RR % 5);
// TICKET STRUCTURE
struct Ticket {
    string id;
    string name;
    string issue;
    int priority;
};

// ==========================================
// GENERATE PERSONALIZED TICKETS
void generateTickets(Ticket records[]) {

    string names[N] = {
        "Khadija Batool",
        "Ayesha Khan",
        "Fatima Ali",
        "Sara Ahmed",
        "Hassan Raza",
        "Ali Hamza",
        "Zainab Noor",
        "Usman Malik",
        "Maryam Shah",
        "Bilal Ahmad",
        "Hira Iqbal",
        "Ahmed Raza"
    };

    string issues[N] = {
        "WiFi not working",
        "Printer not responding",
        "Computer not starting",
        "Software installation",
        "Internet connection issue",
        "Keyboard not working",
        "Projector malfunction",
        "Email login problem",
        "Computer running slowly",
        "Network connection failure",
        "Operating system error",
        "Password reset request"
    };

    for (int k = 1; k <= N; k++) {

        records[k - 1].id = "74";

if (k < 10) {
    records[k - 1].id += "0";
}

records[k - 1].id += to_string(k);
        records[k - 1].name = names[k - 1];

        records[k - 1].issue = issues[k - 1];

        records[k - 1].priority =
            ((k * (U + 2) + T) % 3) + 1;
    }
}

// ==========================================
// DISPLAY TICKET
void displayTicket(Ticket t) {

    cout << "ID: " << t.id
         << " | Name: " << t.name
         << " | Issue: " << t.issue
         << " | Priority: " << t.priority
         << endl;
}

// ==========================================
// PROGRAM IDENTIFICATION BANNER

void displayBanner(int assignmentNumber) {

    time_t now = time(0);
    tm* localTime = localtime(&now);

    cout << "\n====================================================\n";
    cout << "          DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                 ASSIGNMENT "
         << assignmentNumber << endl;

    cout << "Student Name : " << STUDENT_NAME << endl;
    cout << "Roll Number  : " << ROLL_NUMBER << endl;

    cout << "Date         : "
         << put_time(localTime, "%d-%m-%Y") << endl;

    cout << "Time         : "
         << put_time(localTime, "%H:%M:%S") << endl;

    cout << "====================================================\n";
}

// ==========================================
// PART 1: QUEUE USING SINGLY LINKED LIST
struct QueueNode {

    Ticket data;
    QueueNode* next;

    QueueNode(Ticket t) {
        data = t;
        next = nullptr;
    }
};

class TicketQueue {

private:

    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:

    TicketQueue() {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    void enqueue(Ticket t) {

        QueueNode* newNode = new QueueNode(t);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        }
        else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;

        cout << "Enqueued: " << t.id << endl;
    }

    void dequeue() {

        if (isEmpty()) {
            cout << "Queue is empty. Cannot dequeue.\n";
            return;
        }

        QueueNode* temp = frontNode;

        cout << "Dequeued ticket: "
             << temp->data.id << endl;

        frontNode = frontNode->next;

        delete temp;

        count--;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
    }

    void front() {

        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Front ticket: "
             << frontNode->data.id << endl;
    }

    void displayRear() {

        if (isEmpty()) {
            cout << "Rear: None\n";
            return;
        }

        cout << "Rear ticket: "
             << rearNode->data.id << endl;
    }

    void display() {

        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        QueueNode* temp = frontNode;

        cout << "\nQUEUE CONTENTS:\n";

        while (temp != nullptr) {
            displayTicket(temp->data);
            temp = temp->next;
        }
    }

    int size() {
        return count;
    }

    void showStatus() {

        front();
        displayRear();

        cout << "Current queue size: "
             << size() << endl;
    }

    ~TicketQueue() {

        while (!isEmpty()) {
            dequeue();
        }
    }
};

// ==========================================
// PART 2: PRIORITY QUEUE USING SORTED
// SINGLY LINKED LIST
// ==========================================

struct PriorityNode {

    Ticket data;
    PriorityNode* next;

    PriorityNode(Ticket t) {
        data = t;
        next = nullptr;
    }
};

class PriorityQueue {

private:

    PriorityNode* head;

public:

    PriorityQueue() {
        head = nullptr;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    void insert(Ticket t) {

        PriorityNode* newNode = new PriorityNode(t);

        // Insert at beginning if higher priority
        if (head == nullptr ||
            t.priority < head->data.priority) {

            newNode->next = head;
            head = newNode;
        }
        else {

            PriorityNode* current = head;

            // <= preserves arrival order
            // for tickets with equal priority

            while (current->next != nullptr &&
                   current->next->data.priority
                   <= t.priority) {

                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }

        cout << "\nInserted ticket: " << t.id
             << " | Priority: " << t.priority << endl;
    }

    void display() {

        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }

        PriorityNode* temp = head;

        cout << "\nPRIORITY QUEUE:\n";

        while (temp != nullptr) {

            displayTicket(temp->data);

            temp = temp->next;
        }
    }

    void serve() {

        if (isEmpty()) {
            cout << "Priority queue is empty.\n";
            return;
        }

        PriorityNode* temp = head;

        cout << "Serving ticket: "
             << temp->data.id
             << " | Priority: "
             << temp->data.priority << endl;

        head = head->next;

        delete temp;
    }

    ~PriorityQueue() {

        while (!isEmpty()) {
            serve();
        }
    }
};

// ==========================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// ==========================================

struct DequeNode {

    Ticket data;

    DequeNode* next;
    DequeNode* prev;

    DequeNode(Ticket t) {

        data = t;
        next = nullptr;
        prev = nullptr;
    }
};

class TicketDeque {

private:

    DequeNode* frontNode;
    DequeNode* rearNode;

public:

    TicketDeque() {

        frontNode = nullptr;
        rearNode = nullptr;
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    void insertFront(Ticket t) {

        DequeNode* newNode = new DequeNode(t);

        if (isEmpty()) {

            frontNode = rearNode = newNode;
        }
        else {

            newNode->next = frontNode;

            frontNode->prev = newNode;

            frontNode = newNode;
        }

        cout << "Inserted at front: "
             << t.id << endl;
    }

    void insertRear(Ticket t) {

        DequeNode* newNode = new DequeNode(t);

        if (isEmpty()) {

            frontNode = rearNode = newNode;
        }
        else {

            rearNode->next = newNode;

            newNode->prev = rearNode;

            rearNode = newNode;
        }

        cout << "Inserted at rear: "
             << t.id << endl;
    }

    void deleteFront() {

        if (isEmpty()) {

            cout << "Deque is empty.\n";
            return;
        }

        DequeNode* temp = frontNode;

        cout << "Deleted from front: "
             << temp->data.id << endl;

        frontNode = frontNode->next;

        if (frontNode != nullptr) {
            frontNode->prev = nullptr;
        }
        else {
            rearNode = nullptr;
        }

        delete temp;
    }

    void deleteRear() {

        if (isEmpty()) {

            cout << "Deque is empty.\n";
            return;
        }

        DequeNode* temp = rearNode;

        cout << "Deleted from rear: "
             << temp->data.id << endl;

        rearNode = rearNode->prev;

        if (rearNode != nullptr) {
            rearNode->next = nullptr;
        }
        else {
            frontNode = nullptr;
        }

        delete temp;
    }

    void display() {

        if (isEmpty()) {

            cout << "Deque is empty.\n";
            return;
        }

        DequeNode* temp = frontNode;

        cout << "\nDEQUE CONTENTS:\n";

        while (temp != nullptr) {

            displayTicket(temp->data);

            temp = temp->next;
        }
    }

    ~TicketDeque() {

        while (!isEmpty()) {
            deleteFront();
        }
    }
};

// ==========================================
// PART 4: LINEAR SEARCH
// ==========================================

void linearSearch(Ticket records[], string target) {

    int comparisons = 0;
    bool found = false;

    cout << "\nSearching for: " << target << endl;

    for (int i = 0; i < N; i++) {

        comparisons++;

        cout << "Comparing with: "
             << records[i].id << endl;

        if (records[i].id == target) {

            found = true;

            cout << "Record found!\n";

            displayTicket(records[i]);

            break;
        }
    }

    if (!found) {
        cout << "Record not found.\n";
    }

    cout << "Total comparisons: "
         << comparisons << endl;
}

// ==========================================
// SORT ARRAY USING BUBBLE SORT
// ==========================================

void bubbleSort(Ticket records[]) {

    for (int i = 0; i < N - 1; i++) {

        for (int j = 0; j < N - i - 1; j++) {

            if (records[j].id > records[j + 1].id) {

                Ticket temp = records[j];

                records[j] = records[j + 1];

                records[j + 1] = temp;
            }
        }
    }

    cout << "\nArray sorted by Record ID.\n";
}

// ==========================================
// PART 4: BINARY SEARCH
// ==========================================

void binarySearch(Ticket records[], string target) {

    int low = 0;
    int high = N - 1;

    int comparisons = 0;
    bool found = false;

    cout << "\nSearching for: " << target << endl;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        cout << "\nLow = " << low
             << " | Mid = " << mid
             << " | High = " << high << endl;

        comparisons++;

        if (records[mid].id == target) {

            found = true;

            cout << "Record found!\n";
            displayTicket(records[mid]);

            break;
        }

        comparisons++;

        if (records[mid].id < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (!found) {
        cout << "Record not found.\n";
    }

    cout << "Total comparisons: "
         << comparisons << endl;
}
// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    displayBanner(3);

    Ticket records[N];

    generateTickets(records);

    // Generate VIP ticket
    Ticket VIP;

    VIP.id = "7499";
    VIP.name = "VIP Support Request";
    VIP.issue = "Urgent IT system failure";
    VIP.priority = 1;

    string existingID = "7403";
    string missingID = "7400";

    cout << "\nPERSONALIZED INFORMATION\n";

    cout << "RR = " << RR << endl;
    cout << "T = " << T << endl;
    cout << "U = " << U << endl;
    cout << "Total records = " << N << endl;

    cout << "\nGENERATED TICKETS\n";

    for (int i = 0; i < N; i++) {
        displayTicket(records[i]);
    }

    cout << "\nVIP TICKET\n";
    displayTicket(VIP);

    // ======================================
    // PART 1: QUEUE
    // ======================================

    cout << "\n\n========== PART 1: QUEUE ==========\n";

    TicketQueue q;

    for (int i = 0; i < N; i++) {
        q.enqueue(records[i]);
    }

    q.display();

    for (int i = 0; i < 3; i++) {

        cout << "\nAfter Dequeue " << i + 1 << endl;

        q.dequeue();

        q.showStatus();
    }

    cout << "\nRemaining queue:\n";
    q.display();

    // Empty queue demonstration
    cout << "\nEmpty Queue Demonstration\n";

    while (!q.isEmpty()) {
        q.dequeue();
    }

    q.dequeue();

    // ======================================
    // PART 2: PRIORITY QUEUE
    // ======================================

    cout << "\n\n========== PART 2: PRIORITY QUEUE ==========\n";

    PriorityQueue pq;

    for (int i = 0; i < N; i++) {

        pq.insert(records[i]);

        pq.display();
    }

    cout << "\nInserting VIP ticket\n";

    pq.insert(VIP);
    pq.display();

    cout << "\nSERVING ALL TICKETS\n";

    while (!pq.isEmpty()) {
        pq.serve();
    }

    // ======================================
    // PART 3: DEQUE
    // ======================================

    cout << "\n\n========== PART 3: DEQUE ==========\n";

    TicketDeque dq;

    for (int i = 0; i < N; i++) {

        dq.insertRear(records[i]);

        dq.display();
    }

    cout << "\nInsert VIP at front\n";

    dq.insertFront(VIP);
    dq.display();

    cout << "\nDelete most recently arrived original ticket\n";

    dq.deleteRear();
    dq.display();

    cout << "\nDemonstrating deletion from front\n";

    dq.deleteFront();
    dq.display();

    cout << "\nDemonstrating insertion at front\n";

    dq.insertFront(VIP);
    dq.display();

    cout << "\nDemonstrating insertion at rear\n";

    dq.insertRear(records[11]);
    dq.display();

    cout << "\nDemonstrating deletion from rear\n";

    dq.deleteRear();
    dq.display();

    // ======================================
    // PART 4A: LINEAR SEARCH
    // ======================================

    cout << "\n\n========== PART 4A: LINEAR SEARCH ==========\n";

    linearSearch(records, existingID);

    linearSearch(records, missingID);

    // ======================================
    // PART 4B: BINARY SEARCH
    // ======================================


    cout << "\n\n========== PART 4B: BINARY SEARCH ==========\n";

    bubbleSort(records);

    cout << "\nSORTED ARRAY\n";

    for (int i = 0; i < N; i++) {
        displayTicket(records[i]);
    }

    binarySearch(records, existingID);

    binarySearch(records, missingID);
    return 0;
}
