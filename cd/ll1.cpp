
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <stack>
#include <sstream>
#include <iomanip>
using namespace std;

map<string, vector<vector<string>>> grammar;
set<string> nt;

map<string, set<string>> firstset;
map<string, set<string>> followset;

map<string, map<string, vector<string>>> table;

string eps = "#";
string endmark = "$";

// Check whether symbol is non-terminal
bool isnonterminal(string s) {
    return nt.find(s) != nt.end();
}

// Find FIRST of a production
set<string> findfirst(vector<string> v) {
    set<string> ans;

    if (v.empty()) {
        ans.insert(eps);
        return ans;
    }

    bool nullable = true;

    for (int i = 0; i < v.size(); i++) {

        string s = v[i];

        if (s == eps)
            continue;

        if (!isnonterminal(s)) {
            ans.insert(s);
            nullable = false;
            break;
        }

        for (string x : firstset[s]) {
            if (x != eps)
                ans.insert(x);
        }

        if (firstset[s].find(eps) == firstset[s].end()) {
            nullable = false;
            break;
        }
    }

    if (nullable)
        ans.insert(eps);

    return ans;
}

// Calculate FIRST sets
void calculatefirst() {
    bool change = true;

    while (change) {
        change = false;

        for (auto x : grammar) {

            string a = x.first;

            for (int i = 0; i < x.second.size(); i++) {

                set<string> temp = findfirst(x.second[i]);

                for (string s : temp) {

                    if (firstset[a].insert(s).second)
                        change = true;
                }
            }
        }
    }
}

// Calculate FOLLOW sets
void calculatefollow(string start) {

    followset[start].insert(endmark);

    bool change = true;

    while (change) {
        change = false;

        for (auto x : grammar) {

            string a = x.first;

            for (int i = 0; i < x.second.size(); i++) {

                vector<string> v = x.second[i];

                for (int j = 0; j < v.size(); j++) {

                    string b = v[j];

                    if (!isnonterminal(b))
                        continue;

                    vector<string> beta;

                    for (int k = j + 1; k < v.size(); k++)
                        beta.push_back(v[k]);

                    set<string> temp = findfirst(beta);

                    // Add FIRST(beta) except epsilon
                    for (string s : temp) {

                        if (s != eps) {
                            if (followset[b].insert(s).second)
                                change = true;
                        }
                    }

                    // Add FOLLOW(A) if beta has epsilon
                    if (temp.find(eps) != temp.end()) {

                        for (string s : followset[a]) {

                            if (followset[b].insert(s).second)
                                change = true;
                        }
                    }
                }
            }
        }
    }
}

// Print FIRST sets
void showfirst() {
    cout << "\nFIRST SETS\n";

    for (string s : nt) {

        cout << "FIRST(" << s << ") = { ";

        for (string x : firstset[s])
            cout << x << " ";

        cout << "}\n";
    }
}

// Print FOLLOW sets
void showfollow() {
    cout << "\nFOLLOW SETS\n";

    for (string s : nt) {

        cout << "FOLLOW(" << s << ") = { ";

        for (string x : followset[s])
            cout << x << " ";

        cout << "}\n";
    }
}

// Convert production into string
string showproduction(string a, vector<string> v) {

    string s = a + " -> ";

    for (int i = 0; i < v.size(); i++)
        s += v[i] + " ";

    return s;
}

// Generate LL(1) parsing table
bool maketable() {

    bool valid = true;

    for (auto x : grammar) {

        string a = x.first;

        for (int i = 0; i < x.second.size(); i++) {

            vector<string> v = x.second[i];

            set<string> temp = findfirst(v);

            for (string s : temp) {

                if (s == eps)
                    continue;

                if (table[a].find(s) != table[a].end()) {
                    cout << "\nLL(1) Conflict at M["
                         << a << "," << s << "]\n";

                    valid = false;
                }
                else {
                    table[a][s] = v;
                }
            }

            // If epsilon is present, use FOLLOW
            if (temp.find(eps) != temp.end()) {

                for (string s : followset[a]) {

                    if (table[a].find(s) != table[a].end()) {

                        cout << "\nLL(1) Conflict at M["
                             << a << "," << s << "]\n";

                        valid = false;
                    }
                    else {
                        table[a][s] = v;
                    }
                }
            }
        }
    }

    return valid;
}

// Display parsing table
void showtable() {

    set<string> terminals;

    for (auto x : table) {

        for (auto y : x.second)
            terminals.insert(y.first);
    }

    cout << "\nLL(1) PARSING TABLE\n";

    cout << left << setw(10) << "NT";

    for (string s : terminals)
        cout << setw(18) << s;

    cout << endl;

    for (string a : nt) {

        cout << left << setw(10) << a;

        for (string s : terminals) {

            if (table[a].find(s) != table[a].end()) {

                cout << setw(18)
                     << showproduction(a, table[a][s]);
            }
            else {
                cout << setw(18) << "-";
            }
        }

        cout << endl;
    }
}

// Convert stack into string
string stackdisplay(stack<string> st) {

    vector<string> v;

    while (!st.empty()) {
        v.push_back(st.top());
        st.pop();
    }

    string s = "";

    for (int i = v.size() - 1; i >= 0; i--)
        s += v[i] + " ";

    return s;
}

// Display remaining input
string inputdisplay(vector<string> v, int pos) {

    string s = "";

    for (int i = pos; i < v.size(); i++)
        s += v[i] + " ";

    return s;
}

// Predictive parsing
bool parse(vector<string> input, string start) {

    input.push_back(endmark);

    stack<string> st;

    st.push(endmark);
    st.push(start);

    int pos = 0;
    int step = 1;

    cout << "\nPARSING STEPS\n";

    cout << left << setw(8) << "Step"
         << setw(25) << "Stack"
         << setw(25) << "Input"
         << "Action\n";

    while (!st.empty()) {

        string top = st.top();
        string cur = input[pos];

        string a = stackdisplay(st);
        string b = inputdisplay(input, pos);

        // String accepted
        if (top == endmark && cur == endmark) {

            cout << left << setw(8) << step
                 << setw(25) << a
                 << setw(25) << b
                 << "ACCEPT\n";

            return true;
        }

        // Terminal matching
        if (!isnonterminal(top)) {

            if (top == cur) {

                st.pop();
                pos++;

                cout << left << setw(8) << step
                     << setw(25) << a
                     << setw(25) << b
                     << "Match " << cur << endl;
            }
            else {

                cout << "\nERROR: Expected " << top << endl;
                return false;
            }
        }

        // Non-terminal
        else {

            if (table[top].find(cur) == table[top].end()) {

                cout << "\nERROR: No rule found for M["
                     << top << "," << cur << "]\n";

                return false;
            }

            vector<string> v = table[top][cur];

            st.pop();

            // Push production in reverse order
            if (!(v.size() == 1 && v[0] == eps)) {

                for (int i = v.size() - 1; i >= 0; i--)
                    st.push(v[i]);
            }

            cout << left << setw(8) << step
                 << setw(25) << a
                 << setw(25) << b
                 << showproduction(top, v) << endl;
        }

        step++;
    }

    return false;
}

int main() {

    int n;

    cout << "Enter number of productions: ";
    cin >> n;

    cout << "\nExample:\n";
    cout << "E=TE'\n";
    cout << "E'=+TE'|#\n";
    cout << "T=FT'\n";
    cout << "T'=*FT'|#\n";
    cout << "F=(E)|id\n";

    // Read grammar
    for (int i = 0; i < n; i++) {

        string s;

        cout << "\nProduction " << i + 1 << ": ";
        cin >> s;

        int p = s.find('=');

        if (p == -1) {
            cout << "Invalid production!\n";
            return 0;
        }

        string lhs = s.substr(0, p);
        string rhs = s.substr(p + 1);

        if (lhs.empty() || rhs.empty()) {
            cout << "Invalid production!\n";
            return 0;
        }

        nt.insert(lhs);

        // Split alternatives using |
        vector<string> alt;
        string temp = "";

        for (int j = 0; j < rhs.size(); j++) {

            if (rhs[j] == '|') {
                alt.push_back(temp);
                temp = "";
            }
            else {
                temp += rhs[j];
            }
        }

        alt.push_back(temp);

        // Convert alternatives into symbols
        for (int j = 0; j < alt.size(); j++) {

            vector<string> v;

            string s = alt[j];

            for (int k = 0; k < s.size();) {

                if (s[k] == 'i' && k + 1 < s.size()
                    && s[k + 1] == 'd') {

                    v.push_back("id");
                    k += 2;
                }

                else if (isalpha(s[k]) && k + 1 < s.size()
                         && s[k + 1] == '\'') {

                    v.push_back(s.substr(k, 2));
                    k += 2;
                }

                else {
                    v.push_back(string(1, s[k]));
                    k++;
                }
            }

            grammar[lhs].push_back(v);
        }
    }

    string start;

    cout << "\nEnter start symbol: ";
    cin >> start;

    if (!isnonterminal(start)) {
        cout << "Invalid start symbol!\n";
        return 0;
    }

    calculatefirst();
    calculatefollow(start);

    showfirst();
    showfollow();

    bool valid = maketable();

    if (!valid) {
        cout << "\nGrammar is NOT LL(1).\n";
        return 0;
    }

    cout << "\nGrammar is LL(1).\n";

    showtable();

    // Read input string
    cout << "\nEnter input tokens separated by spaces:\n";
    cout << "Example: id + id * id\n";

    cin.ignore();

    string line;
    getline(cin, line);

    vector<string> input;
    string word;

    stringstream ss(line);

    while (ss >> word)
        input.push_back(word);

    bool ans = parse(input, start);

    if (ans)
        cout << "\nSTRING ACCEPTED\n";
    else
        cout << "\nSTRING REJECTED\n";

    return 0;
}
