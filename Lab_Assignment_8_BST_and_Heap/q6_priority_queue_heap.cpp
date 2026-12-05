#include <iostream>
#include <limits>
#include <utility>
#include <vector>

using namespace std;

/**
 * Heap-based priority queue supporting both Max-Priority Queue and Min-Priority Queue.
 */
class HeapPriorityQueue {
public:
    explicit HeapPriorityQueue(bool maxHeap) : isMaxHeap(maxHeap) {}

    bool isEmpty() const {
        return heap.empty();
    }

    size_t size() const {
        return heap.size();
    }

    void insert(int key) {
        heap.push_back(key);
        siftUp(static_cast<int>(heap.size()) - 1);
        cout << key << " inserted into priority queue.\n";
    }

    bool peek(int& topVal) const {
        if (heap.empty()) {
            cout << "Priority queue is empty.\n";
            return false;
        }
        topVal = heap[0];
        cout << "Top priority element: " << topVal << "\n";
        return true;
    }

    bool extractTop(int& topVal) {
        if (heap.empty()) {
            cout << "Priority queue underflow! Queue is empty.\n";
            return false;
        }
        topVal = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            siftDown(0);
        }
        cout << "Extracted top element: " << topVal << "\n";
        return true;
    }

    void display() const {
        if (heap.empty()) {
            cout << "Priority queue is empty.\n";
            return;
        }
        cout << "Heap array: ";
        for (size_t i = 0; i < heap.size(); ++i) {
            cout << heap[i];
            if (i + 1 < heap.size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

private:
    vector<int> heap;
    bool isMaxHeap;

    bool hasHigherPriority(int a, int b) const {
        return isMaxHeap ? (a > b) : (a < b);
    }

    void siftUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (hasHigherPriority(heap[idx], heap[parent])) {
                swap(heap[idx], heap[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx) {
        int n = static_cast<int>(heap.size());
        while (true) {
            int best = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;

            if (left < n && hasHigherPriority(heap[left], heap[best])) {
                best = left;
            }
            if (right < n && hasHigherPriority(heap[right], heap[best])) {
                best = right;
            }
            if (best == idx) {
                break;
            }
            swap(heap[idx], heap[best]);
            idx = best;
        }
    }
};

bool readInt(int& value) {
    if (cin >> value) {
        return true;
    }
    if (cin.eof()) {
        return false;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

int main() {
    int mode = 0;
    while (true) {
        cout << "Choose Priority Queue type:\n"
             << "1. Max-Priority Queue\n"
             << "2. Min-Priority Queue\n"
             << "Enter choice (1 or 2): ";
        if (!readInt(mode)) {
            if (cin.eof()) {
                return 0;
            }
            cout << "Invalid input.\n";
            continue;
        }
        if (mode == 1 || mode == 2) {
            break;
        }
        cout << "Please enter 1 or 2.\n";
    }

    HeapPriorityQueue pq(mode == 1);
    int choice = -1;
    while (true) {
        cout << "\n--- " << (mode == 1 ? "Max" : "Min") << "-Priority Queue Menu ---\n"
             << "1. insert()\n"
             << "2. extractTop()\n"
             << "3. peek()\n"
             << "4. isEmpty()\n"
             << "5. size()\n"
             << "6. display()\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!readInt(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid input.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting.\n";
            break;
        }

        int val = 0;
        switch (choice) {
            case 1:
                cout << "Enter integer to insert: ";
                if (readInt(val)) {
                    pq.insert(val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 2:
                pq.extractTop(val);
                break;
            case 3:
                pq.peek(val);
                break;
            case 4:
                cout << (pq.isEmpty() ? "Priority queue is empty.\n"
                                      : "Priority queue is not empty.\n");
                break;
            case 5:
                cout << "Size: " << pq.size() << "\n";
                break;
            case 6:
                pq.display();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 6.\n";
                break;
        }
    }

    return 0;
}
