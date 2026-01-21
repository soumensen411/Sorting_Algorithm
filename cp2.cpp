#include <bits/stdc++.h>
using namespace std;

// ============================================
// 1. NUMBER THEORY (7 marks)
// ============================================

// Primality Check - O(sqrt(n))
bool isPrime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

// Sieve of Eratosthenes - O(n log log n)
vector<bool> sieve(int n) {
    vector<bool> prime(n + 1, true);
    prime[0] = prime[1] = false;
    for (int i = 2; i * i <= n; i++) {
        if (prime[i]) {
            for (int j = i * i; j <= n; j += i)
                prime[j] = false;
        }
    }
    return prime;
}

// Generate primes up to n
vector<int> generatePrimes(int n) {
    vector<bool> prime = sieve(n);
    vector<int> primes;
    for (int i = 2; i <= n; i++)
        if (prime[i]) primes.push_back(i);
    return primes;
}

// Prime Factorization - O(sqrt(n))
vector<pair<int, int>> primeFactorization(int n) {
    vector<pair<int, int>> factors;
    for (int i = 2; i * i <= n; i++) {
        int cnt = 0;
        while (n % i == 0) {
            cnt++;
            n /= i;
        }
        if (cnt > 0) factors.push_back({i, cnt});
    }
    if (n > 1) factors.push_back({n, 1});
    return factors;
}

// BigMod - (base^exp) % mod - O(log exp)
long long bigmod(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// GCD - O(log(min(a,b)))
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

// LCM
long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b;
}

// ============================================
// 2. BINARY SEARCH (8 marks)
// ============================================

// Basic Binary Search - O(log n)
int binarySearch(vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1; // not found
}

// Lower Bound - first element >= target
int lowerBound(vector<int>& arr, int target) {
    int left = 0, right = arr.size();
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target) left = mid + 1;
        else right = mid;
    }
    return left;
}

// Upper Bound - first element > target
int upperBound(vector<int>& arr, int target) {
    int left = 0, right = arr.size();
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] <= target) left = mid + 1;
        else right = mid;
    }
    return left;
}

// Binary Search on Answer (example: finding square root)
int sqrtBS(int n) {
    int left = 0, right = n, ans = 0;
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        if (mid * mid <= n) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return ans;
}

// ============================================
// 3. SORTING (8 marks)
// ============================================

// Merge Sort - O(n log n)
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> L(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> R(arr.begin() + mid + 1, arr.begin() + right + 1);
    
    int i = 0, j = 0, k = left;
    while (i < L.size() && j < R.size()) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < L.size()) arr[k++] = L[i++];
    while (j < R.size()) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Quick Sort - O(n log n) average
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// STL Comparator Examples
struct Person {
    string name;
    int age;
};

// Custom comparator for sorting
bool compareByAge(const Person& a, const Person& b) {
    return a.age < b.age;
}

void sortingExamples() {
    // Sort array
    vector<int> arr = {5, 2, 8, 1, 9};
    sort(arr.begin(), arr.end()); // ascending
    sort(arr.begin(), arr.end(), greater<int>()); // descending
    
    // Sort with custom comparator
    vector<Person> people = {{"Alice", 25}, {"Bob", 20}};
    sort(people.begin(), people.end(), compareByAge);
    
    // Lambda comparator
    sort(people.begin(), people.end(), 
         [](const Person& a, const Person& b) {
             return a.name < b.name;
         });
}

// ============================================
// 4. GRAPH (7 marks)
// ============================================

// Adjacency Matrix
class GraphMatrix {
    int V;
    vector<vector<int>> adj;
public:
    GraphMatrix(int V) : V(V), adj(V, vector<int>(V, 0)) {}
    
    void addEdge(int u, int v, int weight = 1) {
        adj[u][v] = weight;
        // For undirected: adj[v][u] = weight;
    }
    
    void printGraph() {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
    }
};

// Adjacency List
class GraphList {
    int V;
    vector<vector<int>> adj;
public:
    GraphList(int V) : V(V), adj(V) {}
    
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        // For undirected: adj[v].push_back(u);
    }
    
    // BFS - O(V + E)
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        cout << "BFS: ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }
    
    // DFS - O(V + E)
    void DFSUtil(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << u << " ";
        
        for (int v : adj[u]) {
            if (!visited[v])
                DFSUtil(v, visited);
        }
    }
    
    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "DFS: ";
        DFSUtil(start, visited);
        cout << endl;
    }
    
    // Find shortest path using BFS
    int shortestPath(int start, int end) {
        vector<bool> visited(V, false);
        vector<int> dist(V, -1);
        queue<int> q;
        
        visited[start] = true;
        dist[start] = 0;
        q.push(start);
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    dist[v] = dist[u] + 1;
                    q.push(v);
                    if (v == end) return dist[v];
                }
            }
        }
        return -1; // no path
    }
    
    // Check if graph is connected (using DFS)
    bool isConnected() {
        vector<bool> visited(V, false);
        DFSUtil(0, visited);
        for (bool v : visited)
            if (!v) return false;
        return true;
    }
    
    // Detect cycle in directed graph
    bool isCyclicUtil(int u, vector<bool>& visited, vector<bool>& recStack) {
        visited[u] = true;
        recStack[u] = true;
        
        for (int v : adj[u]) {
            if (!visited[v] && isCyclicUtil(v, visited, recStack))
                return true;
            else if (recStack[v])
                return true;
        }
        
        recStack[u] = false;
        return false;
    }
    
    bool hasCycle() {
        vector<bool> visited(V, false);
        vector<bool> recStack(V, false);
        
        for (int i = 0; i < V; i++)
            if (!visited[i] && isCyclicUtil(i, visited, recStack))
                return true;
        return false;
    }
};

// ============================================
// MAIN - EXAMPLES
// ============================================

int main() {
    cout << "=== NUMBER THEORY ===" << endl;
    cout << "Is 17 prime? " << (isPrime(17) ? "Yes" : "No") << endl;
    
    vector<int> primes = generatePrimes(30);
    cout << "Primes up to 30: ";
    for (int p : primes) cout << p << " ";
    cout << endl;
    
    auto factors = primeFactorization(60);
    cout << "Prime factors of 60: ";
    for (auto [p, cnt] : factors) 
        cout << p << "^" << cnt << " ";
    cout << endl;
    
    cout << "2^10 mod 1000 = " << bigmod(2, 10, 1000) << endl;
    
    cout << "\n=== BINARY SEARCH ===" << endl;
    vector<int> arr = {1, 3, 5, 7, 9, 11};
    cout << "Binary search for 7: index " << binarySearch(arr, 7) << endl;
    cout << "Lower bound of 6: index " << lowerBound(arr, 6) << endl;
    cout << "Upper bound of 7: index " << upperBound(arr, 7) << endl;
    
    cout << "\n=== SORTING ===" << endl;
    vector<int> arr1 = {5, 2, 8, 1, 9};
    mergeSort(arr1, 0, arr1.size() - 1);
    cout << "Merge sorted: ";
    for (int x : arr1) cout << x << " ";
    cout << endl;
    
    vector<int> arr2 = {5, 2, 8, 1, 9};
    quickSort(arr2, 0, arr2.size() - 1);
    cout << "Quick sorted: ";
    for (int x : arr2) cout << x << " ";
    cout << endl;
    
    cout << "\n=== GRAPH ===" << endl;
    GraphList g(5);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(3, 4);
    
    g.BFS(0);
    g.DFS(0);
    cout << "Shortest path 0->4: " << g.shortestPath(0, 4) << endl;
    
    return 0;
}
