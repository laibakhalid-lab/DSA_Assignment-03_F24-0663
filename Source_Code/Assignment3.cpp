// DSA Assignment 3 - Food Delivery Order Management (U = 3)
// No STL containers are used for the required data structures.
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------- Personal details (EDIT THESE) ----------
const string STUDENT_NAME = "Laiba Khalid";
const string ROLL_NO = "F24-0663";
const int RR = 63, T = 6, U = 3;
const int N = 8 + (RR % 5); // 11 records
const string VIP_ID = "6399";
const string SEARCH_ID = "63" + string(((RR % N) + 1) < 10 ? "0" : "") + to_string((RR % N) + 1); // 6309
const string MISSING_ID = "6300";

struct Order
{
    string id, customer, items, restaurant;
    int priority;
};

int priorityOf(int k) { return ((k * (U + 2) + T) % 3) + 1; }

void printOrder(const Order &o)
{
    cout << "[" << o.id << "] " << o.customer << " | " << o.items
         << " | " << o.restaurant << " | Priority " << o.priority;
}

void banner()
{
    time_t now = time(nullptr);
    tm *lt = localtime(&now);
    char d[20], t[20];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(t, sizeof(t), "%H:%M:%S", lt);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 3\n"
         << "Student Name : " << STUDENT_NAME << "\n"
         << "Roll Number  : " << ROLL_NO << "\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

Order records[12];
Order vipOrder;

void generateRecords()
{
    string names[12] = {STUDENT_NAME, "Ayesha Khan", "Bilal Ahmed", "Sana Malik", "Usman Tariq",
                        "Hira Fatima", "Zain Abbas", "Maryam Noor", "Hamza Ali", "Fatima Raza",
                        "Omar Siddiqui", "Nida Hassan"};
    string items[12] = {"Zinger Burger", "Chicken Biryani", "Beef Karahi", "Margherita Pizza",
                        "Chicken Tikka", "Club Sandwich", "Pasta Alfredo", "Shawarma Roll",
                        "Seekh Kebab", "Fish & Chips", "Daal Chawal", "Chapli Kabab"};
    string rest[12] = {"Burger Hub", "Biryani House", "Karahi Point", "Pizza Corner",
                       "Tikka Junction", "Cafe Fresh", "Pasta Pot", "Roll Express",
                       "Kebab Street", "Fry Shack", "Desi Dhaba", "Peshawari Grill"};
    for (int k = 1; k <= N; k++)
    {
        records[k - 1].id = "63" + string(k < 10 ? "0" : "") + to_string(k);
        records[k - 1].customer = names[k - 1];
        records[k - 1].items = items[k - 1];
        records[k - 1].restaurant = rest[k - 1];
        records[k - 1].priority = priorityOf(k);
    }
    vipOrder = {VIP_ID, "VIP Customer", "Family Platter", "Grand Kitchen", 1};
}

// ---------------- Singly linked node ----------------
struct Node
{
    Order data;
    Node *next;
};

// ---------------- Part 1: Queue (linked list) ----------------
class LQueue
{
    Node *f, *r;
    int n;

public:
    LQueue() : f(nullptr), r(nullptr), n(0) {}
    ~LQueue()
    {
        Order o;
        while (dequeue(o))
            ;
    }
    bool isEmpty() const { return f == nullptr; }
    int size() const { return n; }
    Node *front() const { return f; }
    Node *rear() const { return r; }
    void enqueue(const Order &o)
    {
        Node *x = new Node{o, nullptr};
        if (r)
            r->next = x;
        else
            f = x;
        r = x;
        n++;
    }
    bool dequeue(Order &out)
    {
        if (!f)
            return false;
        Node *t = f;
        out = t->data;
        f = f->next;
        if (!f)
            r = nullptr;
        delete t;
        n--;
        return true;
    }
    void display() const
    {
        if (!f)
        {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "FRONT -> \n";
        for (Node *c = f; c; c = c->next)
        {
            cout << "  ";
            printOrder(c->data);
            cout << "\n";
        }
        cout << "<- REAR\n";
    }
};

void part1()
{
    cout << "\n=== PART 1: QUEUE USING LINKED LIST ===\n";
    LQueue q;
    for (int i = 0; i < N; i++)
    {
        q.enqueue(records[i]);
        cout << "enqueue: ";
        printOrder(records[i]);
        cout << "\n";
    }
    cout << "\nComplete queue (size " << q.size() << "):\n";
    q.display();
    Order o;
    for (int i = 1; i <= 3; i++)
    {
        q.dequeue(o);
        cout << "\nDequeue #" << i << " removed: ";
        printOrder(o);
        cout << "\n";
        cout << "  Front: ";
        printOrder(q.front()->data);
        cout << "\n";
        cout << "  Rear : ";
        printOrder(q.rear()->data);
        cout << "\n";
        cout << "  Size : " << q.size() << "\n";
    }
    cout << "\nEmptying the queue...\n";
    while (!q.isEmpty())
    {
        q.dequeue(o);
        cout << "  served: ";
        printOrder(o);
        cout << "\n";
    }
    cout << "isEmpty() = " << (q.isEmpty() ? "true" : "false") << ", size = " << q.size() << "\n";
    cout << "Attempting dequeue on empty queue: ";
    if (!q.dequeue(o))
        cout << "UNDERFLOW - queue is empty, nothing to dequeue.\n";
}

// ---------------- Part 2: Priority queue (sorted linked list) ----------------
class PQueue
{
    Node *head;
    int n;

public:
    PQueue() : head(nullptr), n(0) {}
    ~PQueue()
    {
        Order o;
        while (removeFirst(o))
            ;
    }
    bool isEmpty() const { return head == nullptr; }
    // Equal priorities go AFTER existing equals (<=), so earlier arrivals are served first.
    void insert(const Order &o)
    {
        Node *x = new Node{o, nullptr};
        if (!head || o.priority < head->data.priority)
        {
            x->next = head;
            head = x;
        }
        else
        {
            Node *c = head;
            while (c->next && c->next->data.priority <= o.priority)
                c = c->next;
            x->next = c->next;
            c->next = x;
        }
        n++;
    }
    bool removeFirst(Order &out)
    {
        if (!head)
            return false;
        Node *t = head;
        out = t->data;
        head = head->next;
        delete t;
        n--;
        return true;
    }
    void display() const
    {
        cout << "HEAD -> ";
        for (Node *c = head; c; c = c->next)
            cout << "[" << c->data.id << " P" << c->data.priority << "] -> ";
        cout << "NULL\n";
    }
};

void part2()
{
    cout << "\n=== PART 2: PRIORITY QUEUE (SORTED LINKED LIST) ===\n";
    PQueue pq;
    for (int i = 0; i < N; i++)
    {
        pq.insert(records[i]);
        cout << "Inserted " << records[i].id << " (P" << records[i].priority << ")\n  ";
        pq.display();
    }
    cout << "\nServing order:\n";
    Order o;
    int s = 1;
    while (pq.removeFirst(o))
    {
        cout << "  " << s++ << ". ";
        printOrder(o);
        cout << "\n";
    }
}

// ---------------- Part 3: Deque (doubly linked list) ----------------
struct DNode
{
    Order data;
    DNode *prev, *next;
};

class Deque
{
    DNode *head, *tail;
    int n;

public:
    Deque() : head(nullptr), tail(nullptr), n(0) {}
    ~Deque()
    {
        while (head)
            deleteFront();
    }
    bool isEmpty() const { return n == 0; }
    void insertFront(const Order &o)
    {
        DNode *x = new DNode{o, nullptr, head};
        if (head)
            head->prev = x;
        else
            tail = x;
        head = x;
        n++;
    }
    void insertRear(const Order &o)
    {
        DNode *x = new DNode{o, tail, nullptr};
        if (tail)
            tail->next = x;
        else
            head = x;
        tail = x;
        n++;
    }
    bool deleteFront()
    {
        if (!head)
            return false;
        DNode *t = head;
        head = head->next;
        if (head)
            head->prev = nullptr;
        else
            tail = nullptr;
        delete t;
        n--;
        return true;
    }
    bool deleteRear()
    {
        if (!tail)
            return false;
        DNode *t = tail;
        tail = tail->prev;
        if (tail)
            tail->next = nullptr;
        else
            head = nullptr;
        delete t;
        n--;
        return true;
    }
    void display() const
    {
        cout << "FRONT <-> ";
        for (DNode *c = head; c; c = c->next)
            cout << "[" << c->data.id << " P" << c->data.priority << "] <-> ";
        cout << "REAR  (size " << n << ")\n";
    }
};

void part3()
{
    cout << "\n=== PART 3: DEQUE (DOUBLY LINKED LIST) ===\n";
    Deque d;
    for (int i = 0; i < N; i++)
    {
        d.insertRear(records[i]);
        cout << "insertRear " << records[i].id << "\n  ";
        d.display();
    }
    d.insertFront(vipOrder);
    cout << "\ninsertFront VIP " << vipOrder.id << "\n  ";
    d.display();
    cout << "\ndeleteRear (most recent original record " << records[N - 1].id << ")\n";
    d.deleteRear();
    cout << "  ";
    d.display();
    cout << "\ndeleteFront (removes VIP)\n";
    d.deleteFront();
    cout << "  ";
    d.display();
    cout << "\ninsertRear again " << records[N - 1].id << "\n";
    d.insertRear(records[N - 1]);
    cout << "  ";
    d.display();
}

// ---------------- Part 4: Searching ----------------
int linearSearch(Order a[], int n, const string &key, int &comps)
{
    comps = 0;
    for (int i = 0; i < n; i++)
    {
        comps++;
        if (a[i].id == key)
            return i;
    }
    return -1;
}

void insertionSortById(Order a[], int n)
{
    for (int i = 1; i < n; i++)
    {
        Order k = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].id > k.id)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = k;
    }
}

// One comparison counted per iteration (three-way compare of key against a[mid]).
int binarySearch(Order a[], int n, const string &key, int &comps)
{
    comps = 0;
    int low = 0, high = n - 1, iter = 0;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        comps++;
        cout << "  Iteration " << ++iter << ": low=" << low << " mid=" << mid << " high=" << high
             << "  (a[mid].id=" << a[mid].id << ")\n";
        if (a[mid].id == key)
            return mid;
        if (a[mid].id < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void part4()
{
    cout << "\n=== PART 4: LINEAR AND BINARY SEARCH ===\n";
    Order arr[12];
    for (int i = 0; i < N; i++)
        arr[i] = records[i];
    string keys[2] = {SEARCH_ID, MISSING_ID};
    int comps;

    cout << "\n-- A. Linear Search --\n";
    for (int i = 0; i < 2; i++)
    {
        int pos = linearSearch(arr, N, keys[i], comps);
        cout << "Search " << keys[i] << ": " << (pos >= 0 ? "FOUND" : "NOT FOUND");
        if (pos >= 0)
            cout << " at index " << pos;
        cout << " | comparisons = " << comps << "\n";
    }

    cout << "\n-- B. Binary Search (array sorted by ID) --\n";
    insertionSortById(arr, N);
    cout << "Sorted IDs: ";
    for (int i = 0; i < N; i++)
        cout << arr[i].id << " ";
    cout << "\n";
    for (int i = 0; i < 2; i++)
    {
        cout << "\nSearching " << keys[i] << ":\n";
        int pos = binarySearch(arr, N, keys[i], comps);
        cout << "Result: " << (pos >= 0 ? "FOUND" : "NOT FOUND");
        if (pos >= 0)
            cout << " at index " << pos;
        cout << " | comparisons = " << comps << "\n";
    }
}

int main()
{
    banner();
    generateRecords();
    cout << "System: Food Delivery Order Management | RR=" << RR << " T=" << T << " U=" << U
         << " N=" << N << "\n";
    int ch;
    do
    {
        cout << "\n----- MENU -----\n"
             << "1. Queue (linked list)\n2. Priority queue (sorted linked list)\n"
             << "3. Deque\n4. Linear & binary search\n5. Run all\n0. Exit\nChoice: ";
        if (!(cin >> ch))
            break;
        switch (ch)
        {
        case 1:
            part1();
            break;
        case 2:
            part2();
            break;
        case 3:
            part3();
            break;
        case 4:
            part4();
            break;
        case 5:
            part1();
            part2();
            part3();
            part4();
            break;
        case 0:
            cout << "Goodbye.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}