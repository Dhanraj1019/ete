
#include <bits/stdc++.h>
using namespace std;

struct instruction {
    string stmt, label, target;
    int type;
};

struct block {
    int start, end;
    vector<int> next;
};

vector<instruction> ins;
vector<block> b;
map<string, int> labels;
set<int> leaders;

string trim(string s) {
    int i = s.find_first_not_of(" \t");

    if (i == -1)
        return "";

    int j = s.find_last_not_of(" \t");

    return s.substr(i, j - i + 1);
}

void addinstruction(string s, int i) {
    instruction x;

    s = trim(s);

    x.stmt = s;
    x.label = "";
    x.target = "";
    x.type = 0;

    // Check for label
    int p = s.find(':');

    if (p != -1) {
        x.label = trim(s.substr(0, p));
        s = trim(s.substr(p + 1));
        x.stmt = s;

        labels[x.label] = i;
    }

    // Check for goto
    int p2 = s.find("goto");

    if (p2 != -1) {
        string t = s.substr(p2 + 4);
        t = trim(t);

        if (t[t.length() - 1] == ';')
            t.pop_back();

        x.target = trim(t);

        if (s.find("if") == 0)
            x.type = 2;
        else
            x.type = 1;
    }

    // Check for return
    else if (s.find("return") == 0) {
        x.type = 3;
    }

    ins.push_back(x);
}

void findleaders() {
    leaders.insert(0);

    for (int i = 0; i < ins.size(); i++) {

        if (ins[i].type == 1 || ins[i].type == 2) {

            string t = ins[i].target;

            if (labels.find(t) == labels.end()) {
                cout << "Invalid label: " << t << endl;
                exit(0);
            }

            leaders.insert(labels[t]);

            if (i + 1 < ins.size())
                leaders.insert(i + 1);
        }

        else if (ins[i].type == 3) {

            if (i + 1 < ins.size())
                leaders.insert(i + 1);
        }
    }
}

void makeblocks() {
    vector<int> v(leaders.begin(), leaders.end());

    for (int i = 0; i < v.size(); i++) {

        block x;

        x.start = v[i];

        if (i + 1 < v.size())
            x.end = v[i + 1] - 1;
        else
            x.end = ins.size() - 1;

        b.push_back(x);
    }
}

int getblock(int pos) {
    for (int i = 0; i < b.size(); i++) {

        if (pos >= b[i].start && pos <= b[i].end)
            return i;
    }

    return -1;
}

void makecfg() {
    for (int i = 0; i < b.size(); i++) {

        int last = b[i].end;
        int type = ins[last].type;

        if (type == 1 || type == 2) {

            int pos = labels[ins[last].target];
            int dest = getblock(pos);

            b[i].next.push_back(dest);
        }

        if (type == 2) {

            if (i + 1 < b.size())
                b[i].next.push_back(i + 1);
        }

        else if (type == 0) {

            if (i + 1 < b.size())
                b[i].next.push_back(i + 1);
        }
    }
}

void showleaders() {
    cout << "\nLeaders:\n";

    for (int x : leaders)
        cout << "Statement " << x + 1 << endl;
}

void showblocks() {
    cout << "\nBasic Blocks:\n";

    for (int i = 0; i < b.size(); i++) {

        cout << "\nB" << i + 1 << ":\n";

        for (int j = b[i].start; j <= b[i].end; j++) {

            if (ins[j].label != "")
                cout << ins[j].label << ": ";

            cout << ins[j].stmt << endl;
        }
    }
}

void showcfg() {
    cout << "\nControl Flow Graph:\n";

    for (int i = 0; i < b.size(); i++) {

        cout << "B" << i + 1 << " --> ";

        if (b[i].next.empty())
            cout << "EXIT";

        for (int j = 0; j < b[i].next.size(); j++) {

            cout << "B" << b[i].next[j] + 1;

            if (j + 1 < b[i].next.size())
                cout << ", ";
        }

        cout << endl;
    }
}

void showgraph() {
    cout << "\nGraphical CFG:\n";

    for (int i = 0; i < b.size(); i++) {

        cout << "\n+----------+\n";
        cout << "| B" << i + 1 << "       |\n";
        cout << "+----------+\n";

        for (int x : b[i].next)
            cout << "     |----> B" << x + 1 << endl;

        if (b[i].next.empty())
            cout << "     |\n    EXIT\n";
    }
}

void makedot() {
    ofstream file("cfg.dot");

    file << "digraph CFG {\n";
    file << "rankdir=TB;\n";
    file << "node [shape=box];\n";

    for (int i = 0; i < b.size(); i++) {

        file << "B" << i + 1 << " [label=\"B" << i + 1 << "\\n";

        for (int j = b[i].start; j <= b[i].end; j++) {
            file << ins[j].stmt << "\\n";
        }

        file << "\"];\n";
    }

    for (int i = 0; i < b.size(); i++) {

        for (int x : b[i].next) {
            file << "B" << i + 1 << " -> B" << x + 1 << ";\n";
        }
    }

    file << "}\n";
    file.close();

    cout << "\nDOT file created successfully.\n";
}

int main() {
    int n;

    cout << "Enter number of statements: ";
    cin >> n;
    cin.ignore();

    cout << "\nEnter statements:\n";

    for (int i = 0; i < n; i++) {

        string s;

        cout << "Statement " << i + 1 << ": ";
        getline(cin, s);

        addinstruction(s, i);
    }

    findleaders();
    makeblocks();
    makecfg();

    showleaders();
    showblocks();
    showcfg();
    showgraph();
    makedot();

    return 0;
}
