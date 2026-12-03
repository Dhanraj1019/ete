#include <bits/stdc++.h>
using namespace std;
enum Type {
    NORMAL,
    GOTO,
    CONDITIONAL,
    RETURN_STMT
};

struct Instruction {
    int index;
    string label;
    string statement;
    string target;
    Type type;
};

struct BasicBlock {
    int id;
    int start;
    int end;

    vector<int> successors;
};

class CFGGenerator {

private:

    vector<Instruction> instructions;
    vector<BasicBlock> blocks;

    unordered_map<string, int> labelMap;

    set<int> leaders;

    vector<int> statementToBlock;

    int instructionCount = 0;

    string trim(string s) {

        size_t start = s.find_first_not_of(" \t\r\n");

        if (start == string::npos)
            return "";

        size_t end = s.find_last_not_of(" \t\r\n");

        return s.substr(start, end - start + 1);
    }

    bool validLabel(const string& s) {

        return regex_match(
            s,
            regex("[A-Za-z_][A-Za-z0-9_]*")
        );
    }

public:

    void addInstruction(string statement) {

        statement = trim(statement);

        if (statement.empty())
            throw runtime_error("Empty instruction found");

        Instruction inst;

        inst.index = instructionCount;
        inst.label = "";
        inst.statement = statement;
        inst.target = "";
        inst.type = NORMAL;

        regex labelRegex(
            R"(^([A-Za-z_][A-Za-z0-9_]*)\s*:\s*(.*)$)"
        );

        smatch match;

        if (regex_match(statement, match, labelRegex)) {

            inst.label = match[1];

            statement = trim(match[2]);

            if (statement.empty())
                throw runtime_error(
                    "Label without an instruction"
                );

            inst.statement = statement;

            if (labelMap.count(inst.label))
                throw runtime_error(
                    "Duplicate label: " + inst.label
                );

            labelMap[inst.label] = instructionCount;
        }

        regex gotoRegex(
            R"(^goto\s+([A-Za-z_][A-Za-z0-9_]*)\s*;?$)"
        );

        if (regex_match(statement, match, gotoRegex)) {

            inst.type = GOTO;
            inst.target = match[1];
        }

        else {

            regex ifRegex(
                R"(^if\s*\((.+)\)\s*goto\s+([A-Za-z_][A-Za-z0-9_]*)\s*;?$)"
            );

            regex ifRegex2(
                R"(^if\s+(.+?)\s+goto\s+([A-Za-z_][A-Za-z0-9_]*)\s*;?$)"
            );

            if (regex_match(statement, match, ifRegex) ||
                regex_match(statement, match, ifRegex2)) {

                inst.type = CONDITIONAL;
                inst.target = match[2];
            }

            else if (
                statement == "return" ||
                statement.rfind("return ", 0) == 0 ||
                statement.rfind("return;", 0) == 0
            ) {

                inst.type = RETURN_STMT;
            }
        }

        instructions.push_back(inst);

        instructionCount++;
    }

    void identifyLeaders() {

        leaders.clear();

        if (instructions.empty())
            throw runtime_error("No instructions available");

        // First instruction is always a leader.
        leaders.insert(0);

        for (int i = 0; i < instructionCount; i++) {

            Instruction& inst = instructions[i];

            if (inst.type == GOTO ||
                inst.type == CONDITIONAL) {

                // Find jump target.
                if (!labelMap.count(inst.target)) {

                    throw runtime_error(
                        "Undefined jump target: " + inst.target
                    );
                }

                int targetIndex = labelMap[inst.target];

                // Jump target is a leader.
                leaders.insert(targetIndex);

                // Statement after jump is a leader.
                if (i + 1 < instructionCount) {
                    leaders.insert(i + 1);
                }
            }

            else if (inst.type == RETURN_STMT) {

                // Statement after return starts a new block.
                if (i + 1 < instructionCount) {
                    leaders.insert(i + 1);
                }
            }
        }
    }

    void constructBasicBlocks() {

        blocks.clear();

        statementToBlock.assign(instructionCount, -1);

        vector<int> leaderList(
            leaders.begin(),
            leaders.end()
        );

        for (int i = 0; i < (int)leaderList.size(); i++) {

            BasicBlock block;

            block.id = i;

            block.start = leaderList[i];

            if (i + 1 < (int)leaderList.size()) {

                block.end = leaderList[i + 1] - 1;
            }
            else {

                block.end = instructionCount - 1;
            }

            for (int j = block.start; j <= block.end; j++) {

                statementToBlock[j] = block.id;
            }

            blocks.push_back(block);
        }
    }

    void generateCFG() {

        for (auto& block : blocks) {

            block.successors.clear();

            Instruction& last =
                instructions[block.end];

            int nextBlock = block.id + 1;
            if (last.type == GOTO) {

                int targetIndex = labelMap[last.target];

                int targetBlock =
                    statementToBlock[targetIndex];

                block.successors.push_back(targetBlock);
            }

            else if (last.type == CONDITIONAL) {

                int targetIndex = labelMap[last.target];

                int targetBlock =
                    statementToBlock[targetIndex];

                // True branch.
                block.successors.push_back(targetBlock);

                // False branch.
                if (nextBlock < (int)blocks.size()) {

                    block.successors.push_back(nextBlock);
                }
            }
            else if (last.type == RETURN_STMT) {

                // No outgoing edges.
            }


            else {

                if (nextBlock < (int)blocks.size()) {

                    block.successors.push_back(nextBlock);
                }
            }

            // Remove duplicate edges.
            sort(
                block.successors.begin(),
                block.successors.end()
            );

            block.successors.erase(
                unique(
                    block.successors.begin(),
                    block.successors.end()
                ),
                block.successors.end()
            );
        }
    }

    void displayLeaders() {

        cout << "\n========== LEADERS ==========\n";

        for (int leader : leaders) {

            cout << "Statement "
                 << leader + 1;

            if (!instructions[leader].label.empty()) {

                cout << " ("
                     << instructions[leader].label
                     << ")";
            }

            cout << "\n";
        }

        cout << "=============================\n";
    }


    void displayBasicBlocks() {

        cout << "\n========== BASIC BLOCKS ==========\n";

        for (auto& block : blocks) {

            cout << "\nB" << block.id + 1 << ":\n";

            for (int i = block.start; i <= block.end; i++) {

                cout << "  ";

                if (!instructions[i].label.empty()) {

                    cout << instructions[i].label << ": ";
                }

                cout << instructions[i].statement << "\n";
            }
        }

        cout << "\n==================================\n";
    }

    void displayCFG() {

        cout << "\n========== CONTROL FLOW GRAPH ==========\n";

        for (auto& block : blocks) {

            cout << "B" << block.id + 1 << " --> ";

            if (block.successors.empty()) {

                cout << "EXIT";
            }
            else {

                for (int i = 0;
                     i < (int)block.successors.size();
                     i++) {

                    cout << "B"
                         << block.successors[i] + 1;

                    if (i + 1 <
                        (int)block.successors.size()) {

                        cout << ", ";
                    }
                }
            }

            cout << "\n";
        }

        cout << "========================================\n";
    }


    void displayGraph() {

        cout << "\n========== GRAPHICAL CFG ==========\n";

        for (auto& block : blocks) {

            cout << "\n       +----------+\n";

            cout << "       | B"
                 << block.id + 1
                 << "       |\n";

            cout << "       +----------+\n";

            if (!block.successors.empty()) {

                cout << "           |\n";

                for (int successor : block.successors) {

                    cout << "           +----> B"
                         << successor + 1
                         << "\n";
                }
            }
            else {

                cout << "           |\n";
                cout << "         EXIT\n";
            }
        }

        cout << "\n=====================\n";
    }

    void generateDOTFile() {

        ofstream file("cfg.dot");

        if (!file.is_open()) {

            throw runtime_error(
                "Unable to create cfg.dot file"
            );
        }

        file << "digraph CFG {\n";

        file << "    rankdir=TB;\n";

        file << "    node [shape=box, style=rounded];\n";

        // Generate nodes.
        for (auto& block : blocks) {

            file << "    B" << block.id + 1
                 << " [label=\"";

            file << "B" << block.id + 1 << "\\n";

            for (int i = block.start;
                 i <= block.end;
                 i++) {

                string statement =
                    instructions[i].statement;

                // Escape quotes.
                string escaped;

                for (char c : statement) {

                    if (c == '"' || c == '\\')
                        escaped += '\\';

                    if (c == '\n')
                        escaped += "\\n";
                    else
                        escaped += c;
                }

                file << escaped << "\\n";
            }

            file << "\"];\n";
        }

        // Generate edges.
        for (auto& block : blocks) {

            for (int successor : block.successors) {

                file << "    B" << block.id + 1
                     << " -> B" << successor + 1
                     << ";\n";
            }
        }

        file << "}\n";

        file.close();

        cout << "\nGraphviz file generated: cfg.dot\n";
    }

    void generate() {

        identifyLeaders();

        constructBasicBlocks();

        generateCFG();

        displayLeaders();

        displayBasicBlocks();

        displayCFG();

        displayGraph();

        generateDOTFile();

        cout << "\nResult: CFG generated successfully.\n";
    }
};

int main() {

    CFGGenerator cfg;

    int n;

    cout << "\nEnter number of statements: ";

    if (!(cin >> n) || n <= 0) {

        cout << "ERROR: Invalid number of statements.\n";

        return 1;
    }

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "\nEnter three-address code statements:\n";

    cout << "\nSupported formats:\n";

    cout << "L1: a = b + c\n";
    cout << "L2: if (a < b) goto L4\n";
    cout << "L3: goto L1\n";
    cout << "L4: return\n\n";

    try {

        for (int i = 0; i < n; i++) {

            string statement;

            cout << "Statement " << i + 1 << ": ";

            if (!getline(cin, statement)) {

                throw runtime_error(
                    "Unable to read statement"
                );
            }

            cfg.addInstruction(statement);
        }

        cfg.generate();

    }

    catch (const exception& e) {

        cout << "\nERROR: "
             << e.what() << "\n";

        return 1;
    }

    return 0;
}