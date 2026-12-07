#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <map>
using namespace std;

int main()
{
    vector<string> students = {
        "Kim", "Lee", "Park", "Kim", "Choi", "Lee"
    };
    queue<string> q;
    stack<string> st;
    set<string> s;
    map<string, int> m;

    for (const string& student : students) {
        q.push(student);
        st.push(student);
        s.insert(student);
        m[student]++;
    }

    cout << "vector: ";
    for (const string& student : students)
        cout << student << " ";
    cout << endl;

    cout << "queue: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;

    cout << "stack: ";
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;

    cout << "set: ";
    for (const string& student : s)
        cout << student << " ";
    cout << endl;

    cout << "map:" << endl;
    for (const auto& entry : m)
        cout << entry.first << ": " << entry.second << endl;

    return 0;
}
