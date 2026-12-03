#include <bits/stdc++.h>
using namespace std;

struct Node {
    string op;
    string value;
    int left, right;
    bool leaf;

    Node(string v)
        : op(""), value(v), left(-1), right(-1), leaf(true) {}

    Node(string o, int l, int r)
        : op(o), left(l), right(r), leaf(false) {}
};

class DAGOptimizer {
private:
    vector<Node> nodes;

    unordered_map<string, int> varMap;

    unordered_map<string, int> expressionMap;

    set<string> assignedVars;

    int originalInstructions = 0;
    int tempCount = 0;

    int createLeaf(const string& value) {
        string key = "LEAF:" + value;

        if (expressionMap.count(key))
            return expressionMap[key];

        int id = nodes.size();

        nodes.emplace_back(value);
        expressionMap[key] = id;

        return id;
    }

    int createExpression(string op, int l, int r = -1) {

        if ((op == "+" || op == "*") && l > r)
            swap(l, r);

        string key = op + ":" + to_string(l);

        if (r != -1)
            key += ":" + to_string(r);

        if (expressionMap.count(key))
            return expressionMap[key];

        int id = nodes.size();

        nodes.emplace_back(op, l, r);

        expressionMap[key] = id;

        return id;
    }

    int getVariable(const string& name) {
        if (varMap.count(name))
            return varMap[name];

        return createLeaf(name);
    }

    class Parser {
    private:
        DAGOptimizer& dag;
        vector<string> tokens;
        int pos = 0;

        bool match(const string& token) {
            if (pos < (int)tokens.size() &&
                tokens[pos] == token) {
                pos++;
                return true;
            }

            return false;
        }

        int primary() {

            if (match("(")) {
                int result = expression();

                if (!match(")"))
                    throw runtime_error("Missing closing parenthesis");

                return result;
            }

            if (match("-")) {
                int operand = primary();
                return dag.createExpression("NEG", operand);
            }

            if (pos >= (int)tokens.size())
                throw runtime_error("Unexpected end of expression");

            string token = tokens[pos++];

            if (token == "+" || token == "*" ||
                token == "/" || token == "%" ||
                token == ")") {
                throw runtime_error("Invalid expression");
            }

            return dag.getVariable(token);
        }

        int term() {
            int left = primary();

            while (pos < (int)tokens.size()) {
                string op = tokens[pos];

                if (op != "*" && op != "/" && op != "%")
                    break;

                pos++;

                int right = primary();

                left = dag.createExpression(op, left, right);
            }

            return left;
        }

        int expression() {
            int left = term();

            while (pos < (int)tokens.size()) {
                string op = tokens[pos];

                if (op != "+" && op != "-")
                    break;

                pos++;

                int right = term();

                left = dag.createExpression(op, left, right);
            }

            return left;
        }

    public:
        Parser(DAGOptimizer& d, const string& input)
            : dag(d) {

            // Tokenize expression.
            regex pattern(
                R"([A-Za-z_][A-Za-z0-9_]*|[0-9]+(\.[0-9]+)?|[+\-*/%()])"
            );

            auto begin = sregex_iterator(
                input.begin(), input.end(), pattern
            );

            auto end = sregex_iterator();

            size_t last = 0;

            for (auto it = begin; it != end; ++it) {
                if (input.substr(last, it->position() - last)
                        .find_first_not_of(" \t\r\n") != string::npos) {
                    throw runtime_error("Invalid character in expression");
                }

                tokens.push_back(it->str());

                last = it->position() + it->length();
            }

            if (input.substr(last).find_first_not_of(" \t\r\n")
                    != string::npos) {
                throw runtime_error("Invalid character in expression");
            }
        }

        int parse() {
            if (tokens.empty())
                throw runtime_error("Empty expression");

            int result = expression();

            if (pos != (int)tokens.size())
                throw runtime_error("Invalid expression syntax");

            return result;
        }
    };

public:

    void processAssignment(const string& statement) {

        size_t equalPos = statement.find('=');

        if (equalPos == string::npos ||
            statement.find('=', equalPos + 1) != string::npos) {
            throw runtime_error("Invalid assignment statement");
        }

        string lhs = statement.substr(0, equalPos);
        string rhs = statement.substr(equalPos + 1);

        // Remove whitespace from LHS.
        lhs.erase(remove_if(lhs.begin(), lhs.end(),
            [](unsigned char c) { return isspace(c); }),
            lhs.end());

        if (lhs.empty() ||
            !regex_match(lhs, regex("[A-Za-z_][A-Za-z0-9_]*"))) {
            throw runtime_error("Invalid variable name");
        }

        if (rhs.find_first_not_of(" \t\r\n") == string::npos)
            throw runtime_error("Empty right-hand expression");

        // Parse RHS before updating LHS.
        Parser parser(*this, rhs);

        int result = parser.parse();

        // Update current variable mapping.
        varMap[lhs] = result;

        assignedVars.insert(lhs);

        originalInstructions++;
    }

    void displayDAG() {

        for (int i = 0; i < (int)nodes.size(); i++) {

            cout << "Node " << i << " : ";

            if (nodes[i].leaf) {
                cout << nodes[i].value;
            }
            else {
                cout << nodes[i].op
                     << " (Node " << nodes[i].left;

                if (nodes[i].right != -1)
                    cout << ", Node " << nodes[i].right;

                cout << ")";
            }

            cout << "\n";
        }

        cout << "\nVariable Mapping:\n";

        for (auto& [var, node] : varMap) {
            cout << var << " -> Node " << node << "\n";
        }

        cout << "==========\n";
    }

    vector<string> generateOptimizedCode() {

        vector<string> code;

        unordered_map<int, string> generated;
        unordered_map<int, string> snapshots;

        set<int> visited;

        // Find all reachable nodes.
        function<void(int)> mark = [&](int id) {

            if (visited.count(id))
                return;

            visited.insert(id);

            if (!nodes[id].leaf) {
                mark(nodes[id].left);

                if (nodes[id].right != -1)
                    mark(nodes[id].right);
            }
        };

        for (auto& [var, node] : varMap)
            mark(node);

        for (int i = 0; i < (int)nodes.size(); i++) {

            if (!visited.count(i))
                continue;

            if (nodes[i].leaf &&
                assignedVars.count(nodes[i].value)) {

                string temp = "t" + to_string(++tempCount);

                snapshots[i] = temp;

                code.push_back(
                    temp + " = " + nodes[i].value
                );
            }
        }

        function<string(int)> generate = [&](int id) -> string {

            if (generated.count(id))
                return generated[id];

            Node& node = nodes[id];

            // Leaf node.
            if (node.leaf) {

                if (snapshots.count(id))
                    return snapshots[id];

                return node.value;
            }

            string left = generate(node.left);

            string result;

            if (node.op == "NEG") {

                result = "-" + left;
            }
            else {

                string right = generate(node.right);

                string temp = "t" + to_string(++tempCount);

                result = temp;

                code.push_back(
                    temp + " = " + left + " "
                    + node.op + " " + right
                );
            }

            if (node.op == "NEG") {

                string temp = "t" + to_string(++tempCount);

                code.push_back(temp + " = " + result);

                result = temp;
            }

            generated[id] = result;

            return result;
        };

        for (auto& [var, node] : varMap) {

            string result = generate(node);

            if (result != var) {
                code.push_back(var + " = " + result);
            }
        }

        return code;
    }

    void optimize() {

        displayDAG();

        vector<string> optimizedCode =
            generateOptimizedCode();

        cout << "\n= OPTIMIZED THREE ADDRESS CODE=\n";

        for (const string& instruction : optimizedCode) {
            cout << instruction << "\n";
        }


        cout << "\n= OPTIMIZATION SUMMARY =\n";

        cout << "Original Instructions : "
             << originalInstructions << "\n";

        cout << "Optimized Instructions : "
             << optimizedCode.size() << "\n";

        cout << "Instructions Reduced  : "
             << originalInstructions - optimizedCode.size()
             << "\n";


        cout << "\nResult: DAG optimization completed successfully.\n";
    }
};
int main() {

    DAGOptimizer dag;

    int n;

    cout << "\nEnter number of statements: ";

    if (!(cin >> n) || n <= 0) {
        cout << "ERROR: Invalid number of statements.\n";
        return 1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter basic block statements:\n";
    cout << "Example: a = b + c\n\n";

    try {

        for (int i = 0; i < n; i++) {

            string statement;

            cout << "Statement " << i + 1 << ": ";

            if (!getline(cin, statement)) {
                throw runtime_error("Unable to read statement");
            }

            if (statement.find_first_not_of(" \t\r\n")
                    == string::npos) {
                throw runtime_error("Empty statement");
            }

            dag.processAssignment(statement);
        }

        dag.optimize();

    }
    catch (const exception& e) {

        cout << "\nERROR: " << e.what() << "\n";

        return 1;
    }

    return 0;
}