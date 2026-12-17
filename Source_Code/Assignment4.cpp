#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

const int RR = 68;
const int TABLE_SIZE = 14; // m = 11 + (68 mod 5) = 14
const int NUM_KEYS = 10;
const int NUM_VERTICES = 7;
const int START_VERTEX = 5; // 68 mod 7 = 5
const int DEST_VERTEX = 1;  // (68 + 3) mod 7 = 1
const double INF = 1e9;
const int NUM_COURSES = 6;

// ==========================================
// MANDATORY IDENTIFICATION BANNER
// ==========================================
void displayBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);

    char dateStr[20];
    char timeStr[20];
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", ltm);
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S", ltm);

    cout << "==========================================================" << endl;
    cout << "           DATA STRUCTURES AND ALGORITHMS" << endl;
    cout << "                    ASSIGNMENT 4" << endl;
    cout << "==========================================================" << endl;
    cout << "Student Name : Haroon Safeer" << endl;
    cout << "Roll Number  : F24-0668" << endl;
    cout << "Date         : " << dateStr << endl;
    cout << "Time         : " << timeStr << endl;
    cout << "Parameters   : RR = 68 | m = 14 | Start = 5 | Dest = 1" << endl;
    cout << "==========================================================" << endl << endl;
}

// ==========================================
// PART 1: HASH TABLE (CHAINING & LINEAR PROBING)
// ==========================================
int computeAsciiSum(const string& key) {
    int sum = 0;
    for (size_t i = 0; i < key.length(); i++) {
        sum += static_cast<unsigned char>(key[i]);
    }
    return sum;
}

int hashFunction(const string& key) {
    return (computeAsciiSum(key) + RR) % TABLE_SIZE;
}

struct HashNode {
    string key;
    HashNode* next;
    HashNode(string k) : key(k), next(nullptr) {}
};

class ChainingHashTable {
private:
    HashNode* table[TABLE_SIZE];
    int count;
    int collisions;

public:
    ChainingHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
        count = 0;
        collisions = 0;
    }

    ~ChainingHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* curr = table[i];
            while (curr != nullptr) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void insert(string key) {
        int index = hashFunction(key);
        HashNode* newNode = new HashNode(key);
        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            collisions++;
            HashNode* curr = table[index];
            while (curr->next != nullptr) curr = curr->next;
            curr->next = newNode;
        }
        count++;
    }

    bool search(string key) {
        int index = hashFunction(key);
        HashNode* curr = table[index];
        while (curr != nullptr) {
            if (curr->key == key) return true;
            curr = curr->next;
        }
        return false;
    }

    bool removeKey(string key) {
        int index = hashFunction(key);
        HashNode* curr = table[index];
        HashNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) table[index] = curr->next;
                else prev->next = curr->next;
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void display() {
        cout << "\n--- Hash Table (Separate Chaining | m = " << TABLE_SIZE << ") ---" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index [" << setw(2) << i << "]: ";
            HashNode* curr = table[i];
            if (curr == nullptr) cout << "EMPTY";
            else {
                while (curr != nullptr) {
                    cout << "[" << curr->key << "]";
                    if (curr->next != nullptr) cout << " -> ";
                    curr = curr->next;
                }
            }
            cout << endl;
        }
        double loadFactor = static_cast<double>(count) / TABLE_SIZE;
        cout << fixed << setprecision(2);
        cout << "Stored Keys: " << count << " | Load Factor: " << loadFactor
             << " | Collisions: " << collisions << endl;
    }
};

class LinearProbingHashTable {
private:
    string table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
    int count;
    int totalCollisions;

public:
    LinearProbingHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = "";
            occupied[i] = false;
        }
        count = 0;
        totalCollisions = 0;
    }

    void insert(string key) {
        int hashIdx = hashFunction(key);
        int currIdx = hashIdx;
        int probes = 0;
        while (occupied[currIdx]) {
            totalCollisions++;
            probes++;
            currIdx = (currIdx + 1) % TABLE_SIZE;
        }
        table[currIdx] = key;
        occupied[currIdx] = true;
        count++;
        cout << "Inserted \"" << key << "\" | Initial h=" << hashIdx
             << " | Final Slot=" << currIdx;
        if (probes > 0) cout << "  [COLLISION: " << probes << " probe(s)]";
        cout << endl;
    }

    void display() {
        cout << "\n--- Hash Table (Linear Probing | m = " << TABLE_SIZE << ") ---" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Slot [" << setw(2) << i << "]: ";
            if (occupied[i]) cout << table[i];
            else cout << "EMPTY";
            cout << endl;
        }
        double loadFactor = static_cast<double>(count) / TABLE_SIZE;
        cout << fixed << setprecision(2);
        cout << "Stored Keys: " << count << " | Load Factor: " << loadFactor
             << " | Total Insertion Collisions: " << totalCollisions << endl;
    }
};

void runPart1() {
    string keys[NUM_KEYS] = {
        "Home of Haroon Safeer", "University of Haripur", "DHQ Hospital Haripur",
        "Khanpur Dam", "Haripur Bus Stand", "Main Bazaar Haripur",
        "Railway Station Haripur", "Public Library Haripur",
        "Sports Complex Haripur", "City Park Haripur"
    };

    cout << "\n>>> PART 1: HASH TABLE AND COLLISION HANDLING <<<" << endl;
    cout << "\n[Hash Index Calculation Table]" << endl;
    cout << left << setw(26) << "Key (Place Name)" << setw(12) << "ASCII Sum" << "Hash Index h(key)" << endl;
    cout << string(55, '-') << endl;
    for (int i = 0; i < NUM_KEYS; i++) {
        cout << left << setw(26) << keys[i]
             << setw(12) << computeAsciiSum(keys[i])
             << hashFunction(keys[i]) << endl;
    }

    ChainingHashTable cht;
    for (int i = 0; i < NUM_KEYS; i++) cht.insert(keys[i]);
    cht.display();

    cout << "\n[Chaining Search & Delete Tests]" << endl;
    cout << "Search Existing (\"Khanpur Dam\"): " << (cht.search("Khanpur Dam") ? "FOUND" : "NOT FOUND") << endl;
    cout << "Search Missing  (\"Islamabad Airport\"): " << (cht.search("Islamabad Airport") ? "FOUND" : "NOT FOUND") << endl;
    cout << "Deleting (\"Main Bazaar Haripur\"): " << (cht.removeKey("Main Bazaar Haripur") ? "DELETED" : "NOT FOUND") << endl;
    cht.display();

    cout << "\n[Linear Probing Insertions]" << endl;
    LinearProbingHashTable lpht;
    for (int i = 0; i < NUM_KEYS; i++) lpht.insert(keys[i]);
    lpht.display();
}

// ==========================================
// PART 2: BINARY SEARCH TREE (BST)
// ==========================================
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, int key) {
        if (node == nullptr) return new BSTNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }

    BSTNode* searchNode(BSTNode* node, int key) {
        if (node == nullptr || node->key == key) return node;
        if (key < node->key) return searchNode(node->left, key);
        return searchNode(node->right, key);
    }

    BSTNode* findMinNode(BSTNode* node) {
        while (node != nullptr && node->left != nullptr) node = node->left;
        return node;
    }

    BSTNode* findMaxNode(BSTNode* node) {
        while (node != nullptr && node->right != nullptr) node = node->right;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int key) {
        if (node == nullptr) return nullptr;
        if (key < node->key) node->left = deleteNode(node->left, key);
        else if (key > node->key) node->right = deleteNode(node->right, key);
        else {
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* temp = findMinNode(node->right);
            node->key = temp->key;
            node->right = deleteNode(node->right, temp->key);
        }
        return node;
    }

    void inorder(BSTNode* node) {
        if (node == nullptr) return;
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

    void preorder(BSTNode* node) {
        if (node == nullptr) return;
        cout << node->key << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(BSTNode* node) {
        if (node == nullptr) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->key << " ";
    }

    int height(BSTNode* node) {
        if (node == nullptr) return -1;
        int leftH = height(node->left);
        int rightH = height(node->right);
        return 1 + (leftH > rightH ? leftH : rightH);
    }

    void displayStructure(BSTNode* node, int space = 0, int indent = 6) {
        if (node == nullptr) return;
        space += indent;
        displayStructure(node->right, space);
        cout << endl;
        for (int i = indent; i < space; i++) cout << " ";
        cout << node->key << "\n";
        displayStructure(node->left, space);
    }

    void destroyTree(BSTNode* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroyTree(root); }

    void insert(int key) { root = insertNode(root, key); }
    bool search(int key) { return searchNode(root, key) != nullptr; }
    void remove(int key) { root = deleteNode(root, key); }
    void printInorder() { inorder(root); cout << endl; }
    void printPreorder() { preorder(root); cout << endl; }
    void printPostorder() { postorder(root); cout << endl; }
    int getHeight() { return height(root); }
    int getMin() { return findMinNode(root)->key; }
    int getMax() { return findMaxNode(root)->key; }
    void printTree() { displayStructure(root); }
};

void runPart2() {
    BST tree;
    int keys[10];
    cout << "\n>>> PART 2: BINARY SEARCH TREE (BST) <<<" << endl;

    cout << "\n[Step 1] Generated BST Keys: key_i = (68 + 13 * i) mod 100" << endl;
    for (int i = 0; i < 10; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << "key_" << i << " = " << keys[i] << (i < 9 ? ", " : "\n");
        tree.insert(keys[i]);
    }

    cout << "\n[Step 2] Resulting BST Structure (rotated 90 degrees left):" << endl;
    tree.printTree();

    cout << "\n[Step 3] Tree Traversals:" << endl;
    cout << "Inorder Traversal   : "; tree.printInorder();
    cout << "Preorder Traversal  : "; tree.printPreorder();
    cout << "Postorder Traversal : "; tree.printPostorder();

    cout << "\n[Step 4] Tree Properties:" << endl;
    cout << "Tree Height (edges) : " << tree.getHeight() << endl;
    cout << "Smallest Key        : " << tree.getMin() << endl;
    cout << "Largest Key         : " << tree.getMax() << endl;

    cout << "\n[Step 5] Searching for key_5 (" << keys[5] << "): ";
    cout << (tree.search(keys[5]) ? "FOUND" : "NOT FOUND") << endl;

    cout << "\n[Step 6] Deleting Root Node (key_0 = " << keys[0] << ")..." << endl;
    tree.remove(keys[0]);

    cout << "Updated BST Structure (after deleting root " << keys[0] << "):" << endl;
    tree.printTree();
    cout << "Inorder Traversal after Root Deletion: ";
    tree.printInorder();
}

// ==========================================
// PART 4A: CUSTOM BINARY MIN-HEAP
// ==========================================
struct HeapElement {
    double dist;
    int vertex;
};

class MinHeap {
private:
    HeapElement arr[100];
    int heapSize;

    bool isSmaller(HeapElement a, HeapElement b) {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.vertex < b.vertex;
    }

    void swapElements(HeapElement& a, HeapElement& b) {
        HeapElement temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (isSmaller(arr[idx], arr[parent])) {
                swapElements(arr[idx], arr[parent]);
                idx = parent;
            } else break;
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < heapSize && isSmaller(arr[left], arr[smallest])) smallest = left;
            if (right < heapSize && isSmaller(arr[right], arr[smallest])) smallest = right;

            if (smallest != idx) {
                swapElements(arr[idx], arr[smallest]);
                idx = smallest;
            } else break;
        }
    }

public:
    MinHeap() : heapSize(0) {}
    bool isEmpty() const { return heapSize == 0; }

    void insert(double dist, int vertex) {
        if (heapSize >= 100) return;
        arr[heapSize] = {dist, vertex};
        heapifyUp(heapSize);
        heapSize++;
    }

    HeapElement extractMin() {
        HeapElement minVal = arr[0];
        heapSize--;
        if (heapSize > 0) {
            arr[0] = arr[heapSize];
            heapifyDown(0);
        }
        return minVal;
    }

    void display() const {
        cout << "    Heap Array [Size=" << heapSize << "]: ";
        if (heapSize == 0) {
            cout << "EMPTY" << endl;
            return;
        }
        for (int i = 0; i < heapSize; i++) {
            cout << "(d=" << fixed << setprecision(1) << arr[i].dist << ", v=" << arr[i].vertex << ") ";
        }
        cout << endl;
    }
};

// ==========================================
// PART 3 & 4: GRAPH (ADJACENCY LIST, BFS, DFS, DIJKSTRA)
// ==========================================
struct AdjNode {
    int vertex;
    double weight;
    AdjNode* next;
    AdjNode(int v, double w) : vertex(v), weight(w), next(nullptr) {}
};

class Graph {
private:
    string names[NUM_VERTICES];
    AdjNode* adjList[NUM_VERTICES];

    void addDirectedEdge(int u, int v, double w) {
        AdjNode* newNode = new AdjNode(v, w);
        if (adjList[u] == nullptr || names[v] < names[adjList[u]->vertex]) {
            newNode->next = adjList[u];
            adjList[u] = newNode;
        } else {
            AdjNode* curr = adjList[u];
            while (curr->next != nullptr && names[curr->next->vertex] < names[v]) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    void dfsHelper(int u, bool visited[]) {
        visited[u] = true;
        cout << "[" << u << ": " << names[u] << "] ";
        AdjNode* curr = adjList[u];
        while (curr != nullptr) {
            if (!visited[curr->vertex]) dfsHelper(curr->vertex, visited);
            curr = curr->next;
        }
    }

public:
    Graph() {
        names[0] = "City Park Haripur";
        names[1] = "DHQ Hospital Haripur";
        names[2] = "Haripur Bus Stand";
        names[3] = "Khanpur Dam";
        names[4] = "Main Bazaar Haripur";
        names[5] = "University of Haripur";
        names[6] = "Railway Station Haripur";
        for (int i = 0; i < NUM_VERTICES; i++) adjList[i] = nullptr;
    }

    ~Graph() {
        for (int i = 0; i < NUM_VERTICES; i++) {
            AdjNode* curr = adjList[i];
            while (curr != nullptr) {
                AdjNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void addEdge(int u, int v, double w) {
        addDirectedEdge(u, v, w);
        addDirectedEdge(v, u, w);
    }

    void displayVertices() {
        cout << "\n--- Vertices (7 Real Locations) ---" << endl;
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "Vertex " << i << " : " << names[i] << endl;
        }
    }

    void displayAdjList() {
        cout << "\n--- Adjacency List (Alphabetical Neighbor Order) ---" << endl;
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "[" << i << "] " << left << setw(24) << names[i] << " -> ";
            AdjNode* curr = adjList[i];
            while (curr != nullptr) {
                cout << curr->vertex << "(" << names[curr->vertex] << ", "
                     << fixed << setprecision(1) << curr->weight << " km)";
                if (curr->next != nullptr) cout << " -> ";
                curr = curr->next;
            }
            cout << endl;
        }
    }

    void BFS(int start) {
        bool visited[NUM_VERTICES] = {false};
        int queue[NUM_VERTICES];
        int front = 0, rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        cout << "\nBFS Traversal (from Start Vertex " << start << " - " << names[start] << "):" << endl;
        while (front < rear) {
            int u = queue[front++];
            cout << "[" << u << ": " << names[u] << "] ";
            AdjNode* curr = adjList[u];
            while (curr != nullptr) {
                int v = curr->vertex;
                if (!visited[v]) {
                    visited[v] = true;
                    queue[rear++] = v;
                }
                curr = curr->next;
            }
        }
        cout << endl;
    }

    void DFS(int start) {
        bool visited[NUM_VERTICES] = {false};
        cout << "\nDFS Traversal (from Start Vertex " << start << " - " << names[start] << "):" << endl;
        dfsHelper(start, visited);
        cout << endl;
    }

    void dijkstra(int start, int dest) {
        double dist[NUM_VERTICES];
        int prev[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) {
            dist[i] = INF;
            prev[i] = -1;
        }

        MinHeap pq;
        int opCount = 0;

        cout << "\n--- First 5 Successful Min-Heap Operations ---" << endl;
        dist[start] = 0.0;
        pq.insert(0.0, start);
        opCount++;
        cout << "Op " << opCount << ": insert(0.0, " << start << ")" << endl;
        pq.display();

        while (!pq.isEmpty()) {
            HeapElement curr = pq.extractMin();
            int u = curr.vertex;
            double d = curr.dist;

            if (d > dist[u]) continue;

            if (opCount < 5) {
                opCount++;
                cout << "Op " << opCount << ": extractMin() -> (d=" << fixed << setprecision(1)
                     << d << ", v=" << u << ")" << endl;
                pq.display();
            }

            AdjNode* neighbor = adjList[u];
            while (neighbor != nullptr) {
                int v = neighbor->vertex;
                double w = neighbor->weight;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                    pq.insert(dist[v], v);

                    if (opCount < 5) {
                        opCount++;
                        cout << "Op " << opCount << ": insert(" << fixed << setprecision(1)
                             << dist[v] << ", " << v << ")" << endl;
                        pq.display();
                    }
                }
                neighbor = neighbor->next;
            }
        }

        cout << "\n--- Shortest Distances from Vertex " << start << " (" << names[start] << ") ---" << endl;
        cout << left << setw(10) << "Vertex" << setw(28) << "Location Name" << "Distance (km)" << endl;
        cout << string(52, '-') << endl;
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << left << setw(10) << i << setw(28) << names[i]
                 << fixed << setprecision(1) << dist[i] << " km" << endl;
        }

        int path[NUM_VERTICES];
        int pathLen = 0;
        for (int curr = dest; curr != -1; curr = prev[curr]) {
            path[pathLen++] = curr;
        }

        cout << "\n--- Shortest Path from " << start << " (" << names[start] << ") to "
             << dest << " (" << names[dest] << ") ---" << endl;
        cout << "Path: ";
        for (int i = pathLen - 1; i >= 0; i--) {
            cout << path[i] << " (" << names[path[i]] << ")";
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal Distance: " << fixed << setprecision(1) << dist[dest] << " km" << endl;
    }
};

void buildCityGraph(Graph& g) {
    g.addEdge(0, 1, 2.5);
    g.addEdge(0, 4, 1.8);
    g.addEdge(1, 2, 3.2);
    g.addEdge(1, 4, 2.1);
    g.addEdge(2, 4, 1.5);
    g.addEdge(2, 5, 4.0);
    g.addEdge(2, 6, 3.5);
    g.addEdge(3, 5, 16.5);
    g.addEdge(4, 6, 2.8);
    g.addEdge(5, 6, 5.2);
}

void runPart3() {
    Graph g;
    buildCityGraph(g);
    cout << "\n>>> PART 3: GRAPH REPRESENTATION, BFS AND DFS <<<" << endl;
    g.displayVertices();
    g.displayAdjList();
    g.BFS(START_VERTEX);
    g.DFS(START_VERTEX);
}

void runPart4() {
    Graph g;
    buildCityGraph(g);
    cout << "\n>>> PART 4: DIJKSTRA'S ALGORITHM WITH CUSTOM MIN-HEAP <<<" << endl;
    g.dijkstra(START_VERTEX, DEST_VERTEX);
}

// ==========================================
// PART 5: TOPOLOGICAL SORT & CYCLE DETECTION
// ==========================================
class CourseDAG {
private:
    string courses[NUM_COURSES];
    int adjMatrix[NUM_COURSES][NUM_COURSES];

public:
    CourseDAG() {
        courses[0] = "PF (Programming Fundamentals)";
        courses[1] = "OOP (Object-Oriented Programming)";
        courses[2] = "DSA (Data Structures & Algorithms)";
        courses[3] = "DB (Database Systems)";
        courses[4] = "DAA (Design & Analysis of Algorithms)";
        courses[5] = "OS (Operating Systems)";
        for (int i = 0; i < NUM_COURSES; i++) {
            for (int j = 0; j < NUM_COURSES; j++) {
                adjMatrix[i][j] = 0;
            }
        }
    }

    void addPrerequisite(int from, int to) {
        adjMatrix[from][to] = 1;
    }

    void topologicalSortKahn(const string& label) {
        int inDegree[NUM_COURSES] = {0};
        for (int i = 0; i < NUM_COURSES; i++) {
            for (int j = 0; j < NUM_COURSES; j++) {
                if (adjMatrix[i][j] == 1) inDegree[j]++;
            }
        }

        cout << "\n[" << label << "]" << endl;
        cout << "Initial In-Degrees:" << endl;
        for (int i = 0; i < NUM_COURSES; i++) {
            cout << "  " << i << " - " << left << setw(38) << courses[i]
                 << ": " << inDegree[i] << endl;
        }

        int queue[NUM_COURSES];
        int front = 0, rear = 0;
        for (int i = 0; i < NUM_COURSES; i++) {
            if (inDegree[i] == 0) queue[rear++] = i;
        }

        int order[NUM_COURSES];
        int visitedCount = 0;

        while (front < rear) {
            int u = queue[front++];
            order[visitedCount++] = u;

            for (int v = 0; v < NUM_COURSES; v++) {
                if (adjMatrix[u][v] == 1) {
                    inDegree[v]--;
                    if (inDegree[v] == 0) queue[rear++] = v;
                }
            }
        }

        if (visitedCount != NUM_COURSES) {
            cout << "Result: CYCLE DETECTED! Valid topological sort is NOT possible." << endl;
            cout << "Processed vertices: " << visitedCount << " out of " << NUM_COURSES << endl;
        } else {
            cout << "Result: NO CYCLE (Valid DAG). Topological Order:" << endl;
            for (int i = 0; i < visitedCount; i++) {
                cout << "  " << (i + 1) << ". [" << order[i] << "] " << courses[order[i]] << endl;
            }
        }
    }
};

void runPart5() {
    cout << "\n>>> PART 5: TOPOLOGICAL SORTING & CYCLE DETECTION (KAHN'S ALGORITHM) <<<" << endl;
    CourseDAG dag;
    dag.addPrerequisite(0, 1); // PF -> OOP
    dag.addPrerequisite(1, 2); // OOP -> DSA
    dag.addPrerequisite(1, 3); // OOP -> DB
    dag.addPrerequisite(2, 4); // DSA -> DAA
    dag.addPrerequisite(2, 5); // DSA -> OS
    dag.addPrerequisite(3, 5); // DB -> OS

    dag.topologicalSortKahn("Case A: Acyclic Prerequisite Graph (DAG)");

    // Introduce a cycle: OS -> PF
    cout << "\nAdding cyclic edge: OS (5) -> PF (0)..." << endl;
    dag.addPrerequisite(5, 0);
    dag.topologicalSortKahn("Case B: Cyclic Graph Test");
}

int main() {
    int choice;
    do {
        displayBanner();
        cout << "Select an operation to execute:" << endl;
        cout << "1. Part 1: Hash Table (Chaining & Linear Probing)" << endl;
        cout << "2. Part 2: Binary Search Tree (BST)" << endl;
        cout << "3. Part 3: Graph Representation, BFS and DFS" << endl;
        cout << "4. Part 4: Dijkstra's Algorithm (Custom Min-Heap)" << endl;
        cout << "5. Part 5: Topological Sorting & Cycle Detection" << endl;
        cout << "0. Exit Program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: runPart1(); break;
            case 2: runPart2(); break;
            case 3: runPart3(); break;
            case 4: runPart4(); break;
            case 5: runPart5(); break;
            case 0: cout << "Exiting program. Goodbye!" << endl; break;
            default: cout << "Invalid choice! Please try again." << endl;
        }
        if (choice != 0) {
            cout << "\nPress Enter to return to menu...";
            cin.ignore();
            cin.get();
        }
    } while (choice != 0);

    return 0;
}
