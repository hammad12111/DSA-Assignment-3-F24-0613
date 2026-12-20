// ============================================================
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 3
// Student Name : Muhammad Hammad
// Roll Number  : F24-0613
// RR = 13, T = 1, U = 3
// ============================================================
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const int RR = 13, T = 1, U = 3;
const string STUDENT_NAME = "Muhammad Hammad";
const string ROLL_NO = "F24-0613";

struct Record {
    string id, name, item, address;
    int priority;
};

void banner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof d, "%d-%m-%Y", lt);
    strftime(t, sizeof t, "%H:%M:%S", lt);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 3\n"
         << "Student Name : Muhammad Hammad\n"
         << "Roll Number  : F24-0613\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

void showRec(const Record& r) {
    cout << "[" << r.id << "] " << left << setw(18) << r.name << " | " << setw(26) << r.item
         << " | " << setw(18) << r.address << " | P" << r.priority << "\n";
}

// ---------- personalised data ----------
int genRecords(Record rec[]) {
    int N = 8 + (RR % 5);
    string names[12] = {STUDENT_NAME, "Ali Raza", "Sana Malik", "Usman Tariq", "Ayesha Khan", "Bilal Ahmed",
                        "Fatima Noor", "Hamza Iqbal", "Zainab Shah", "Imran Yousaf", "Maryam Sheikh", "Kamran Butt"};
    string items[12] = {"Chicken Karahi (Full)", "Zinger Burger Combo", "Chicken Biryani x2", "Beef Pulao",
                        "Large Pizza Fajita", "Chapli Kebab x4", "Club Sandwich + Fries", "Mutton Handi",
                        "Chicken Tikka Platter", "Fish Fry 1kg", "Pasta Alfredo", "BBQ Wrap x3"};
    string addr[12] = {"Haripur University", "Main Bazaar", "Sarai Saleh", "Khalabat Township", "Ghazi Road",
                       "Hattar Road", "Muhallah Pind Kalu", "Bus Stand Area", "Tarbela Road", "Sikandarpur",
                       "Dhamtour Road", "Mohri Sadiqabad"};
    for (int k = 1; k <= N; k++) {
        Record& r = rec[k - 1];
        r.id = to_string(RR * 100 + k);
        r.name = names[k - 1];
        r.item = items[k - 1];
        r.address = addr[k - 1];
        r.priority = ((k * (U + 2) + T) % 3) + 1;
    }
    return N;
}
Record makeVIP() {
    Record r;
    r.id = to_string(RR * 100 + 99);
    r.name = "Hina Qureshi (VIP)";
    r.item = "Family Deal Platter";
    r.address = "Haripur Cantt";
    r.priority = 1;
    return r;
}

// ================= PART 1 : QUEUE (linked list) =================
struct QNode { Record r; QNode* next; };
class Queue {
    QNode *frontP, *rearP; int sz;
public:
    Queue() : frontP(0), rearP(0), sz(0) {}
    ~Queue() { while (frontP) { QNode* t = frontP; frontP = frontP->next; delete t; } }
    bool isEmpty() { return frontP == 0; }
    int size() { return sz; }
    void enqueue(const Record& r) {
        QNode* n = new QNode{r, 0};
        if (rearP) rearP->next = n; else frontP = n;
        rearP = n; sz++;
    }
    bool dequeue(Record& out) {
        if (isEmpty()) return false;
        QNode* t = frontP; out = t->r; frontP = frontP->next;
        if (!frontP) rearP = 0;
        delete t; sz--; return true;
    }
    bool front(Record& out) { if (isEmpty()) return false; out = frontP->r; return true; }
    bool rear(Record& out) { if (isEmpty()) return false; out = rearP->r; return true; }
    void display() {
        if (isEmpty()) { cout << "Queue is EMPTY.\n"; return; }
        cout << "FRONT -> ";
        for (QNode* c = frontP; c; c = c->next) cout << c->r.id << " -> ";
        cout << "REAR  (size " << sz << ")\n";
    }
    void status() {
        Record f, r;
        if (front(f)) { rear(r); cout << "Front=" << f.id << "  Rear=" << r.id << "  Size=" << sz << "\n"; }
        else cout << "Front=none  Rear=none  Size=0\n";
    }
};

void part1() {
    cout << "\n===== PART 1: QUEUE USING LINKED LIST (FIFO) =====\n";
    Record rec[20]; int N = genRecords(rec);
    Queue q;
    for (int i = 0; i < N; i++) q.enqueue(rec[i]);
    cout << "Enqueued " << N << " records in original order (" << rec[0].id << " to " << rec[N - 1].id << ")\n";
    q.display();
    cout << "\n-- Dequeue first three records --\n";
    for (int i = 1; i <= 3; i++) {
        Record r; q.dequeue(r);
        cout << "Dequeue #" << i << ": " << r.id << " (" << r.name << ")  ->  ";
        q.status();
    }
    cout << "\n-- Serve remaining records until empty --\nServed: ";
    while (!q.isEmpty()) { Record r; q.dequeue(r); cout << r.id << " "; }
    cout << "\n";
    q.status();
    cout << "isEmpty() = " << (q.isEmpty() ? "true" : "false") << "\n";
    Record r;
    if (!q.dequeue(r)) cout << "Dequeue on EMPTY queue -> Underflow: queue is empty, nothing to remove.\n";
}

// ================= PART 2 : PRIORITY QUEUE (sorted linked list) =================
class PriorityQueue {
    QNode* head; int sz;
public:
    PriorityQueue() : head(0), sz(0) {}
    ~PriorityQueue() { while (head) { QNode* t = head; head = head->next; delete t; } }
    bool isEmpty() { return head == 0; }
    // new node goes AFTER every node whose priority <= its own  => FIFO among equals
    void insert(const Record& r) {
        QNode* n = new QNode{r, 0};
        if (!head || r.priority < head->r.priority) { n->next = head; head = n; }
        else {
            QNode* c = head;
            while (c->next && c->next->r.priority <= r.priority) c = c->next;
            n->next = c->next; c->next = n;
        }
        sz++;
    }
    bool serve(Record& out) {
        if (!head) return false;
        QNode* t = head; out = t->r; head = head->next; delete t; sz--; return true;
    }
    void display() {
        cout << " HEAD -> ";
        for (QNode* c = head; c; c = c->next) cout << c->r.id << "(P" << c->r.priority << ") -> ";
        cout << "NULL\n";
    }
};

void part2(int limit = -1) {
    Record rec[20]; int N = genRecords(rec);
    PriorityQueue pq;
    if (limit < 0) cout << "\n===== PART 2: PRIORITY QUEUE (SORTED LINKED LIST) =====\n";
    int n = (limit < 0) ? N : limit;
    for (int i = 0; i < n; i++) {
        pq.insert(rec[i]);
        cout << "Insert " << rec[i].id << " (P" << rec[i].priority << "):";
        pq.display();
    }
    if (limit >= 0) return;
    cout << "\n-- Serve all records one at a time --\nSERVING ORDER: ";
    while (!pq.isEmpty()) {
        Record r; pq.serve(r);
        cout << r.id << "(P" << r.priority << ") ";
    }
    cout << "\n";
}

// ================= PART 3 : DEQUE (doubly linked list) =================
struct DNode { Record r; DNode *prev, *next; };
class Deque {
    DNode *head, *tail;
public:
    Deque() : head(0), tail(0) {}
    ~Deque() { while (head) { DNode* t = head; head = head->next; delete t; } }
    bool isEmpty() { return head == 0; }
    void insertFront(const Record& r) {
        DNode* n = new DNode{r, 0, head};
        if (head) head->prev = n; else tail = n;
        head = n;
    }
    void insertRear(const Record& r) {
        DNode* n = new DNode{r, tail, 0};
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    bool deleteFront(Record& out) {
        if (!head) return false;
        DNode* t = head; out = t->r; head = head->next;
        if (head) head->prev = 0; else tail = 0;
        delete t; return true;
    }
    bool deleteRear(Record& out) {
        if (!tail) return false;
        DNode* t = tail; out = t->r; tail = tail->prev;
        if (tail) tail->next = 0; else head = 0;
        delete t; return true;
    }
    void display() {
        cout << "FRONT ";
        for (DNode* c = head; c; c = c->next) cout << c->r.id << (c->next ? " <-> " : "");
        cout << " REAR\n";
    }
};

void part3() {
    cout << "\n===== PART 3: DEQUE (DOUBLY LINKED LIST) =====\n";
    Record rec[20]; int N = genRecords(rec);
    Deque d;
    for (int i = 0; i < N; i++) { d.insertRear(rec[i]); cout << "insertRear(" << rec[i].id << "):  "; d.display(); }
    Record vip = makeVIP(), r;
    d.insertFront(vip); cout << "insertFront(" << vip.id << "): "; d.display();
    d.deleteRear(r);    cout << "deleteRear() -> " << r.id << ": "; d.display();
    d.deleteFront(r);   cout << "deleteFront() -> " << r.id << ": "; d.display();
}

// ================= PART 4 : SEARCHING =================
void sortById(Record a[], int n) {            // insertion sort (own implementation)
    for (int i = 1; i < n; i++) {
        Record key = a[i]; int j = i - 1;
        while (j >= 0 && a[j].id > key.id) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}
int linearSearch(Record a[], int n, const string& key, int& cmp) {
    cmp = 0;
    for (int i = 0; i < n; i++) { cmp++; if (a[i].id == key) return i; }
    return -1;
}
int binarySearch(Record a[], int n, const string& key, int& cmp) {
    int low = 0, high = n - 1; cmp = 0; int iter = 1;
    while (low <= high) {
        int mid = (low + high) / 2; cmp++;
        cout << "  Iteration " << iter++ << ": low=" << low << " mid=" << mid << " high=" << high
             << "  (a[mid].id = " << a[mid].id << ")\n";
        if (a[mid].id == key) return mid;
        if (a[mid].id < key) low = mid + 1; else high = mid - 1;
    }
    cout << "  Loop ended: low=" << low << " > high=" << high << "\n";
    return -1;
}
void part4() {
    cout << "\n===== PART 4: LINEAR AND BINARY SEARCH =====\n";
    Record rec[20]; int N = genRecords(rec);
    string existing = to_string(RR * 100 + ((RR % N) + 1));
    string missing = to_string(RR * 100);
    cout << "N = " << N << ", Existing SearchID = " << existing << ", MissingID = " << missing << "\n";
    cout << "\n-- A. LINEAR SEARCH (unsorted array) --\n";
    string keys[2] = {existing, missing};
    for (int i = 0; i < 2; i++) {
        int cmp; int p = linearSearch(rec, N, keys[i], cmp);
        cout << "Search " << keys[i] << ": " << (p >= 0 ? "FOUND at index " + to_string(p) : string("NOT FOUND"))
             << " | comparisons = " << cmp << "\n";
    }
    cout << "\n-- B. BINARY SEARCH (array sorted by ID) --\n";
    sortById(rec, N);
    cout << "Sorted IDs: ";
    for (int i = 0; i < N; i++) cout << rec[i].id << " ";
    cout << "\n";
    for (int i = 0; i < 2; i++) {
        cout << "\nBinary search for " << keys[i] << ":\n";
        int cmp; int p = binarySearch(rec, N, keys[i], cmp);
        cout << "Result: " << (p >= 0 ? "FOUND at index " + to_string(p) : string("NOT FOUND"))
             << " | comparisons = " << cmp << "\n";
    }
}

// ================= helper for hand-drawn diagram =================
void part5() {
    cout << "\n===== PART 5: PRIORITY QUEUE AFTER FIRST 4 INSERTIONS (for hand-drawn diagram) =====\n";
    part2(4);
    cout << "Draw this list by hand: head pointer -> each node (ID, priority, next link) -> NULL.\n";
}

int readChoice() {
    int c;
    if (!(cin >> c)) { cin.clear(); cin.ignore(10000, '\n'); return -1; }
    return c;
}

int main() {
    banner();
    int ch;
    do {
        cout << "\n=========== FOOD DELIVERY ORDER MANAGEMENT ===========\n"
             << "1. Part 1 - Queue (linked list)\n"
             << "2. Part 2 - Priority Queue (sorted linked list)\n"
             << "3. Part 3 - Deque\n"
             << "4. Part 4 - Linear & Binary Search\n"
             << "5. Part 5 - Show PQ after first 4 inserts (diagram help)\n"
             << "6. Run all parts\n"
             << "0. Exit\nChoice: ";
        ch = readChoice();
        if (ch >= 1 && ch <= 6) cout << "\n[ " << STUDENT_NAME << " | " << ROLL_NO << " | ASSIGNMENT 3 ]\n";
        switch (ch) {
            case 1: part1(); break;
            case 2: part2(); break;
            case 3: part3(); break;
            case 4: part4(); break;
            case 5: part5(); break;
            case 6: part1(); part2(); part3(); part4(); part5(); break;
            case 0: cout << "Goodbye.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
