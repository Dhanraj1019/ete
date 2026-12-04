
#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <cctype>
#include <iomanip>
using namespace std;

struct quad {
    string op, a, b, res;
};

struct triple {
    string op, a, b;
};

vector<quad> q;
vector<triple> t;
vector<int> ind;

int temp = 1;

int precedence(char op) {
    if (op == '*' || op == '/')
        return 2;

    if (op == '+' || op == '-')
        return 1;

    return 0;
}

// Convert expression into tokens
vector<string> tokenize(string s) {
    vector<string> v;

    for (int i = 0; i < s.length();) {

        if (isspace(s[i])) {
            i++;
        }

        else if (isalnum(s[i]) || s[i] == '_') {
            string x = "";

            while (i < s.length() &&
                  (isalnum(s[i]) || s[i] == '_')) {

                x += s[i];
                i++;
            }

            v.push_back(x);
        }

        else {
            v.push_back(string(1, s[i]));
            i++;
        }
    }

    return v;
}

// Generate three address code
string generate(string op, string a, string b) {

    string x = "t" + to_string(temp);
    temp++;

    q.push_back({op, a, b, x});
    t.push_back({op, a, b});

    ind.push_back(t.size() - 1);

    cout << x << " = " << a << " " << op << " " << b << endl;

    return x;
}

int main() {

    string s;

    cout << "Enter arithmetic expression: ";
    getline(cin, s);

    vector<string> v = tokenize(s);

    stack<string> values;
    stack<string> ops;

    bool valid = true;
    bool needValue = true;

    // Convert infix expression into TAC
    for (int i = 0; i < v.size(); i++) {

        string x = v[i];

        // Operand
        if (isalnum(x[0]) || x[0] == '_') {

            if (!needValue) {
                valid = false;
                break;
            }

            values.push(x);
            needValue = false;
        }

        // Opening bracket
        else if (x == "(") {

            if (!needValue) {
                valid = false;
                break;
            }

            ops.push(x);
        }

        // Closing bracket
        else if (x == ")") {

            if (needValue) {
                valid = false;
                break;
            }

            while (!ops.empty() && ops.top() != "(") {

                string op = ops.top();
                ops.pop();

                if (values.size() < 2) {
                    valid = false;
                    break;
                }

                string b = values.top();
                values.pop();

                string a = values.top();
                values.pop();

                values.push(generate(op, a, b));
            }

            if (!valid)
                break;

            if (ops.empty()) {
                valid = false;
                break;
            }

            ops.pop();
            needValue = false;
        }

        // Operators
        else if (x == "+" || x == "-" ||
                 x == "*" || x == "/") {

            if (needValue) {
                valid = false;
                break;
            }

            while (!ops.empty() && ops.top() != "(" &&
                   precedence(ops.top()[0]) >= precedence(x[0])) {

                string op = ops.top();
                ops.pop();

                if (values.size() < 2) {
                    valid = false;
                    break;
                }

                string b = values.top();
                values.pop();

                string a = values.top();
                values.pop();

                values.push(generate(op, a, b));
            }

            if (!valid)
                break;

            ops.push(x);
            needValue = true;
        }

        else {
            valid = false;
            break;
        }
    }

    if (needValue)
        valid = false;

    // Process remaining operators
    while (valid && !ops.empty()) {

        if (ops.top() == "(") {
            valid = false;
            break;
        }

        string op = ops.top();
        ops.pop();

        if (values.size() < 2) {
            valid = false;
            break;
        }

        string b = values.top();
        values.pop();

        string a = values.top();
        values.pop();

        values.push(generate(op, a, b));
    }

    if (!valid || values.size() != 1) {
        cout << "\nInvalid expression!" << endl;
        return 0;
    }

    cout << "\nResult = " << values.top() << endl;

    // Quadruple table
    cout << "\nQUADRUPLE TABLE\n";

    cout << left << setw(10) << "Index"
         << setw(10) << "Op"
         << setw(10) << "Arg1"
         << setw(10) << "Arg2"
         << "Result\n";

    for (int i = 0; i < q.size(); i++) {

        cout << left << setw(10) << i
             << setw(10) << q[i].op
             << setw(10) << q[i].a
             << setw(10) << q[i].b
             << q[i].res << endl;
    }

    // Triple table
    cout << "\nTRIPLE TABLE\n";

    cout << left << setw(10) << "Index"
         << setw(10) << "Op"
         << setw(10) << "Arg1"
         << "Arg2\n";

    for (int i = 0; i < t.size(); i++) {

        cout << left << setw(10) << i
             << setw(10) << t[i].op
             << setw(10) << t[i].a
             << t[i].b << endl;
    }

    // Indirect triple table
    cout << "\nINDIRECT TRIPLE TABLE\n";

    cout << left << setw(15) << "Pointer"
         << "Triple Index\n";

    for (int i = 0; i < ind.size(); i++) {

        cout << left << setw(15) << i
             << ind[i] << endl;
    }

    return 0;
}
