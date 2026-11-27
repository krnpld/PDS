#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// Очередь по приоритетам
class MaxPriorityQueue {
private:
    static const int MAX_SIZE = 100;
    int pyramid[MAX_SIZE];
    int n;

    void swapElements(int i, int j) {
        int t = pyramid[i];
        pyramid[i] = pyramid[j];
        pyramid[j] = t;
    }

public:
    MaxPriorityQueue() : n(0) {}

    void clear() {
        n = 0;
    }

    bool isEmpty() const {
        return n == 0;
    }

    int size() const {
        return n;
    }

    void add(int x) {
        if (n >= MAX_SIZE) {
            cout << "Ошибка: пирамида переполнена!" << endl;
            return;
        }
        n++;
        int i = n - 1;
        pyramid[i] = x;
        while (i > 0 && pyramid[i] > pyramid[(i - 1) / 2]) {
            swapElements(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    int top() const {
        if (n == 0) {
            cout << "Ошибка: пирамида пуста!" << endl;
            return -1;
        }
        return pyramid[0];
    }

    void pop() {
        if (n == 0) {
            cout << "Ошибка: пирамида пуста!" << endl;
            return;
        }
        pyramid[0] = pyramid[n - 1];
        n--;
        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < n && pyramid[left] > pyramid[largest]) {
                largest = left;
            }
            if (right < n && pyramid[right] > pyramid[largest]) {
                largest = right;
            }
            if (largest != i) {
                swapElements(i, largest);
                i = largest;
            } else {
                break;
            }
        }
    }

    void displayPyramid() const {
        cout << "Пирамида (n = " << n << "): ";
        for (int i = 0; i < n; i++) {
            cout << pyramid[i] << " ";
        }
        cout << endl;
    }
};

// Пирамидальная сортировка массива
void heapSortDescending(vector<int>& arr) {
    MaxPriorityQueue pq;
    for (int x : arr) {
        pq.add(x);
    }
    for (size_t i = 0; i < arr.size(); i++) {
        arr[i] = pq.top();
        pq.pop();
    }
}

// Алгоритм Крускала
struct Edge {
    int u;
    int v;
    int weight;
};

class MinEdgeHeap {
private:
    vector<Edge> heap;

    void swapEdges(int i, int j) {
        Edge t = heap[i];
        heap[i] = heap[j];
        heap[j] = t;
    }

public:
    bool isEmpty() const {
        return heap.empty();
    }

    void add(const Edge& e) {
        heap.push_back(e);
        int i = static_cast<int>(heap.size()) - 1;
        while (i > 0 && heap[i].weight < heap[(i - 1) / 2].weight) {
            swapEdges(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    Edge top() const {
        return heap[0];
    }

    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        int n = static_cast<int>(heap.size());
        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < n && heap[left].weight < heap[smallest].weight) {
                smallest = left;
            }
            if (right < n && heap[right].weight < heap[smallest].weight) {
                smallest = right;
            }
            if (smallest != i) {
                swapEdges(i, smallest);
                i = smallest;
            } else {
                break;
            }
        }
    }
};

struct UnionFind {
    vector<int> parent;
    UnionFind(int n) : parent(n) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    bool unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return false;
        parent[rb] = ra;
        return true;
    }
};

void runKruskal(int vertexCount, const vector<Edge>& edges) {
    MinEdgeHeap edgeHeap;
    for (const auto& e : edges) {
        edgeHeap.add(e);
    }

    UnionFind uf(vertexCount);
    vector<Edge> mst;
    int totalWeight = 0;

    cout << "\n--- Трассировка алгоритма Крускала ---" << endl;
    while (!edgeHeap.isEmpty() && static_cast<int>(mst.size()) < vertexCount - 1) {
        Edge current = edgeHeap.top();
        edgeHeap.pop();

        if (uf.unite(current.u, current.v)) {
            mst.push_back(current);
            totalWeight += current.weight;
            cout << "Добавлено ребро (" << current.u << " - " << current.v
                 << "), вес: " << current.weight << endl;
        } else {
            cout << "Пропущено ребро (" << current.u << " - " << current.v
                 << "), вес: " << current.weight << " (образует цикл)" << endl;
        }
    }

    cout << "\nИтоговый каркас (MST):" << endl;
    for (const auto& e : mst) {
        cout << "  " << e.u << " -- " << e.v << " [вес " << e.weight << "]" << endl;
    }
    cout << "Суммарный вес каркаса: " << totalWeight << endl;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    srand(static_cast<unsigned>(time(nullptr)));

    cout << "--- Очередь по приоритетам ---" << endl;
    MaxPriorityQueue pq;
    int values[] = {45, 12, 82, 37, 95, 10, 70};
    for (int v : values) {
        pq.add(v);
    }
    pq.displayPyramid();
    cout << "Максимум (top): " << pq.top() << endl;
    pq.pop();
    cout << "После удаления максимума (pop):" << endl;
    pq.displayPyramid();

    cout << "\n--- Пирамидальная сортировка массива ---" << endl;
    vector<int> arr(12);
    cout << "Исходный массив: ";
    for (int& x : arr) {
        x = rand() % 100;
        cout << x << " ";
    }
    cout << endl;

    heapSortDescending(arr);
    cout << "Отсортированный массив (по убыванию): ";
    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;

    cout << "\n---Каркас взвешенного графа (Крускал)---" << endl;
    int V = 9;
    vector<Edge> graphEdges = {
        {0, 1, 4}, {0, 7, 8}, {1, 2, 8}, {1, 7, 11},
        {2, 3, 7}, {2, 8, 2}, {2, 5, 4}, {3, 4, 9},
        {3, 5, 14}, {4, 5, 10}, {5, 6, 2}, {6, 7, 1},
        {6, 8, 6}, {7, 8, 7}
    };
    runKruskal(V, graphEdges);

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}