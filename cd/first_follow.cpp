#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> firstSet;
map<char, set<char>> followSet;
set<char> nonTerminals;


set<char> computeFirst(char symbol);


set<char> firstOfString(string str) {
    set<char> result;

    if (str == "#") {
        result.insert('#');
        return result;
    }

    bool epsilonPossible = true;

    for (char symbol : str) {
        set<char> temp = computeFirst(symbol);

        for (char ch : temp) {
            if (ch != '#')
                result.insert(ch);
        }

        if (temp.find('#') == temp.end()) {
            epsilonPossible = false;
            break;
        }
    }

    if (epsilonPossible)
        result.insert('#');

    return result;
}


set<char> computeFirst(char symbol) {


    if (!isupper(symbol) && symbol != '#') {
        return {symbol};
    }


    if (symbol == '#')
        return {'#'};


    if (!firstSet[symbol].empty())
        return firstSet[symbol];

    set<char> result;

    for (string production : grammar[symbol]) {

        set<char> temp = firstOfString(production);

        result.insert(temp.begin(), temp.end());
    }

    firstSet[symbol] = result;
    return result;
}


void computeFollow(char startSymbol) {

    followSet[startSymbol].insert('$');

    bool changed = true;

    while (changed) {
        changed = false;

        for (auto &rule : grammar) {

            char A = rule.first;

            for (string production : rule.second) {

                for (int i = 0; i < production.size(); i++) {

                    char B = production[i];

                    if (nonTerminals.find(B) == nonTerminals.end())
                        continue;


                    string beta = production.substr(i + 1);

                    set<char> firstBeta;

                    if (!beta.empty()) {
                        firstBeta = firstOfString(beta);


                        for (char ch : firstBeta) {
                            if (ch != '#') {
                                if (followSet[B].insert(ch).second)
                                    changed = true;
                            }
                        }
                    }


                    if (beta.empty() ||
                        firstBeta.find('#') != firstBeta.end()) {

                        for (char ch : followSet[A]) {
                            if (followSet[B].insert(ch).second)
                                changed = true;
                        }
                    }
                }
            }
        }
    }
}

int main() {

    int n;

    cout << "Enter number of productions: ";
    cin >> n;

    cout << "\nUse # for epsilon.\n";
    cout << "Example: E=TR\n";
    cout << "Multiple productions: A=aB|#\n\n";

    for (int i = 0; i < n; i++) {

        string input;

        cout << "Production " << i + 1 << ": ";
        cin >> input;

        char lhs = input[0];
        nonTerminals.insert(lhs);

        string rhs = input.substr(2);

        string current = "";

        for (char ch : rhs) {

            if (ch == '|') {
                grammar[lhs].push_back(current);
                current = "";
            } else {
                current += ch;
            }
        }

        grammar[lhs].push_back(current);
    }

    char startSymbol;
    cout << "\nEnter start symbol: ";
    cin >> startSymbol;


    for (char nt : nonTerminals) {
        computeFirst(nt);
    }


    computeFollow(startSymbol);


    cout << "\n FIRST \n";

    for (char nt : nonTerminals) {

        cout << "FIRST(" << nt << ") = { ";

        for (char ch : firstSet[nt]) {
            cout << ch << " ";
        }

        cout << "}\n";
    }


    cout << "\nFOLLOW \n";

    for (char nt : nonTerminals) {

        cout << "FOLLOW(" << nt << ") = { ";

        for (char ch : followSet[nt]) {
            cout << ch << " ";
        }

        cout << "}\n";
    }

    return 0;
}