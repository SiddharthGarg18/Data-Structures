#include <iostream>
#include <queue>
#include <sstream>
#include <string>

using namespace std;

/**
 * Interleaves the first half of queue q with its second half in place.
 * Returns false if the queue has an odd number of elements.
 */
bool interleaveQueue(queue<int>& q) {
    if (q.size() % 2 != 0) {
        return false;
    }

    size_t halfSize = q.size() / 2;
    queue<int> firstHalf;

    for (size_t i = 0; i < halfSize; ++i) {
        firstHalf.push(q.front());
        q.pop();
    }

    while (!firstHalf.empty()) {
        q.push(firstHalf.front());
        firstHalf.pop();

        q.push(q.front());
        q.pop();
    }

    return true;
}

int main() {
    string line;
    cout << "Enter space-separated integers (even count, e.g., 4 7 11 20 5 9): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    queue<int> q;
    int value = 0;
    while (iss >> value) {
        q.push(value);
    }

    if (!iss.eof()) {
        cout << "Error: Invalid integer in input.\n";
        return 1;
    }

    if (q.empty()) {
        cout << "Queue is empty.\n";
        return 0;
    }

    if (!interleaveQueue(q)) {
        cout << "Error: Queue must contain an even number of elements.\n";
        return 1;
    }

    cout << "Interleaved queue: ";
    while (!q.empty()) {
        cout << q.front();
        q.pop();
        if (!q.empty()) {
            cout << " ";
        }
    }
    cout << "\n";
    return 0;
}
