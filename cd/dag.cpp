
#include <bits/stdc++.h>
using namespace std;

struct node {
    string op, val, name;
    int left, right;
    bool leaf;
};

vector<node> v;
map<string, int> var;
map<string, int> expr;
vector<string> code;
int temp = 0;

int getnode(string s) {
    if (var.find(s) != var.end())
        return var[s];

    node x;
    x.val = s;
    x.name = s;
    x.op = "";
    x.left = -1;
    x.right = -1;
    x.leaf = true;

    v.push_back(x);

    int id = v.size() - 1;
    var[s] = id;

    return id;
}

int makeexpr(string op, int l, int r) {

    if ((op == "+" || op == "*") && l > r)
        swap(l, r);

    string key = op + to_string(l) + "_" + to_string(r);

    if (expr.find(key) != expr.end())
        return expr[key];

    node x;

    x.op = op;
    x.left = l;
    x.right = r;
    x.leaf = false;

    x.name = "t" + to_string(++temp);

    v.push_back(x);

    int id = v.size() - 1;

    expr[key] = id;

    string s = x.name + " = " + v[l].name + " " + op + " " + v[r].name;

    code.push_back(s);

    return id;
}

void process(string s) {
    int p = s.find('=');

    if (p == -1) {
        cout << "Invalid statement\n";
        return;
    }

    string lhs = s.substr(0, p);
    string rhs = s.substr(p + 1);

    lhs.erase(remove(lhs.begin(), lhs.end(), ' '), lhs.end());

    string a, op, b;
    stringstream ss(rhs);

    ss >> a;

    if (!(ss >> op)) {
        int id = getnode(a);
        var[lhs] = id;
    }
    else {
        if (!(ss >> b)) {
            cout << "Invalid expression\n";
            return;
        }

        int l = getnode(a);
        int r = getnode(b);

        int id = makeexpr(op, l, r);

        var[lhs] = id;
    }
}

void showdag() {
    cout << "\nDAG Representation:\n";

    for (int i = 0; i < v.size(); i++) {

        cout << "Node " << i << " : ";

        if (v[i].leaf) {
            cout << v[i].val;
        }
        else {
            cout << v[i].op << " ("
                 << v[i].left << ", "
                 << v[i].right << ")";
        }

        cout << endl;
    }

    cout << "\nVariable Mapping:\n";

    for (auto x : var) {
        cout << x.first << " -> Node " << x.second << endl;
    }
}

void showcode() {
    cout << "\nOptimized Three Address Code:\n";

    int count = 0;

    for (string s : code) {
        cout << s << endl;
        count++;
    }

    for (auto x : var) {

        if (v[x.second].name != x.first) {
            cout << x.first << " = " << v[x.second].name << endl;
            count++;
        }
    }

    cout << "\nTotal optimized instructions: " << count << endl;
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

        process(s);
    }

    showdag();
    showcode();

    return 0;
}
