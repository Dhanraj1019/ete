#include <bits/stdc++.h>
using namespace std;

stack<char> st;
unordered_map<string, string> mp;

string check() {
    stack<char> st2;
    string s = "";

    while (!st.empty()) {
        char temp = st.top();
        st.pop();

        s = temp + s;
        st2.push(temp);

        if (mp.find(s) != mp.end()) {
            return s;
        }
    }

    while (!st2.empty()) {
        char t = st2.top();
        st2.pop();
        st.push(t);
    }

    return "";
}

int main() {
    int n;

    cout << "Enter number of pairs in language: " << endl;
    cin >> n;
    cin.ignore();
    char startSymbol;
    while (n > 0) {
    string a, b;

    cout << "Enter left side (LHS): ";
    getline(cin, a);

    cout << "Enter right side (RHS): ";
    getline(cin, b);

    if (a.empty() || b.empty()) {
        cout << "LHS and RHS cannot be empty." << endl;
        continue;
    }

    if (n == 3) {
        startSymbol = a[0];
    }

    mp[b] = a;
    n--;
}

    string test;

    cout << "Enter test string: ";
    getline(cin, test);

    for (int i = 0; i < (int)test.size(); i++) {

        // SHIFT
        st.push(test[i]);

        cout << "Shift: " << test[i] << endl;

        // REDUCE
        while (true) {

            string it = check();

            if (!it.empty()) {
                string lhs = mp[it];

                cout << "Reduce: " << it << " -> " << lhs << endl;

                for (char ch : lhs) {
                    st.push(ch);
                }
            }
            else {
                break;
            }
        }
    }

    while (true) {

        string it = check();

        if (!it.empty()) {

            string lhs = mp[it];

            cout << "Reduce: " << it << " -> " << lhs << endl;

            for (char ch : lhs) {
                st.push(ch);
            }
        }
        else {
            break;
        }
    }

    if (st.size() == 1 && st.top() == startSymbol) {
        cout << "Correct! Successfully reduced." << endl;
        return 0;
    }

    cout << "Incorrect string layout!" << endl;

    return 0;
}