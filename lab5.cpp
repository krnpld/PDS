#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <windows.h>

using namespace std;

class IGraph {
public:
    virtual bool containsEdge(int v1, int v2) const = 0;
    virtual int size() const = 0;
    virtual void addEdge(int v1, int v2) = 0;
    virtual ~IGraph() = default;
};

class MatrixGraph : public IGraph {
private:
    vector<vector<int>> matrix;
    int vertexCount;

public:
    MatrixGraph(int n) : vertexCount(n), matrix(n, vector<int>(n, 0)) {}

    void addEdge(int v1, int v2) override {
        if (v1 >= 0 && v1 < vertexCount && v2 >= 0 && v2 < vertexCount) {
            matrix[v1][v2] = 1;
            matrix[v2][v1] = 1;
        }
    }

    bool containsEdge(int v1, int v2) const override {
        return matrix[v1][v2] == 1;
    }

    int size() const override {
        return vertexCount;
    }
};

class IGraphSearchStructure {
public:
    virtual void addVertex(int v) = 0;
    virtual int currentVertex() const = 0;
    virtual void removeCurrentVertex() = 0;
    virtual bool isEmpty() const = 0;
    virtual void print() const = 0;
    virtual ~IGraphSearchStructure() = default;
};

class GraphQueue : public IGraphSearchStructure {
private:
    deque<int> q;
public:
    void addVertex(int v) override { q.push_back(v); }
    int currentVertex() const override { return q.front(); }
    void removeCurrentVertex() override { q.pop_front(); }
    bool isEmpty() const override { return q.empty(); }
    void print() const override {
        cout << "Очередь: [ ";
        for (int v : q) cout << v << " ";
        cout << "]";
    }
};

class GraphStack : public IGraphSearchStructure {
private:
    vector<int> s;
public:
    void addVertex(int v) override { s.push_back(v); }
    int currentVertex() const override { return s.back(); }
    void removeCurrentVertex() override { s.pop_back(); }
    bool isEmpty() const override { return s.empty(); }
    void print() const override {
        cout << "Стек:    [ ";
        for (int v : s) cout << v << " ";
        cout << "]";
    }
};

struct GraphSearchResult {
    vector<int> traversalOrder;
    vector<pair<int, int>> spanningTreeEdges;
};

class GraphSearcher {
private:
    const IGraph& graph;
    vector<bool> visited;

    int getNextUnvisited(int current) {
        for (int i = 0; i < graph.size(); i++) {
            if (!visited[i] && graph.containsEdge(current, i)) {
                return i;
            }
        }
        return -1;
    }

public:
    GraphSearcher(const IGraph& g) : graph(g) {}

    GraphSearchResult search(int startVertex, IGraphSearchStructure& structure) {
        GraphSearchResult res;
        visited.assign(graph.size(), false);

        structure.addVertex(startVertex);
        res.traversalOrder.push_back(startVertex);
        visited[startVertex] = true;

        cout << "\n--- Трассировка ---" << endl;
        while (!structure.isEmpty()) {
            structure.print();
            int curr = structure.currentVertex();
            int nxt = getNextUnvisited(curr);

            if (nxt > -1) {
                visited[nxt] = true;
                res.traversalOrder.push_back(nxt);
                res.spanningTreeEdges.push_back({curr, nxt});
                cout << "  -> Новая вершина: " << nxt 
                     << " | Ребро каркаса: " << curr << "-" << nxt << endl;
                structure.addVertex(nxt);
            } else {
                cout << "  -> Неоткрытых смежных нет, удаляем " << curr << endl;
                structure.removeCurrentVertex();
            }
        }
        return res;
    }
};

void printResult(const string& title, const GraphSearchResult& res) {
    cout << "\n--- " << title << " ---" << endl;
    cout << "Порядок обхода: ";
    for (size_t i = 0; i < res.traversalOrder.size(); ++i) {
        cout << res.traversalOrder[i] << (i + 1 < res.traversalOrder.size() ? ", " : "");
    }
    cout << "\nРебра каркаса (мин. покрыв. дерева): ";
    for (size_t i = 0; i < res.spanningTreeEdges.size(); ++i) {
        cout << res.spanningTreeEdges[i].first << "-" << res.spanningTreeEdges[i].second
             << (i + 1 < res.spanningTreeEdges.size() ? ", " : "");
    }
    cout << "\n" << endl;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    MatrixGraph graph(8);
    graph.addEdge(0, 2);
    graph.addEdge(2, 3);
    graph.addEdge(2, 6);
    graph.addEdge(2, 4);
    graph.addEdge(3, 5);
    graph.addEdge(5, 1);
    graph.addEdge(6, 1);
    graph.addEdge(4, 7);
    graph.addEdge(7, 1);

    int startVertex;
    cout << "Введите стартовую вершину (от 0 до " << graph.size() - 1 << "): ";
    cin >> startVertex;

    if (startVertex < 0 || startVertex >= graph.size()) {
        cout << "Ошибка: некорректный номер вершины!" << endl;
        return 1;
    }

    GraphSearcher searcher(graph);

    GraphQueue bfsQueue;
    GraphSearchResult bfsRes = searcher.search(startVertex, bfsQueue);
    printResult("Результат обхода в ширину", bfsRes);

    GraphStack dfsStack;
    GraphSearchResult dfsRes = searcher.search(startVertex, dfsStack);
    printResult("Результат обхода в глубину", dfsRes);

    return 0;
}