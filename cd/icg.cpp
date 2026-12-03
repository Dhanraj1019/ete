#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>
using namespace std;

struct Quad {
    string op, arg1, arg2, result;
};

struct Triple {
    string op, arg1, arg2;
};

vector<Quad> quads;
vector<Triple> triples;
vector<int> indirect;

int tempCount = 1;

int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

vector<string> tokenize(string expr) {
    vector<string> tokens;

    for (int i = 0; i < (int)expr.size();) {
        if (isspace(expr[i])) {
            i++;
        } else if (isalnum(expr[i]) || expr[i] == '_') {
            string token;
            while (i < (int)expr.size() &&
                   (isalnum(expr[i]) || expr[i] == '_')) {
                token += expr[i++];
            }
            tokens.push_back(token);
        } else {
            tokens.push_back(string(1, expr[i++]));
        }
    }
    return tokens;
}

string generate(string op, string a, string b) {
    string temp = "t" + to_string(tempCount++);

    quads.push_back({op, a, b, temp});
    triples.push_back({op, a, b});
    indirect.push_back((int)triples.size() - 1);

    cout << temp << " = " << a << " " << op << " " << b << '\n';
    return temp;
}

int main() {
    string expr;
    cout << "Enter arithmetic expression: ";
    getline(cin, expr);

    vector<string> tokens = tokenize(expr);
    vector<string> values, ops;

    // Convert infix expression into intermediate code
    for (const string &token : tokens) {
        if (token == "(") {
            ops.push_back(token);
        } else if (token == ")") {
            while (!ops.empty() && ops.back() != "(") {
                string op = ops.back();
                ops.pop_back();

                if (values.size() < 2) {
                    cout << "Invalid expression.\n";
                    return 1;
                }

                string b = values.back(); values.pop_back();
                string a = values.back(); values.pop_back();
                values.push_back(generate(op, a, b));
            }

            if (ops.empty()) {
                cout << "Invalid expression.\n";
                return 1;
            }
            ops.pop_back();
        } else if (token.size() == 1 &&
                   string("+-*/").find(token[0]) != string::npos) {
            while (!ops.empty() && ops.back() != "(" &&
                   precedence(ops.back()[0]) >= precedence(token[0])) {
                string op = ops.back();
                ops.pop_back();

                if (values.size() < 2) {
                    cout << "Invalid expression.\n";
                    return 1;
                }

                string b = values.back(); values.pop_back();
                string a = values.back(); values.pop_back();
                values.push_back(generate(op, a, b));
            }
            ops.push_back(token);
        } else if (!token.empty() &&
                   (isalnum(token[0]) || token[0] == '_')) {
            values.push_back(token);
        } else {
            cout << "Invalid expression.\n";
            return 1;
        }
    }

    while (!ops.empty()) {
        if (ops.back() == "(") {
            cout << "Invalid expression.\n";
            return 1;
        }

        string op = ops.back();
        ops.pop_back();

        if (values.size() < 2) {
            cout << "Invalid expression.\n";
            return 1;
        }

        string b = values.back(); values.pop_back();
        string a = values.back(); values.pop_back();
        values.push_back(generate(op, a, b));
    }

    if (values.size() != 1) {
        cout << "Invalid expression.\n";
        return 1;
    }

    string result = values.back();

    cout << "\nThree Address Code (TAC)\n";
    cout << "Result = " << result << "\n";

    cout << "\nQuadruple Table\n";
    cout << left << setw(8) << "Index"
         << setw(10) << "Operator"
         << setw(12) << "Arg1"
         << setw(12) << "Arg2"
         << "Result\n";

    for (int i = 0; i < (int)quads.size(); i++) {
        cout << left << setw(8) << i
             << setw(10) << quads[i].op
             << setw(12) << quads[i].arg1
             << setw(12) << quads[i].arg2
             << quads[i].result << '\n';
    }

    cout << "\nTriple Table\n";
    cout << left << setw(8) << "Index"
         << setw(10) << "Operator"
         << setw(12) << "Arg1"
         << "Arg2\n";

    for (int i = 0; i < (int)triples.size(); i++) {
        cout << left << setw(8) << i
             << setw(10) << triples[i].op
             << setw(12) << triples[i].arg1
             << triples[i].arg2 << '\n';
    }

    cout << "\nIndirect Triple Table\n";
    cout << left << setw(15) << "Pointer Index"
         << "Triple Index\n";

    for (int i = 0; i < (int)indirect.size(); i++) {
        cout << left << setw(15) << i
             << indirect[i] << '\n';
    }

    return 0;
}