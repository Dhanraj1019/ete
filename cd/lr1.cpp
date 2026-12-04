
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <iomanip>
using namespace std;

struct production {
    char lhs;
    string rhs;
};

struct item {
    int prod, dot;
    char look;

    bool operator<(const item &x) const {
        if (prod != x.prod)
            return prod < x.prod;

        if (dot != x.dot)
            return dot < x.dot;

        return look < x.look;
    }
};

vector<production> p;
set<char> nt, t;
set<char> first[128];

map<pair<int, char>, string> action;
map<pair<int, char>, int> go;

bool conflict = false;

// Check non-terminal
bool isnonterminal(char c) {
    return nt.find(c) != nt.end();
}

// Find FIRST of a string
set<char> findfirst(string s) {
    set<char> ans;

    if (s.empty()) {
        ans.insert('@');
        return ans;
    }

    bool nullable = true;

    for (int i = 0; i < s.size(); i++) {

        char c = s[i];

        if (!isnonterminal(c)) {
            ans.insert(c);
            nullable = false;
            break;
        }

        for (char x : first[c]) {
            if (x != '@')
                ans.insert(x);
        }

        if (first[c].find('@') == first[c].end()) {
            nullable = false;
            break;
        }
    }

    if (nullable)
        ans.insert('@');

    return ans;
}

// Calculate FIRST
void calculatefirst() {
    bool change = true;

    while (change) {
        change = false;

        for (int i = 0; i < p.size(); i++) {

            set<char> temp = findfirst(p[i].rhs);

            for (char x : temp) {

                if (first[p[i].lhs].insert(x).second)
                    change = true;
            }
        }
    }
}

// Find closure
set<item> closure(set<item> v) {
    bool change = true;

    while (change) {
        change = false;

        set<item> add;

        for (set<item>::iterator it = v.begin(); it != v.end(); it++) {

            item x = *it;

            string s = p[x.prod].rhs;

            if (x.dot >= s.size())
                continue;

            char b = s[x.dot];

            if (!isnonterminal(b))
                continue;

            string beta = s.substr(x.dot + 1);
            beta += x.look;

            set<char> temp = findfirst(beta);

            for (int i = 0; i < p.size(); i++) {

                if (p[i].lhs == b) {

                    for (char a : temp) {

                        if (a != '@') {

                            item y = {i, 0, a};

                            if (v.find(y) == v.end())
                                add.insert(y);
                        }
                    }
                }
            }
        }

        for (set<item>::iterator it = add.begin(); it != add.end(); it++) {

            if (v.insert(*it).second)
                change = true;
        }
    }

    return v;
}

// Find GOTO
set<item> findgoto(set<item> v, char c) {
    set<item> ans;

    for (set<item>::iterator it = v.begin(); it != v.end(); it++) {

        item x = *it;

        string s = p[x.prod].rhs;

        if (x.dot < s.size() && s[x.dot] == c) {

            item y = {x.prod, x.dot + 1, x.look};

            ans.insert(y);
        }
    }

    if (ans.empty())
        return ans;

    return closure(ans);
}

// Display item set
void showitems(set<item> v, int n) {

    cout << "\nI" << n << ":\n";

    for (set<item>::iterator it = v.begin(); it != v.end(); it++) {

        item x = *it;

        cout << p[x.prod].lhs << " -> ";

        string s = p[x.prod].rhs;

        for (int i = 0; i <= s.size(); i++) {

            if (i == x.dot)
                cout << ".";

            if (i < s.size())
                cout << s[i];
        }

        cout << ", " << x.look << endl;
    }
}

// Add ACTION entry
void setaction(int state, char c, string val) {

    pair<int, char> key = make_pair(state, c);

    if (action.find(key) != action.end()) {

        if (action[key] != val) {

            cout << "\nConflict in state " << state;
            cout << " on symbol " << c << endl;

            conflict = true;
        }
    }
    else {
        action[key] = val;
    }
}

// Display production
void showproduction(int n) {

    cout << p[n].lhs << " -> ";

    if (p[n].rhs.empty())
        cout << "epsilon";
    else
        cout << p[n].rhs;
}

int main() {

    int n;

    cout << "Enter number of productions: ";
    cin >> n;

    cout << "\nEnter productions as: LHS RHS\n";
    cout << "Use @ for epsilon\n";

    vector<production> original;

    // Input grammar
    for (int i = 0; i < n; i++) {

        char lhs;
        string rhs;

        cin >> lhs >> rhs;

        if (rhs == "@")
            rhs = "";

        production x = {lhs, rhs};

        original.push_back(x);
        nt.insert(lhs);
    }

    char start = original[0].lhs;

    // Find unused start symbol
    char aug = 'Z';

    while (nt.find(aug) != nt.end()) {
        aug--;

        if (aug < 'A') {
            cout << "No unused uppercase symbol.\n";
            return 0;
        }
    }

    // Add augmented production
    p.push_back({aug, string(1, start)});

    for (int i = 0; i < original.size(); i++)
        p.push_back(original[i]);

    // Find terminals
    for (int i = 0; i < p.size(); i++) {

        for (int j = 0; j < p[i].rhs.size(); j++) {

            char c = p[i].rhs[j];

            if (!isnonterminal(c))
                t.insert(c);
        }
    }

    t.insert('$');

    // Calculate FIRST
    calculatefirst();

    cout << "\nFIRST SETS\n";

    for (char c : nt) {

        cout << "FIRST(" << c << ") = { ";

        for (char x : first[c]) {

            if (x == '@')
                cout << "epsilon ";
            else
                cout << x << " ";
        }

        cout << "}\n";
    }

    // Create initial state
    vector<set<item>> states;

    map<set<item>, int> stateid;

    map<pair<int, char>, int> trans;

    set<item> initial;

    initial.insert({0, 0, '$'});

    initial = closure(initial);

    states.push_back(initial);
    stateid[initial] = 0;

    // Generate all states
    for (int i = 0; i < states.size(); i++) {

        // Check terminals
        for (char c : t) {

            if (c == '$')
                continue;

            set<item> temp = findgoto(states[i], c);

            if (temp.empty())
                continue;

            if (stateid.find(temp) == stateid.end()) {

                int id = states.size();

                stateid[temp] = id;
                states.push_back(temp);
            }

            trans[make_pair(i, c)] = stateid[temp];
        }

        // Check non-terminals
        for (char c : nt) {

            set<item> temp = findgoto(states[i], c);

            if (temp.empty())
                continue;

            if (stateid.find(temp) == stateid.end()) {

                int id = states.size();

                stateid[temp] = id;
                states.push_back(temp);
            }

            trans[make_pair(i, c)] = stateid[temp];
        }
    }

    // Display canonical collection
    cout << "\nCANONICAL LR(1) COLLECTION\n";

    for (int i = 0; i < states.size(); i++)
        showitems(states[i], i);

    // Generate ACTION and GOTO tables
    for (int i = 0; i < states.size(); i++) {

        for (set<item>::iterator it = states[i].begin();
             it != states[i].end(); it++) {

            item x = *it;

            string s = p[x.prod].rhs;

            // Dot is before a symbol
            if (x.dot < s.size()) {

                char c = s[x.dot];

                if (t.find(c) != t.end() && c != '$') {

                    pair<int, char> key = make_pair(i, c);

                    if (trans.find(key) != trans.end()) {

                        string val = "s" +
                            to_string(trans[key]);

                        setaction(i, c, val);
                    }
                }
            }

            // Dot is at the end
            else {

                if (x.prod == 0 && x.look == '$') {

                    setaction(i, '$', "acc");
                }
                else {

                    string val = "r" + to_string(x.prod);

                    setaction(i, x.look, val);
                }
            }
        }
    }

    // Fill GOTO table
    for (map<pair<int, char>, int>::iterator it = trans.begin();
         it != trans.end(); it++) {

        int state = it->first.first;
        char c = it->first.second;

        if (nt.find(c) != nt.end())
            go[make_pair(state, c)] = it->second;
    }

    // Display ACTION table
    cout << "\nACTION TABLE\n";

    cout << left << setw(8) << "State";

    for (char c : t)
        cout << setw(10) << c;

    cout << endl;

    for (int i = 0; i < states.size(); i++) {

        cout << left << setw(8) << i;

        for (char c : t) {

            pair<int, char> key = make_pair(i, c);

            if (action.find(key) != action.end())
                cout << setw(10) << action[key];
            else
                cout << setw(10) << "-";
        }

        cout << endl;
    }

    // Display GOTO table
    cout << "\nGOTO TABLE\n";

    cout << left << setw(8) << "State";

    for (char c : nt)
        cout << setw(10) << c;

    cout << endl;

    for (int i = 0; i < states.size(); i++) {

        cout << left << setw(8) << i;

        for (char c : nt) {

            pair<int, char> key = make_pair(i, c);

            if (go.find(key) != go.end())
                cout << setw(10) << go[key];
            else
                cout << setw(10) << "-";
        }

        cout << endl;
    }

    if (conflict) {

        cout << "\nGrammar is NOT LR(1).\n";
        return 0;
    }

    cout << "\nGrammar is LR(1).\n";

    // Input string
    string input;

    cout << "\nEnter input string: ";
    cin >> input;

    input += '$';

    vector<int> st;

    st.push_back(0);

    int pos = 0;

    cout << "\nPARSING STEPS\n";

    cout << left << setw(20) << "Stack"
         << setw(20) << "Input"
         << "Action\n";

    while (true) {

        int state = st.back();

        char c = input[pos];

        pair<int, char> key = make_pair(state, c);

        // Display stack
        string stacktext = "";

        for (int i = 0; i < st.size(); i++)
            stacktext += to_string(st[i]) + " ";

        string remaining = input.substr(pos);

        if (action.find(key) == action.end()) {

            cout << left << setw(20) << stacktext
                 << setw(20) << remaining
                 << "ERROR\n";

            cout << "\nSTRING REJECTED\n";
            break;
        }

        string val = action[key];

        cout << left << setw(20) << stacktext
             << setw(20) << remaining
             << val << endl;

        // Accept
        if (val == "acc") {

            cout << "\nSTRING ACCEPTED\n";
            break;
        }

        // Shift
        if (val[0] == 's') {

            int next = stoi(val.substr(1));

            st.push_back(next);

            pos++;
        }

        // Reduce
        else if (val[0] == 'r') {

            int r = stoi(val.substr(1));

            production x = p[r];

            int len = x.rhs.size();

            // Pop states
            for (int i = 0; i < len; i++) {

                if (st.empty()) {
                    cout << "Stack error\n";
                    return 0;
                }

                st.pop_back();
            }

            pair<int, char> gkey =
                make_pair(st.back(), x.lhs);

            if (go.find(gkey) == go.end()) {

                cout << "Missing GOTO entry\n";
                cout << "STRING REJECTED\n";
                break;
            }

            st.push_back(go[gkey]);

            cout << "Reduce: ";
            showproduction(r);
            cout << endl;
        }
    }

    return 0;
}
