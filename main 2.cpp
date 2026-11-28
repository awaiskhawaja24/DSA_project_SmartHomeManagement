/*
 * ============================================================================
 *  HOLIDAY HOME MANAGEMENT SYSTEM
 *  CS2003 - Data Structures & Business Applications (Capstone Project)
 * ----------------------------------------------------------------------------
 *  Business problem:
 *    A holiday-home company lists many apartments, takes bookings, must clean
 *    after every guest, must fix maintenance problems, and wants to know
 *    "How many apartments do we list? How much revenue did we make? Are we
 *    actually profitable?"
 *
 *  What the user can do (all data is typed in by the user at run time):
 *    - Add / list apartments           - Make / cancel / undo / check-out bookings
 *    - Cleaning queue                  - Maintenance requests by urgency
 *    - Revenue + expense + profit report (can be exported to a text file)
 *    - Road network between apartments (cleaner / technician travel)
 *    - Search, sort and benchmark
 *
 *  DATA STRUCTURES USED (one line each - see README.md for the full reason)
 *    Module 1  Dynamic Array ......... apartments list            (own template)
 *              Doubly Linked List .... booking history            (BookingList)
 *              Singly Linked List .... adjacency list, stack, queue
 *              Stack ................. undo last booking
 *              Queue ................. cleaning tasks (first come, first served)
 *    Module 2  BST ................... apartments indexed by price
 *              AVL Tree .............. bookings indexed by booking id
 *              Min-Heap / Priority Q . maintenance urgency + Dijkstra + Prim
 *              Max-Heap .............. top earning apartments
 *    Module 3  Graph (adj. list) ..... road map, BFS, DFS
 *              Dijkstra .............. shortest route office -> apartment
 *              Prim + Kruskal ........ cheapest road network (MST)
 *    Module 4  Linear search ......... by location / guest name
 *              Binary search ......... apartment by id (loop + recursive)
 *              5 sorts + benchmark ... bubble, selection, insertion, merge, quick
 *              Recursion ............. merge/quick sort, binary search, DFS,
 *                                      tree traversals, revenue sum, path print
 *
 * ============================================================================
 */

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <functional>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cmath>
#include <ctime>
using namespace std;

// ----------------------------------------------------------------------------
//  Business constants (change these to test "what-if" scenarios)
// ----------------------------------------------------------------------------
const int    MAX_APARTMENTS      = 99;      
const int    MAX_NODES           = 100;
const int    DAYS_IN_YEAR        = 365;
const double CLEANING_BASE_COST  = 1500;    
const double KM_RATE             = 25;       
const int    LONG_STAY_NIGHTS    = 7;      
const double LONG_STAY_DISCOUNT  = 0.10;     
const double INF                 = 1e18;

// ----------------------------------------------------------------------------
//  Small helpers (input + printing)
// ----------------------------------------------------------------------------
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput closed. Goodbye!\n"; exit(0); }
    return s;
}
string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
string readText(const string& prompt) {
    while (true) {
        string s = trim(readLine(prompt));
        if (!s.empty()) return s;
        cout << "  Please type something.\n";
    }
}
int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        string s = trim(readLine(prompt));
        try {
            size_t used = 0;
            int v = stoi(s, &used);
            if (used == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {}
        cout << "  Enter a whole number from " << lo << " to " << hi << ".\n";
    }
}
double readDouble(const string& prompt, double lo, double hi) {
    while (true) {
        string s = trim(readLine(prompt));
        try {
            size_t used = 0;
            double v = stod(s, &used);
            if (used == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {}
        cout << "  Enter a number from " << lo << " to " << hi << ".\n";
    }
}
bool askYesNo(const string& prompt) {
    while (true) {
        string s = trim(readLine(prompt + " (y/n): "));
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
    }
}
string lower(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}
bool containsText(const string& whole, const string& part) {
    return lower(whole).find(lower(part)) != string::npos;
}
string fit(const string& s, size_t w) {             
    return s.size() <= w ? s : s.substr(0, w - 1) + ".";
}
string money(double v) {                            
    long long x = (long long)(v + (v >= 0 ? 0.5 : -0.5));
    bool neg = x < 0;
    if (neg) x = -x;
    string s = to_string(x);
    for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, ",");
    return string(neg ? "-Rs " : "Rs ") + s;
}
void title(const string& t) { cout << "\n--- " << t << " ---\n"; }
void line(ostream& out, int n = 78) { out << string(n, '-') << "\n"; }

// ============================================================================
//  MODULE 1 : LINEAR STRUCTURES
// ============================================================================

// ---- Dynamic array: grows by doubling when it becomes full -----------------
template <typename T>
class DynamicArray {
    T* data;
    int count, capacity;
    void grow() {
        capacity *= 2;
        T* bigger = new T[capacity];
        for (int i = 0; i < count; i++) bigger[i] = data[i];
        delete[] data;
        data = bigger;
    }
public:
    DynamicArray() : data(new T[4]), count(0), capacity(4) {}
    DynamicArray(const DynamicArray& o) : data(new T[o.capacity]), count(o.count), capacity(o.capacity) {
        for (int i = 0; i < count; i++) data[i] = o.data[i];
    }
    DynamicArray& operator=(const DynamicArray& o) {
        if (this != &o) {
            delete[] data;
            capacity = o.capacity; count = o.count;
            data = new T[capacity];
            for (int i = 0; i < count; i++) data[i] = o.data[i];
        }
        return *this;
    }
    ~DynamicArray() { delete[] data; }
    void push_back(const T& v) { if (count == capacity) grow(); data[count++] = v; }
    void pop_back() { if (count > 0) count--; }
    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }
    int size() const { return count; }
    bool empty() const { return count == 0; }
};

// ---- Stack (singly linked, LIFO) -------------------------------------------
template <typename T>
class Stack {
    struct Node { T val; Node* next; };
    Node* topNode;
    int count;
public:
    Stack() : topNode(nullptr), count(0) {}
    ~Stack() { while (!empty()) pop(); }
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    void push(const T& v) { topNode = new Node{v, topNode}; count++; }
    T pop() { Node* t = topNode; T v = t->val; topNode = t->next; delete t; count--; return v; }
    bool empty() const { return topNode == nullptr; }
    int size() const { return count; }
};

// ---- Queue (singly linked, FIFO) -------------------------------------------
template <typename T>
class Queue {
    struct Node { T val; Node* next; };
    Node *frontNode, *backNode;
    int count;
public:
    Queue() : frontNode(nullptr), backNode(nullptr), count(0) {}
    ~Queue() { while (!empty()) dequeue(); }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    void enqueue(const T& v) {
        Node* n = new Node{v, nullptr};
        if (backNode) backNode->next = n; else frontNode = n;
        backNode = n; count++;
    }
    T dequeue() {
        Node* t = frontNode; T v = t->val;
        frontNode = t->next;
        if (!frontNode) backNode = nullptr;
        delete t; count--; return v;
    }
    bool empty() const { return frontNode == nullptr; }
    int size() const { return count; }
    template <typename F> void forEach(F f) const { for (Node* n = frontNode; n; n = n->next) f(n->val); }
};

// ============================================================================
//  Business records
// ============================================================================
struct Apartment {
    int id = 0;
    string name, location, type;
    int bedrooms = 0;
    double pricePerNight = 0;
    int nightsBooked = 0;        
    double revenue = 0;          
    double expenses = 0;         
    bool needsCleaning = false;
    int openIssues = 0;         
    int lastCleanedDay = 0;      
    int cleaningCount = 0;       
    string lastRepair;           
    int lastRepairDay = 0;
    int repairCount = 0;         
};

enum BookingStatus { CONFIRMED, COMPLETED, CANCELLED };

struct Booking {
    int id = 0, aptId = 0;
    string guest;
    int startDay = 0, nights = 0;
    double total = 0;
    BookingStatus status = CONFIRMED;
};

struct CleaningTask { int aptId = 0, bookingId = 0; };

struct MaintRequest {
    int id = 0, aptId = 0;
    string issue;
    int priority = 3;            
    double estCost = 0;
};

string statusName(BookingStatus s) {
    return s == CONFIRMED ? "Confirmed" : (s == COMPLETED ? "Completed" : "Cancelled");
}
string priorityName(int p) { return p == 1 ? "Emergency" : (p == 2 ? "Important" : "Routine"); }


struct BookingNode {
    Booking data;
    BookingNode *prev, *next;
};

class BookingList {
    BookingNode *head, *tail;
    int count;
public:
    BookingList() : head(nullptr), tail(nullptr), count(0) {}
    ~BookingList() {
        while (head) { BookingNode* t = head; head = head->next; delete t; }
    }
    BookingList(const BookingList&) = delete;
    BookingList& operator=(const BookingList&) = delete;

    Booking* append(const Booking& b) {              
        BookingNode* n = new BookingNode{b, tail, nullptr};
        if (tail) tail->next = n; else head = n;
        tail = n; count++;
        return &n->data;                            
    }
    BookingNode* first() const { return head; }
    BookingNode* last() const { return tail; }
    int size() const { return count; }
};

// ============================================================================
//  MODULE 4 (part) : SORTING ALGORITHMS (templates, work on any record type)
//  "less(a,b)" is true when a must come BEFORE b.
// ============================================================================
template <class T, class Less>
void bubbleSort(DynamicArray<T>& a, Less less) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
            if (less(a[j + 1], a[j])) { swap(a[j], a[j + 1]); swapped = true; }
        if (!swapped) break;
    }
}
template <class T, class Less>
void selectionSort(DynamicArray<T>& a, Less less) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) if (less(a[j], a[best])) best = j;
        if (best != i) swap(a[i], a[best]);
    }
}
template <class T, class Less>
void insertionSort(DynamicArray<T>& a, Less less) {
    for (int i = 1; i < a.size(); i++) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && less(key, a[j])) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}
template <class T, class Less>
void mergeRec(DynamicArray<T>& a, T* tmp, int lo, int hi, Less less) {   
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeRec(a, tmp, lo, mid, less);
    mergeRec(a, tmp, mid + 1, hi, less);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = less(a[j], a[i]) ? a[j++] : a[i++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}
template <class T, class Less>
void mergeSort(DynamicArray<T>& a, Less less) {
    if (a.size() < 2) return;
    T* tmp = new T[a.size()];
    mergeRec(a, tmp, 0, a.size() - 1, less);
    delete[] tmp;
}
template <class T, class Less>
void quickRec(DynamicArray<T>& a, int lo, int hi, Less less) {            
    if (lo >= hi) return;
    swap(a[(lo + hi) / 2], a[hi]);                    
    int p = lo;
    for (int i = lo; i < hi; i++)
        if (less(a[i], a[hi])) swap(a[i], a[p++]);
    swap(a[p], a[hi]);
    quickRec(a, lo, p - 1, less);
    quickRec(a, p + 1, hi, less);
}
template <class T, class Less>
void quickSort(DynamicArray<T>& a, Less less) { quickRec(a, 0, a.size() - 1, less); }

template <class T, class Less>
void runSort(int algo, DynamicArray<T>& a, Less less) {
    switch (algo) {
        case 1: bubbleSort(a, less);    break;
        case 2: selectionSort(a, less); break;
        case 3: insertionSort(a, less); break;
        case 4: mergeSort(a, less);     break;
        case 5: quickSort(a, less);     break;
    }
}
const char* ALGO_NAMES[] = {"", "Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort", "Quick Sort"};

// ============================================================================
//  MODULE 2 : HIERARCHICAL STRUCTURES
// ============================================================================

// ---- Heap (priority queue). before(x,y)==true means x goes nearer the top ---
//      Min-heap or max-heap is decided only by the comparison rule we pass in.
template <typename T, typename Before>
class Heap {
    DynamicArray<T> a;
    Before before;
    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (before(a[i], a[p])) { swap(a[i], a[p]); i = p; } else break;
        }
    }
    void siftDown(int i) {
        int n = a.size();
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, best = i;
            if (l < n && before(a[l], a[best])) best = l;
            if (r < n && before(a[r], a[best])) best = r;
            if (best == i) break;
            swap(a[i], a[best]);
            i = best;
        }
    }
public:
    void push(const T& v) { a.push_back(v); siftUp(a.size() - 1); }
    T pop() {
        T top = a[0];
        a[0] = a[a.size() - 1];
        a.pop_back();
        if (a.size() > 0) siftDown(0);
        return top;
    }
    bool empty() const { return a.empty(); }
    int size() const { return a.size(); }
};


struct MaintBefore {            
    bool operator()(const MaintRequest& x, const MaintRequest& y) const {
        if (x.priority != y.priority) return x.priority < y.priority;
        return x.id < y.id;     
    }
};
struct RevItem { int aptId = 0; double revenue = 0; };
struct RevBefore {             
    bool operator()(const RevItem& x, const RevItem& y) const { return x.revenue > y.revenue; }
};


struct BstNode {
    double price; int aptId;
    BstNode *left, *right;
};
class PriceBst {
    BstNode* root;
    BstNode* insert(BstNode* n, double price, int id) {         
        if (!n) return new BstNode{price, id, nullptr, nullptr};
        if (price < n->price) n->left = insert(n->left, price, id);
        else                  n->right = insert(n->right, price, id);   
        return n;
    }
    void inorder(BstNode* n, DynamicArray<int>& out) const {     
        if (!n) return;
        inorder(n->left, out); out.push_back(n->aptId); inorder(n->right, out);
    }
    void range(BstNode* n, double lo, double hi, DynamicArray<int>& out) const {
        if (!n) return;
        if (lo < n->price) range(n->left, lo, hi, out);
        if (n->price >= lo && n->price <= hi) out.push_back(n->aptId);
        if (hi >= n->price) range(n->right, lo, hi, out);
    }
    int height(BstNode* n) const { return n ? 1 + max(height(n->left), height(n->right)) : 0; }
    void destroy(BstNode* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }
public:
    PriceBst() : root(nullptr) {}
    ~PriceBst() { destroy(root); }
    PriceBst(const PriceBst&) = delete;
    PriceBst& operator=(const PriceBst&) = delete;
    void insert(double price, int id) { root = insert(root, price, id); }
    void sortedIds(DynamicArray<int>& out) const { inorder(root, out); }
    void idsBetween(double lo, double hi, DynamicArray<int>& out) const { range(root, lo, hi, out); }
    int height() const { return height(root); }
};

// ---- AVL tree: bookings indexed by booking id (self-balancing BST) ----------
//      Booking ids grow 1001,1002,1003... A plain BST would turn into a long
//      chain here; the AVL tree rotates to stay balanced -> search is O(log n).
struct AvlNode {
    Booking* b; int key, height;
    AvlNode *left, *right;
    AvlNode(Booking* bk) : b(bk), key(bk->id), height(1), left(nullptr), right(nullptr) {}
};
class AvlTree {
    AvlNode* root;
    static int h(AvlNode* n) { return n ? n->height : 0; }
    static void update(AvlNode* n) { n->height = 1 + max(h(n->left), h(n->right)); }
    static int balanceOf(AvlNode* n) { return n ? h(n->left) - h(n->right) : 0; }
    AvlNode* rotateRight(AvlNode* y) {
        AvlNode* x = y->left;
        y->left = x->right; x->right = y;
        update(y); update(x); rotations++;
        return x;
    }
    AvlNode* rotateLeft(AvlNode* x) {
        AvlNode* y = x->right;
        x->right = y->left; y->left = x;
        update(x); update(y); rotations++;
        return y;
    }
    AvlNode* insert(AvlNode* n, Booking* b) {                      
        if (!n) return new AvlNode(b);
        if (b->id < n->key) n->left = insert(n->left, b);
        else                n->right = insert(n->right, b);
        update(n);
        int bal = balanceOf(n);
        if (bal > 1  && b->id < n->left->key)  return rotateRight(n);                 
        if (bal < -1 && b->id > n->right->key) return rotateLeft(n);                 
        if (bal > 1  && b->id > n->left->key)  { n->left = rotateLeft(n->left); return rotateRight(n); }   
        if (bal < -1 && b->id < n->right->key) { n->right = rotateRight(n->right); return rotateLeft(n); } 
        return n;
    }
    void sideways(AvlNode* n, int depth) const {
        if (!n) return;
        sideways(n->right, depth + 1);
        cout << string(depth * 7, ' ') << n->key << " (h" << n->height << ")\n";
        sideways(n->left, depth + 1);
    }
    void destroy(AvlNode* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }
public:
    int rotations = 0;
    AvlTree() : root(nullptr) {}
    ~AvlTree() { destroy(root); }
    AvlTree(const AvlTree&) = delete;
    AvlTree& operator=(const AvlTree&) = delete;
    void insert(Booking* b) { root = insert(root, b); }
    Booking* find(int id) const {
        AvlNode* cur = root;
        while (cur) {
            if (id == cur->key) return cur->b;
            cur = id < cur->key ? cur->left : cur->right;
        }
        return nullptr;
    }
    int height() const { return h(root); }
    void print() const { sideways(root, 0); }
};

// ============================================================================
//  MODULE 3 : GRAPH  (node 0 = Main Office, nodes 1..N = apartments)
// ============================================================================
struct Edge { int to; double w; Edge* next; };          // singly linked adjacency list
struct EdgeRec { int u = 0, v = 0; double w = 0; };     // one road (for Prim / Kruskal)
struct PQItem { int node = 0; double d = 0; };

struct PQItemBefore { bool operator()(const PQItem& a, const PQItem& b) const { return a.d < b.d; } };
struct EdgeBefore   { bool operator()(const EdgeRec& a, const EdgeRec& b) const { return a.w < b.w; } };

class Graph {
    Edge* adj[MAX_NODES];
    bool  exists[MAX_NODES];
    int   n;                                   

    void setEdge(int u, int v, double w) {
        for (Edge* e = adj[u]; e; e = e->next) if (e->to == v) { e->w = w; return; }
        adj[u] = new Edge{v, w, adj[u]};
    }
    void dfsVisit(int u, bool seen[], DynamicArray<int>& order) const {     
        seen[u] = true;
        order.push_back(u);
        for (Edge* e = adj[u]; e; e = e->next)
            if (!seen[e->to]) dfsVisit(e->to, seen, order);
    }
    static int findSet(int p[], int x) {                 
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
public:
    Graph() : n(0) { for (int i = 0; i < MAX_NODES; i++) { adj[i] = nullptr; exists[i] = false; } }
    ~Graph() {
        for (int i = 0; i < MAX_NODES; i++) {
            Edge* e = adj[i];
            while (e) { Edge* t = e; e = e->next; delete t; }
        }
    }
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    void addNode(int id) { exists[id] = true; if (id + 1 > n) n = id + 1; }
    bool hasNode(int id) const { return id >= 0 && id < MAX_NODES && exists[id]; }
    int  limit() const { return n; }
    int  nodeCount() const { int c = 0; for (int i = 0; i < n; i++) if (exists[i]) c++; return c; }
    bool addRoad(int u, int v, double w) {
        if (u == v || !hasNode(u) || !hasNode(v)) return false;
        setEdge(u, v, w); setEdge(v, u, w);              
        return true;
    }
    const Edge* edgesOf(int u) const { return adj[u]; }

    // BFS: visits nodes level by level (level = number of road hops from src)
    void bfs(int src, DynamicArray<int>& order, DynamicArray<int>& level) const {
        bool seen[MAX_NODES] = {false};
        int lv[MAX_NODES] = {0};
        Queue<int> q;
        seen[src] = true; q.enqueue(src);
        while (!q.empty()) {
            int u = q.dequeue();
            order.push_back(u); level.push_back(lv[u]);
            for (Edge* e = adj[u]; e; e = e->next)
                if (!seen[e->to]) { seen[e->to] = true; lv[e->to] = lv[u] + 1; q.enqueue(e->to); }
        }
    }
    // DFS: goes as deep as possible before backing up
    void dfs(int src, DynamicArray<int>& order) const {
        bool seen[MAX_NODES] = {false};
        dfsVisit(src, seen, order);
    }
    // Dijkstra: shortest distance (km) from src to every node, min-heap based
    void dijkstra(int src, double dist[], int parent[]) const {
        for (int i = 0; i < MAX_NODES; i++) { dist[i] = INF; parent[i] = -1; }
        Heap<PQItem, PQItemBefore> pq;
        dist[src] = 0;
        pq.push({src, 0});
        while (!pq.empty()) {
            PQItem cur = pq.pop();
            if (cur.d > dist[cur.node]) continue;        // old, outdated entry
            for (Edge* e = adj[cur.node]; e; e = e->next) {
                double nd = cur.d + e->w;
                if (nd < dist[e->to]) { dist[e->to] = nd; parent[e->to] = cur.node; pq.push({e->to, nd}); }
            }
        }
    }
    // Prim: grow the tree from one node, always taking the cheapest edge out
    double prim(int start, DynamicArray<EdgeRec>& out) const {
        bool in[MAX_NODES] = {false};
        Heap<EdgeRec, EdgeBefore> pq;
        in[start] = true;
        for (Edge* e = adj[start]; e; e = e->next) pq.push({start, e->to, e->w});
        double total = 0;
        while (!pq.empty()) {
            EdgeRec r = pq.pop();
            if (in[r.v]) continue;
            in[r.v] = true; out.push_back(r); total += r.w;
            for (Edge* e = adj[r.v]; e; e = e->next) if (!in[e->to]) pq.push({r.v, e->to, e->w});
        }
        return total;
    }
    // Kruskal: sort all roads by length, add a road if it joins two separate groups
    double kruskal(DynamicArray<EdgeRec>& out) const {
        DynamicArray<EdgeRec> all;
        for (int u = 0; u < n; u++)
            for (Edge* e = adj[u]; e; e = e->next) if (u < e->to) all.push_back({u, e->to, e->w});
        mergeSort(all, [](const EdgeRec& a, const EdgeRec& b) { return a.w < b.w; });
        int parent[MAX_NODES];
        for (int i = 0; i < MAX_NODES; i++) parent[i] = i;
        double total = 0;
        for (int i = 0; i < all.size(); i++) {
            int a = findSet(parent, all[i].u), b = findSet(parent, all[i].v);
            if (a != b) { parent[a] = b; out.push_back(all[i]); total += all[i].w; }
        }
        return total;
    }
};

// ============================================================================
//  THE APPLICATION
// ============================================================================
class HolidayHomeSystem {
    DynamicArray<Apartment> apartments;                 // sorted by id (ids are 1,2,3...)
    BookingList bookings;                               // history, oldest -> newest
    AvlTree bookingIndex;                               
    PriceBst priceIndex;                                
    Stack<int> undoStack;                               
    Queue<CleaningTask> cleaningQueue;                 
    Heap<MaintRequest, MaintBefore> maintHeap;         
    Graph roads;

    int nextBookingId = 1001, nextMaintId = 1;
    double cleaningExpenses = 0, maintenanceExpenses = 0;
    int cleaningsDone = 0, maintDone = 0;

    // ------------------------------------------------------------------ lookup
    int findAptIndex(int id) const {                    // binary search (loop)
        int lo = 0, hi = apartments.size() - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (apartments[mid].id == id) return mid;
            if (apartments[mid].id < id) lo = mid + 1; else hi = mid - 1;
        }
        return -1;
    }
    int binarySearchRec(int id, int lo, int hi, int& steps) const {   // binary search (recursive)
        if (lo > hi) return -1;
        steps++;
        int mid = (lo + hi) / 2;
        if (apartments[mid].id == id) return mid;
        if (apartments[mid].id < id) return binarySearchRec(id, mid + 1, hi, steps);
        return binarySearchRec(id, lo, mid - 1, steps);
    }
    Apartment* findApt(int id) { int i = findAptIndex(id); return i < 0 ? nullptr : &apartments[i]; }
    string aptName(int id) { Apartment* a = findApt(id); return a ? a->name : "?"; }
    string nodeName(int node) { return node == 0 ? "Main Office" : aptName(node); }
    static string statusOf(const Apartment& a) {
        if (a.openIssues > 0) return "Under maintenance";
        if (a.needsCleaning) return "Needs cleaning";
        return "Available";
    }

    // ---------------------------------------------------------------- printing
    void printAptHeader() {
        cout << left << setw(4) << "ID" << setw(22) << "Name" << setw(15) << "Location"
             << setw(11) << "Type" << setw(5) << "Bed" << right << setw(14) << "Price/Night"
             << "  Status\n";
        line(cout, 84);
    }
    void printAptRow(const Apartment& a) {
        cout << left << setw(4) << a.id << setw(22) << fit(a.name, 21) << setw(15) << fit(a.location, 14)
             << setw(11) << fit(a.type, 10) << setw(5) << a.bedrooms << right << setw(14)
             << money(a.pricePerNight) << "  " << statusOf(a) << "\n";
    }
    void printBookingHeader() {
        cout << left << setw(6) << "ID" << setw(20) << "Apartment" << setw(16) << "Guest" << setw(13)
             << "Days" << right << setw(7) << "Nights" << setw(14) << "Total" << "  Status\n";
        line(cout, 84);
    }
    void printBookingRow(const Booking& b) {
        string days = "d" + to_string(b.startDay) + "-d" + to_string(b.startDay + b.nights - 1);
        cout << left << setw(6) << b.id << setw(20) << fit(aptName(b.aptId), 19) << setw(16) << fit(b.guest, 15)
             << setw(13) << days << right << setw(7) << b.nights << setw(14) << money(b.total)
             << "  " << statusName(b.status) << "\n";
    }
    void listApartmentsBrief() {
        printAptHeader();
        for (int i = 0; i < apartments.size(); i++) printAptRow(apartments[i]);
    }

    // ------------------------------------------------- recursive revenue total
    // mode 0 = booked (confirmed+completed), 1 = completed only, 2 = confirmed only
    double sumRevenueRec(BookingNode* n, int aptId, int mode) const {
        if (!n) return 0;                                           // base case
        const Booking& b = n->data;
        bool mine = (aptId == -1 || b.aptId == aptId);
        bool match = (mode == 0 && b.status != CANCELLED) ||
                     (mode == 1 && b.status == COMPLETED) ||
                     (mode == 2 && b.status == CONFIRMED);
        return (mine && match ? b.total : 0) + sumRevenueRec(n->next, aptId, mode);
    }
    int countStatusRec(BookingNode* n, BookingStatus s) const {
        return n ? (n->data.status == s ? 1 : 0) + countStatusRec(n->next, s) : 0;
    }

    // ----------------------------------------------------- business operations
    int addApartment(const string& name, const string& loc, const string& type, int beds,
                     double price, double distFromOffice) {
        Apartment a;
        a.id = apartments.size() + 1;
        a.name = name; a.location = loc; a.type = type; a.bedrooms = beds; a.pricePerNight = price;
        apartments.push_back(a);                    // 1) dynamic array
        priceIndex.insert(price, a.id);             // 2) BST by price
        roads.addNode(a.id);                        // 3) graph node
        roads.addRoad(0, a.id, distFromOffice);     //    road to the office
        return a.id;
    }
    bool hasOverlap(int aptId, int start, int nights) const {
        int end = start + nights;                   // [start, end)
        for (BookingNode* n = bookings.first(); n; n = n->next) {
            const Booking& b = n->data;
            if (b.aptId != aptId || b.status == CANCELLED) continue;
            if (start < b.startDay + b.nights && b.startDay < end) return true;
        }
        return false;
    }
    Booking* createBooking(int aptId, const string& guest, int start, int nights, string& err) {
        Apartment* a = findApt(aptId);
        if (!a) { err = "No such apartment."; return nullptr; }
        if (a->openIssues > 0) { err = "Apartment has unfinished maintenance - cannot be booked."; return nullptr; }
        if (start + nights - 1 > DAYS_IN_YEAR) { err = "Stay must finish before day 365."; return nullptr; }
        if (hasOverlap(aptId, start, nights)) { err = "Those dates overlap with another booking."; return nullptr; }
        double total = a->pricePerNight * nights;
        if (nights >= LONG_STAY_NIGHTS) total *= (1.0 - LONG_STAY_DISCOUNT);
        Booking b;
        b.id = nextBookingId++; b.aptId = aptId; b.guest = guest;
        b.startDay = start; b.nights = nights; b.total = total; b.status = CONFIRMED;
        Booking* stored = bookings.append(b);       // doubly linked list
        bookingIndex.insert(stored);                // AVL index
        undoStack.push(b.id);                       // stack (for undo)
        a->revenue += total; a->nightsBooked += nights;
        return stored;
    }
    bool cancelBooking(Booking* b) {
        if (!b || b->status != CONFIRMED) return false;
        b->status = CANCELLED;
        Apartment* a = findApt(b->aptId);
        a->revenue -= b->total; a->nightsBooked -= b->nights;
        return true;
    }
    double distanceFromOffice(int aptId) {
        double dist[MAX_NODES]; int parent[MAX_NODES];
        roads.dijkstra(0, dist, parent);
        return dist[aptId] >= INF ? 0 : dist[aptId];
    }
    void raiseMaintenance(int aptId, const string& issue, int priority, double cost) {
        MaintRequest r;
        r.id = nextMaintId++; r.aptId = aptId; r.issue = issue; r.priority = priority; r.estCost = cost;
        maintHeap.push(r);
        findApt(aptId)->openIssues++;
    }
    void printPathRec(int node, int parent[]) {                      // recursive path print
        if (parent[node] != -1) { printPathRec(parent[node], parent); cout << " -> "; }
        cout << nodeName(node);
    }

    // =========================================================== MENU 1: APARTMENTS
    void addApartmentMenu() {
        title("Add a new apartment");
        if (apartments.size() >= MAX_APARTMENTS) { cout << "Maximum apartments reached.\n"; return; }
        string name = readText("Apartment name        : ");
        string loc  = readText("Location / city       : ");
        string type = readText("Type (Villa/Flat/...) : ");
        int beds    = readInt("Bedrooms (1-10)       : ", 1, 10);
        double price = readDouble("Price per night (Rs)  : ", 1, 1000000);
        double dist  = readDouble("Distance from office (km): ", 0.1, 1000);
        int id = addApartment(name, loc, type, beds, price, dist);
        cout << "Saved! '" << name << "' listed with ID " << id << ". Total listed: " << apartments.size() << "\n";
    }
    void listByPrice() {
        title("Apartments sorted by price (BST in-order traversal)");
        DynamicArray<int> ids;
        priceIndex.sortedIds(ids);
        printAptHeader();
        for (int i = 0; i < ids.size(); i++) printAptRow(*findApt(ids[i]));
        cout << "(BST height = " << priceIndex.height() << " for " << apartments.size() << " apartments)\n";
    }
    void budgetSearch() {
        title("Find apartments within a budget (BST range search)");
        double lo = readDouble("Minimum price per night: ", 0, 1000000);
        double hi = readDouble("Maximum price per night: ", lo, 1000000);
        DynamicArray<int> ids;
        priceIndex.idsBetween(lo, hi, ids);
        if (ids.empty()) { cout << "No apartment in that range.\n"; return; }
        printAptHeader();
        for (int i = 0; i < ids.size(); i++) printAptRow(*findApt(ids[i]));
    }
    // Cleaning + maintenance condition of every apartment (open issues come out of a COPY of the heap)
    void printCondition(ostream& out) {
        out << "\nAPARTMENT CONDITION (cleaning & maintenance)\n";
        DynamicArray<MaintRequest> open;                       // pending repairs, most urgent first
        Heap<MaintRequest, MaintBefore> copy = maintHeap;
        while (!copy.empty()) open.push_back(copy.pop());
        int needClean = 0, withIssues = 0;
        for (int i = 0; i < apartments.size(); i++) {
            if (apartments[i].needsCleaning) needClean++;
            if (apartments[i].openIssues > 0) withIssues++;
        }
        out << "  " << needClean << " apartment(s) need cleaning, " << withIssues
            << " have open maintenance issues.\n";
        line(out, 79);
        for (int i = 0; i < apartments.size(); i++) {
            const Apartment& a = apartments[i];
            out << a.id << ". " << a.name << " (" << a.location << ")\n";
            out << "   Cleaning    : " << (a.needsCleaning ? "NEEDS CLEANING" : "Clean") << " | last cleaned: ";
            if (a.lastCleanedDay > 0) out << "day " << a.lastCleanedDay << " (" << a.cleaningCount << " cleaning(s) done)\n";
            else out << "never\n";
            if (a.openIssues > 0) {
                out << "   Maintenance : " << a.openIssues << " OPEN ISSUE(S)\n";
                for (int k = 0; k < open.size(); k++)
                    if (open[k].aptId == a.id)
                        out << "       ! [" << priorityName(open[k].priority) << "] " << open[k].issue
                            << " - est. " << money(open[k].estCost) << "\n";
            } else out << "   Maintenance : no open issues\n";
            out << "   Last repair : ";
            if (a.repairCount > 0) out << "'" << a.lastRepair << "' on day " << a.lastRepairDay
                                       << " (" << a.repairCount << " repair(s) done)\n";
            else out << "none yet\n";
        }
    }
    void apartmentMenu() {
        while (true) {
            cout << "\n[APARTMENTS]  listed: " << apartments.size() << "\n"
                 << " 1. Add apartment\n 2. List all apartments\n 3. List by price (BST)\n"
                 << " 4. Budget search (BST range)\n 5. Cleaning & maintenance condition\n 0. Back\n";
            int c = readInt("Choice: ", 0, 5);
            if (c == 0) return;
            if (c == 1) addApartmentMenu();
            else if (apartments.empty()) cout << "No apartments yet. Add one or load sample data.\n";
            else if (c == 2) { title("All apartments (dynamic array)"); listApartmentsBrief(); }
            else if (c == 3) listByPrice();
            else if (c == 4) budgetSearch();
            else if (c == 5) printCondition(cout);
        }
    }

    // =========================================================== MENU 2: BOOKINGS
    void newBookingMenu() {
        title("New booking");
        if (apartments.empty()) { cout << "Add an apartment first.\n"; return; }
        listApartmentsBrief();
        int id = readInt("\nApartment ID: ", 1, apartments.size());
        string guest = readText("Guest name : ");
        int start = readInt("Check-in day of the year (1-365): ", 1, DAYS_IN_YEAR);
        int nights = readInt("Number of nights: ", 1, DAYS_IN_YEAR);
        string err;
        Booking* b = createBooking(id, guest, start, nights, err);
        if (!b) { cout << "Booking failed: " << err << "\n"; return; }
        cout << "\nBooking confirmed!  ID " << b->id << " | " << aptName(id) << " | " << guest
             << " | days " << start << "-" << start + nights - 1 << "\n";
        if (nights >= LONG_STAY_NIGHTS) cout << "Long-stay discount of " << (int)(LONG_STAY_DISCOUNT * 100) << "% applied.\n";
        cout << "Amount: " << money(b->total) << "\n";
    }
    void cancelBookingMenu() {
        title("Cancel a booking");
        int id = readInt("Booking ID: ", 1, 999999);
        Booking* b = bookingIndex.find(id);                 // AVL search
        if (!b) { cout << "No booking with that ID.\n"; return; }
        if (cancelBooking(b)) cout << "Booking " << id << " cancelled. " << money(b->total) << " removed from revenue.\n";
        else cout << "Only CONFIRMED bookings can be cancelled (this one is " << statusName(b->status) << ").\n";
    }
    void undoMenu() {
        title("Undo last booking (stack)");
        while (!undoStack.empty()) {
            int id = undoStack.pop();
            Booking* b = bookingIndex.find(id);
            if (b && cancelBooking(b)) {
                cout << "Undone: booking " << id << " (" << b->guest << ", " << aptName(b->aptId) << ") cancelled.\n";
                return;
            }
        }
        cout << "Nothing to undo.\n";
    }
    void checkoutMenu() {
        title("Guest check-out");
        int id = readInt("Booking ID: ", 1, 999999);
        Booking* b = bookingIndex.find(id);
        if (!b) { cout << "No booking with that ID.\n"; return; }
        if (b->status != CONFIRMED) { cout << "Booking is " << statusName(b->status) << " - cannot check out.\n"; return; }
        b->status = COMPLETED;
        findApt(b->aptId)->needsCleaning = true;
        cleaningQueue.enqueue({b->aptId, b->id});
        cout << b->guest << " checked out. " << money(b->total) << " is now earned revenue.\n"
             << aptName(b->aptId) << " added to the cleaning queue (position " << cleaningQueue.size() << ").\n";
    }
    void bookingHistory(bool forward) {
        title(forward ? "Booking history - oldest first (doubly linked list: head -> tail)"
                      : "Booking history - newest first (doubly linked list: tail -> head)");
        if (bookings.size() == 0) { cout << "No bookings yet.\n"; return; }
        printBookingHeader();
        if (forward) for (BookingNode* n = bookings.first(); n; n = n->next) printBookingRow(n->data);
        else         for (BookingNode* n = bookings.last();  n; n = n->prev) printBookingRow(n->data);
    }
    void bookingMenu() {
        while (true) {
            cout << "\n[BOOKINGS]  total: " << bookings.size() << "\n"
                 << " 1. New booking\n 2. Cancel booking (by ID)\n 3. Undo last booking (stack)\n"
                 << " 4. Guest check-out (adds to cleaning queue)\n 5. History - oldest first\n"
                 << " 6. History - newest first\n 7. Show booking index tree (AVL)\n 0. Back\n";
            int c = readInt("Choice: ", 0, 7);
            if (c == 0) return;
            if (c == 1) newBookingMenu();
            else if (c == 2) cancelBookingMenu();
            else if (c == 3) undoMenu();
            else if (c == 4) checkoutMenu();
            else if (c == 5) bookingHistory(true);
            else if (c == 6) bookingHistory(false);
            else if (c == 7) {
                title("AVL tree of booking IDs (root on the left, '(h)' = node height)");
                bookingIndex.print();
                cout << "Tree height = " << bookingIndex.height() << " for " << bookings.size()
                     << " bookings, rotations done = " << bookingIndex.rotations << "\n";
            }
        }
    }

    // =========================================================== MENU 3: CLEANING
    void showCleaningQueue() {
        title("Cleaning queue (first checked-out = first cleaned)");
        if (cleaningQueue.empty()) { cout << "Queue is empty - all apartments are clean.\n"; return; }
        int pos = 1;
        cleaningQueue.forEach([&](const CleaningTask& t) {
            cout << " " << pos++ << ". " << aptName(t.aptId) << "  (after booking " << t.bookingId << ")\n";
        });
    }
    void processCleaning() {
        title("Clean next apartment");
        if (cleaningQueue.empty()) { cout << "Nothing to clean.\n"; return; }
        CleaningTask t = cleaningQueue.dequeue();
        Apartment* a = findApt(t.aptId);
        cout << "Next in queue: " << a->name << "\n";
        int day = readInt("Day of the year the cleaning was done (1-365): ", 1, DAYS_IN_YEAR);
        double km = distanceFromOffice(t.aptId);
        double cost = CLEANING_BASE_COST + 2 * km * KM_RATE;
        a->needsCleaning = false; a->expenses += cost;
        a->lastCleanedDay = day; a->cleaningCount++;
        cleaningExpenses += cost; cleaningsDone++;
        cout << a->name << " cleaned. Staff travelled " << km << " km each way.\n"
             << "Cost = " << money(CLEANING_BASE_COST) << " service + " << money(2 * km * KM_RATE)
             << " travel = " << money(cost) << "\n";
    }
    void cleaningMenu() {
        while (true) {
            cout << "\n[CLEANING]  waiting: " << cleaningQueue.size() << "\n"
                 << " 1. Show cleaning queue\n 2. Clean next apartment\n 0. Back\n";
            int c = readInt("Choice: ", 0, 2);
            if (c == 0) return;
            if (c == 1) showCleaningQueue(); else processCleaning();
        }
    }

    // =========================================================== MENU 4: MAINTENANCE
    void raiseMaintenanceMenu() {
        title("Report a maintenance problem");
        if (apartments.empty()) { cout << "Add an apartment first.\n"; return; }
        listApartmentsBrief();
        int id = readInt("\nApartment ID: ", 1, apartments.size());
        string issue = readText("What is the problem? ");
        int pr = readInt("Urgency (1 = Emergency, 2 = Important, 3 = Routine): ", 1, 3);
        double cost = readDouble("Estimated repair cost (Rs): ", 0, 10000000);
        raiseMaintenance(id, issue, pr, cost);
        cout << "Request saved. " << aptName(id) << " is blocked for new bookings until it is fixed.\n";
    }
    void showMaintenance() {
        title("Pending maintenance (most urgent first - heap)");
        if (maintHeap.empty()) { cout << "No pending requests.\n"; return; }
        Heap<MaintRequest, MaintBefore> copy = maintHeap;     // pop a COPY so the real heap stays intact
        cout << left << setw(5) << "ID" << setw(20) << "Apartment" << setw(30) << "Problem"
             << setw(11) << "Urgency" << right << setw(12) << "Est. cost" << "\n";
        line(cout, 78);
        while (!copy.empty()) {
            MaintRequest r = copy.pop();
            cout << left << setw(5) << r.id << setw(20) << fit(aptName(r.aptId), 19) << setw(30) << fit(r.issue, 29)
                 << setw(11) << priorityName(r.priority) << right << setw(12) << money(r.estCost) << "\n";
        }
    }
    void processMaintenance() {
        title("Fix the most urgent problem");
        if (maintHeap.empty()) { cout << "No pending requests.\n"; return; }
        MaintRequest r = maintHeap.pop();
        Apartment* a = findApt(r.aptId);
        cout << "Most urgent: [" << priorityName(r.priority) << "] '" << r.issue << "' at " << a->name << "\n";
        int day = readInt("Day of the year the repair was done (1-365): ", 1, DAYS_IN_YEAR);
        a->lastRepair = r.issue; a->lastRepairDay = day; a->repairCount++;
        double travel = 2 * distanceFromOffice(r.aptId) * KM_RATE;
        double cost = r.estCost + travel;
        a->openIssues--; a->expenses += cost;
        maintenanceExpenses += cost; maintDone++;
        cout << "Fixed [" << priorityName(r.priority) << "] '" << r.issue << "' at " << a->name << ".\n"
             << "Cost = " << money(r.estCost) << " repair + " << money(travel) << " travel = " << money(cost) << "\n";
        if (a->openIssues == 0) cout << a->name << " can be booked again.\n";
    }
    void maintenanceMenu() {
        while (true) {
            cout << "\n[MAINTENANCE]  pending: " << maintHeap.size() << "\n"
                 << " 1. Report a problem\n 2. Show pending (by urgency)\n 3. Fix most urgent problem\n 0. Back\n";
            int c = readInt("Choice: ", 0, 3);
            if (c == 0) return;
            if (c == 1) raiseMaintenanceMenu();
            else if (c == 2) showMaintenance();
            else processMaintenance();
        }
    }

    // =========================================================== MENU 5: REVENUE REPORT
    void printReport(ostream& out) {
        int total = apartments.size();
        int clean = 0, maint = 0, avail = 0, nightsSold = 0;
        for (int i = 0; i < total; i++) {
            const Apartment& a = apartments[i];
            nightsSold += a.nightsBooked;
            if (a.openIssues > 0) maint++; else if (a.needsCleaning) clean++; else avail++;
        }
        double booked   = sumRevenueRec(bookings.first(), -1, 0);
        double earned   = sumRevenueRec(bookings.first(), -1, 1);
        double upcoming = sumRevenueRec(bookings.first(), -1, 2);
        double expenses = cleaningExpenses + maintenanceExpenses;
        int nConf = countStatusRec(bookings.first(), CONFIRMED);
        int nDone = countStatusRec(bookings.first(), COMPLETED);
        int nCanc = countStatusRec(bookings.first(), CANCELLED);
        double availableNights = (double)total * DAYS_IN_YEAR;
        double occupancy = availableNights > 0 ? 100.0 * nightsSold / availableNights : 0;
        double adr = nightsSold > 0 ? booked / nightsSold : 0;                 // average daily rate
        double revpar = availableNights > 0 ? booked / availableNights : 0;    // revenue per available night

        out << "\n================ BUSINESS REPORT ================\n";
        out << "PROPERTIES\n";
        out << "  Apartments listed        : " << total << "\n";
        out << "    - available            : " << avail << "\n";
        out << "    - waiting for cleaning : " << clean << "\n";
        out << "    - under maintenance    : " << maint << "\n";
        out << "BOOKINGS\n";
        out << "  Confirmed (upcoming)     : " << nConf << "\n";
        out << "  Completed (checked out)  : " << nDone << "\n";
        out << "  Cancelled                : " << nCanc << "\n";
        out << "REVENUE\n";
        out << "  Total booked revenue     : " << money(booked) << "\n";
        out << "    - earned (completed)   : " << money(earned) << "\n";
        out << "    - expected (upcoming)  : " << money(upcoming) << "\n";
        out << "EXPENSES\n";
        out << "  Cleaning (" << cleaningsDone << " jobs)        : " << money(cleaningExpenses) << "\n";
        out << "  Maintenance (" << maintDone << " jobs)     : " << money(maintenanceExpenses) << "\n";
        out << "  Total expenses           : " << money(expenses) << "\n";
        out << "PROFIT\n";
        out << "  Net profit (earned - expenses)     : " << money(earned - expenses) << "\n";
        out << "  Projected profit (booked - expenses): " << money(booked - expenses) << "\n";
        out << "KEY INDICATORS\n";
        out << "  Nights sold              : " << nightsSold << "\n";
        out << "  Occupancy rate           : " << fixed << setprecision(2) << occupancy << " %\n";
        out << "  Average daily rate (ADR) : " << money(adr) << "\n";
        out << "  RevPAR                   : " << money(revpar) << "\n";
        out << "  Pending cleanings        : " << cleaningQueue.size() << "\n";
        out << "  Pending repairs          : " << maintHeap.size() << "\n";
        out.unsetf(ios::floatfield);
        out << setprecision(6);

        out << "\nPER APARTMENT\n";
        out << left << setw(4) << "ID" << setw(22) << "Name" << right << setw(8) << "Nights"
            << setw(15) << "Revenue" << setw(15) << "Expenses" << setw(15) << "Profit" << "\n";
        line(out, 79);
        for (int i = 0; i < total; i++) {
            const Apartment& a = apartments[i];
            out << left << setw(4) << a.id << setw(22) << fit(a.name, 21) << right << setw(8) << a.nightsBooked
                << setw(15) << money(a.revenue) << setw(15) << money(a.expenses)
                << setw(15) << money(a.revenue - a.expenses) << "\n";
        }
        printCondition(out);
        // MAX-HEAP: pull out the 3 highest earners
        Heap<RevItem, RevBefore> top;
        for (int i = 0; i < total; i++) top.push({apartments[i].id, apartments[i].revenue});
        out << "\nTOP 3 EARNING APARTMENTS (max-heap)\n";
        for (int rank = 1; rank <= 3 && !top.empty(); rank++) {
            RevItem r = top.pop();
            out << "  " << rank << ". " << aptName(r.aptId) << " - " << money(r.revenue) << "\n";
        }
        out << "=================================================\n";
    }
    void reportMenu() {
        while (true) {
            cout << "\n[REVENUE & REPORTS]\n 1. Show full business report\n"
                 << " 2. Revenue of one apartment (recursive sum)\n 3. Export report to holiday_report.txt\n 0. Back\n";
            int c = readInt("Choice: ", 0, 3);
            if (c == 0) return;
            if (apartments.empty()) { cout << "No data yet.\n"; continue; }
            if (c == 1) printReport(cout);
            else if (c == 2) {
                int id = readInt("Apartment ID: ", 1, apartments.size());
                double r = sumRevenueRec(bookings.first(), id, 0);
                cout << aptName(id) << " has generated " << money(r) << " in booked revenue.\n";
            } else {
                ofstream f("holiday_report.txt");
                if (!f) { cout << "Could not create the file.\n"; continue; }
                printReport(f);
                cout << "Report saved to holiday_report.txt\n";
            }
        }
    }

    // =========================================================== MENU 6: ROAD NETWORK
    void addRoadMenu() {
        title("Add / update a road");
        cout << "Locations: 0 = Main Office";
        for (int i = 0; i < apartments.size(); i++) cout << ", " << apartments[i].id << " = " << apartments[i].name;
        cout << "\n";
        int u = readInt("From (id): ", 0, apartments.size());
        int v = readInt("To   (id): ", 0, apartments.size());
        double w = readDouble("Distance (km): ", 0.1, 1000);
        if (roads.addRoad(u, v, w)) cout << "Road saved: " << nodeName(u) << " <-> " << nodeName(v) << " (" << w << " km)\n";
        else cout << "Invalid road (a place cannot connect to itself).\n";
    }
    void showMap() {
        title("Road map (adjacency list)");
        for (int u = 0; u < roads.limit(); u++) {
            if (!roads.hasNode(u)) continue;
            cout << nodeName(u) << " :";
            for (const Edge* e = roads.edgesOf(u); e; e = e->next) cout << "  [" << nodeName(e->to) << " " << e->w << "km]";
            cout << "\n";
        }
    }
    void bfsMenu() {
        title("BFS from office - how many road hops to each apartment");
        DynamicArray<int> order, level;
        roads.bfs(0, order, level);
        for (int i = 0; i < order.size(); i++)
            cout << "  hop " << level[i] << " : " << nodeName(order[i]) << "\n";
    }
    void dfsMenu() {
        title("DFS from office - one full inspection tour");
        DynamicArray<int> order;
        roads.dfs(0, order);
        for (int i = 0; i < order.size(); i++) cout << nodeName(order[i]) << (i + 1 < order.size() ? " -> " : "\n");
    }
    void shortestMenu() {
        title("Shortest route (Dijkstra)");
        int id = readInt("Apartment ID: ", 1, apartments.size());
        double dist[MAX_NODES]; int parent[MAX_NODES];
        roads.dijkstra(0, dist, parent);
        if (dist[id] >= INF) { cout << "No road connects the office to this apartment.\n"; return; }
        cout << "Route   : "; printPathRec(id, parent);
        cout << "\nDistance: " << dist[id] << " km one way, round-trip travel cost " << money(2 * dist[id] * KM_RATE) << "\n";
    }
    void allDistancesMenu() {
        title("Distance from office to every apartment (Dijkstra)");
        double dist[MAX_NODES]; int parent[MAX_NODES];
        roads.dijkstra(0, dist, parent);
        for (int i = 1; i <= apartments.size(); i++) {
            cout << "  " << left << setw(22) << fit(aptName(i), 21) << right << setw(8);
            if (dist[i] >= INF) cout << "unreachable\n"; else cout << dist[i] << " km\n";
        }
    }
    void mstMenu(bool usePrim) {
        title(usePrim ? "Cheapest road network - Prim's algorithm" : "Cheapest road network - Kruskal's algorithm");
        DynamicArray<EdgeRec> mst;
        double total = usePrim ? roads.prim(0, mst) : roads.kruskal(mst);
        for (int i = 0; i < mst.size(); i++)
            cout << "  " << nodeName(mst[i].u) << " <-> " << nodeName(mst[i].v) << "  (" << mst[i].w << " km)\n";
        cout << "Total road length needed to connect everything: " << total << " km\n";
        if (mst.size() < roads.nodeCount() - 1) cout << "Warning: some apartments are not connected to the network.\n";
    }
    void roadMenu() {
        while (true) {
            cout << "\n[ROAD NETWORK]\n 1. Add / update road\n 2. Show map\n 3. BFS from office\n"
                 << " 4. DFS from office\n 5. Shortest route to an apartment (Dijkstra)\n"
                 << " 6. Distance to all apartments (Dijkstra)\n 7. Cheapest network (Prim)\n"
                 << " 8. Cheapest network (Kruskal)\n 0. Back\n";
            int c = readInt("Choice: ", 0, 8);
            if (c == 0) return;
            if (apartments.empty()) { cout << "Add apartments first.\n"; continue; }
            switch (c) {
                case 1: addRoadMenu(); break;
                case 2: showMap(); break;
                case 3: bfsMenu(); break;
                case 4: dfsMenu(); break;
                case 5: shortestMenu(); break;
                case 6: allDistancesMenu(); break;
                case 7: mstMenu(true); break;
                case 8: mstMenu(false); break;
            }
        }
    }

    // =========================================================== MENU 7: SEARCH / SORT
    void searchLocation() {
        title("Linear search - apartments by location or name");
        string key = readText("Search text: ");
        bool found = false;
        for (int i = 0; i < apartments.size(); i++) {
            const Apartment& a = apartments[i];
            if (containsText(a.location, key) || containsText(a.name, key)) {
                if (!found) printAptHeader();
                printAptRow(a); found = true;
            }
        }
        if (!found) cout << "No match.\n";
    }
    void searchGuest() {
        title("Linear search - bookings by guest name");
        string key = readText("Guest name (part of it): ");
        bool found = false;
        for (BookingNode* n = bookings.first(); n; n = n->next)
            if (containsText(n->data.guest, key)) {
                if (!found) printBookingHeader();
                printBookingRow(n->data); found = true;
            }
        if (!found) cout << "No match.\n";
    }
    void binarySearchMenu() {
        title("Binary search - apartment by ID");
        int id = readInt("Apartment ID: ", 1, 100000);
        int steps = 0;
        int r = binarySearchRec(id, 0, apartments.size() - 1, steps);
        int r2 = findAptIndex(id);
        cout << "Recursive version: " << (r >= 0 ? "found" : "not found") << " in " << steps << " step(s)\n"
             << "Loop version     : " << (r2 >= 0 ? "found" : "not found") << "\n";
        if (r >= 0) { printAptHeader(); printAptRow(apartments[r]); }
        cout << "(linear search would need up to " << apartments.size() << " steps, binary needs about "
             << (int)(1 + log2((double)max(1, apartments.size()))) << ")\n";
    }
    void sortApartmentsMenu() {
        title("Sort apartments");
        cout << " Sort by: 1) price (low->high)  2) revenue (high->low)  3) bedrooms (high->low)\n";
        int key = readInt("Key: ", 1, 3);
        cout << " Algorithm: 1) Bubble 2) Selection 3) Insertion 4) Merge 5) Quick\n";
        int algo = readInt("Algorithm: ", 1, 5);
        function<bool(const Apartment&, const Apartment&)> rule;
        if (key == 1) rule = [](const Apartment& a, const Apartment& b) { return a.pricePerNight < b.pricePerNight; };
        if (key == 2) rule = [](const Apartment& a, const Apartment& b) { return a.revenue > b.revenue; };
        if (key == 3) rule = [](const Apartment& a, const Apartment& b) { return a.bedrooms > b.bedrooms; };
        DynamicArray<Apartment> copy = apartments;         // never disturb the id-ordered original
        long long comparisons = 0;
        runSort(algo, copy, [&](const Apartment& a, const Apartment& b) { comparisons++; return rule(a, b); });
        printAptHeader();
        for (int i = 0; i < copy.size(); i++) printAptRow(copy[i]);
        cout << ALGO_NAMES[algo] << " used " << comparisons << " comparisons for " << copy.size() << " apartments.\n";
    }
    void benchmarkMenu() {
        title("Sorting benchmark (random booking amounts)");
        int n = readInt("How many records? (100 - 30000): ", 100, 30000);
        DynamicArray<int> base;
        srand((unsigned)time(nullptr));
        for (int i = 0; i < n; i++) base.push_back(rand() % 100000 + 1);
        const char* bigO[] = {"", "O(n^2)", "O(n^2)", "O(n^2)", "O(n log n)", "O(n log n) avg"};
        cout << left << setw(18) << "Algorithm" << right << setw(14) << "Time (ms)" << setw(18) << "Comparisons"
             << "  " << left << "Complexity\n";
        line(cout, 64);
        for (int algo = 1; algo <= 5; algo++) {
            DynamicArray<int> copy = base;
            long long cmp = 0;
            auto t0 = chrono::high_resolution_clock::now();
            runSort(algo, copy, [&](int a, int b) { cmp++; return a < b; });
            auto t1 = chrono::high_resolution_clock::now();
            double ms = chrono::duration<double, milli>(t1 - t0).count();
            cout << left << setw(18) << ALGO_NAMES[algo] << right << setw(14) << fixed << setprecision(3) << ms
                 << setw(18) << cmp << "  " << left << bigO[algo] << "\n";
        }
        DynamicArray<int> copy = base;                     
        auto t0 = chrono::high_resolution_clock::now();
        sort(&copy[0], &copy[0] + copy.size());
        auto t1 = chrono::high_resolution_clock::now();
        cout << left << setw(18) << "std::sort (ref.)" << right << setw(14) << fixed << setprecision(3)
             << chrono::duration<double, milli>(t1 - t0).count() << setw(18) << "-" << "  " << left << "O(n log n)\n";
        cout.unsetf(ios::floatfield); cout << setprecision(6);
        cout << "Tip: try 2000, then 20000 - the O(n^2) sorts grow about 100x, merge/quick only about 12x.\n";
    }
    void searchSortMenu() {
        while (true) {
            cout << "\n[SEARCH, SORT & BENCHMARK]\n 1. Search apartments (linear)\n 2. Search guest bookings (linear)\n"
                 << " 3. Find apartment by ID (binary search)\n 4. Sort apartments (choose algorithm)\n"
                 << " 5. Benchmark all sorting algorithms\n 0. Back\n";
            int c = readInt("Choice: ", 0, 5);
            if (c == 0) return;
            if (c == 5) { benchmarkMenu(); continue; }
            if (apartments.empty()) { cout << "No apartments yet.\n"; continue; }
            if (c == 1) searchLocation();
            else if (c == 2) searchGuest();
            else if (c == 3) binarySearchMenu();
            else sortApartmentsMenu();
        }
    }

    // =========================================================== SAMPLE DATA
    void loadSample() {
        title("Load sample data");
        if (!apartments.empty()) { cout << "Sample data can only be loaded into an empty system.\n"; return; }
        addApartment("Pine View Cottage", "Murree",       "Cottage",   2, 12000, 12);
        addApartment("Lake Side Villa",   "Naran",        "Villa",     4, 25000, 40);
        addApartment("Mountain Nest",     "Swat",         "Apartment", 3, 15000, 75);
        addApartment("Hunza Heights",     "Hunza",        "Apartment", 2, 18000, 100);
        addApartment("Cloud Lodge",       "Bhurban",      "Lodge",     3, 14000, 20);
        addApartment("River Breeze Hut",  "Neelum Valley","Hut",       1,  8000, 120);
        roads.addRoad(1, 5, 9);   roads.addRoad(0, 2, 40); roads.addRoad(2, 3, 28);
        roads.addRoad(3, 4, 25);  roads.addRoad(2, 4, 50); roads.addRoad(4, 6, 22);
        roads.addRoad(3, 6, 35);  roads.addRoad(0, 5, 18);
        string e;
        createBooking(1, "Ali Raza",    10,  5, e);   
        createBooking(2, "Sara Khan",   20,  8, e);   
        createBooking(3, "Usman Tariq", 15,  3, e);   
        createBooking(1, "Hina Malik",  40,  4, e);   
        createBooking(4, "Bilal Ahmed", 50,  6, e);  
        createBooking(5, "Zara Sheikh", 60,  2, e);   
        createBooking(2, "Fahad Noor", 100, 10, e);   
        createBooking(6, "Ayesha Noman",70,  3, e);   
        for (int id : {1001, 1003, 1006}) {           
            Booking* b = bookingIndex.find(id);
            b->status = COMPLETED;
            findApt(b->aptId)->needsCleaning = true;
            cleaningQueue.enqueue({b->aptId, b->id});
        }
        raiseMaintenance(6, "Water leakage in bathroom", 1, 6000);
        raiseMaintenance(4, "Room heater not working",   2, 4500);
        raiseMaintenance(3, "Repaint living room walls", 3, 15000);
    
        findApt(2)->lastCleanedDay = 18; findApt(2)->cleaningCount = 3;
        findApt(4)->lastCleanedDay = 45; findApt(4)->cleaningCount = 2;
        findApt(6)->lastCleanedDay = 66; findApt(6)->cleaningCount = 1;
        findApt(2)->lastRepair = "Roof leak";            findApt(2)->lastRepairDay = 12; findApt(2)->repairCount = 1;
        findApt(5)->lastRepair = "Broken door lock";     findApt(5)->lastRepairDay = 30; findApt(5)->repairCount = 2;
        cout << "Loaded 6 apartments, 8 bookings (3 checked out), 3 repair requests and a road map.\n";
    }

public:
    HolidayHomeSystem() { roads.addNode(0); }           

    void run() {
        cout << "\n==============================================\n"
             << "     HOLIDAY HOME MANAGEMENT SYSTEM\n"
             << "==============================================\n";
        while (true) {
            double booked = sumRevenueRec(bookings.first(), -1, 0);
            cout << "\n>>> Apartments listed: " << apartments.size() << "  |  Bookings: " << bookings.size()
                 << "  |  Booked revenue: " << money(booked) << "\n"
                 << " 1. Apartments\n 2. Bookings\n 3. Cleaning queue\n 4. Maintenance\n"
                 << " 5. Revenue & business report\n 6. Road network (graph algorithms)\n"
                 << " 7. Search, sort & benchmark\n 8. Load sample data\n 0. Exit\n";
            int c = readInt("Choice: ", 0, 8);
            switch (c) {
                case 0: cout << "Goodbye!\n"; return;
                case 1: apartmentMenu(); break;
                case 2: bookingMenu(); break;
                case 3: cleaningMenu(); break;
                case 4: maintenanceMenu(); break;
                case 5: reportMenu(); break;
                case 6: roadMenu(); break;
                case 7: searchSortMenu(); break;
                case 8: loadSample(); break;
            }
        }
    }
};

int main() {
    HolidayHomeSystem app;
    app.run();
    return 0;
}