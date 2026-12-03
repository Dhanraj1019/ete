#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <stack>
#include <sstream>
#include <iomanip>

using namespace std;

const string EPSILON = "#";
const string END_MARKER = "$";


map<string, vector<vector<string>>> grammar;

set<string> nonTerminals;

map<string, set<string>> firstSet;

map<string, set<string>> followSet;

map<string, map<string, vector<string>>> parsingTable;


bool isNonTerminal(const string& symbol)
{
    return nonTerminals.count(symbol) > 0;
}

set<string> firstOfSequence(
    const vector<string>& sequence)
{
    set<string> result;

    if (sequence.empty())
    {
        result.insert(EPSILON);
        return result;
    }

    bool allEpsilon = true;

    for (const string& symbol : sequence)
    {
        // Explicit epsilon
        if (symbol == EPSILON)
        {
            result.insert(EPSILON);
            continue;
        }

        // Terminal
        if (!isNonTerminal(symbol))
        {
            result.insert(symbol);
            allEpsilon = false;
            break;
        }

        // Non-terminal
        for (const string& x : firstSet[symbol])
        {
            if (x != EPSILON)
                result.insert(x);
        }

        // Cannot derive epsilon
        if (!firstSet[symbol].count(EPSILON))
        {
            allEpsilon = false;
            break;
        }
    }

    if (allEpsilon)
        result.insert(EPSILON);

    return result;
}

void calculateFirst()
{
    for (const string& nt : nonTerminals)
        firstSet[nt].clear();

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (const auto& rule : grammar)
        {
            string A = rule.first;

            for (const auto& production : rule.second)
            {
                set<string> temp =
                    firstOfSequence(production);

                for (const string& x : temp)
                {
                    if (!firstSet[A].count(x))
                    {
                        firstSet[A].insert(x);
                        changed = true;
                    }
                }
            }
        }
    }
}

void calculateFollow(const string& startSymbol)
{
    for (const string& nt : nonTerminals)
        followSet[nt].clear();

    followSet[startSymbol].insert(END_MARKER);

    bool changed = true;

    while (changed)
    {
        changed = false;

        for (const auto& rule : grammar)
        {
            string A = rule.first;

            for (const auto& production : rule.second)
            {
                for (int i = 0;
                     i < (int)production.size();
                     i++)
                {
                    string B = production[i];

                    if (!isNonTerminal(B))
                        continue;

                    // beta = everything after B
                    vector<string> beta;

                    for (int j = i + 1;
                         j < (int)production.size();
                         j++)
                    {
                        beta.push_back(production[j]);
                    }

                    set<string> firstBeta =
                        firstOfSequence(beta);

                    // FIRST(beta) - epsilon
                    for (const string& x : firstBeta)
                    {
                        if (x != EPSILON)
                        {
                            if (followSet[B].insert(x).second)
                                changed = true;
                        }
                    }

                    // If beta can derive epsilon
                    if (beta.empty() ||
                        firstBeta.count(EPSILON))
                    {
                        for (const string& x : followSet[A])
                        {
                            if (followSet[B].insert(x).second)
                                changed = true;
                        }
                    }
                }
            }
        }
    }
}


bool generateParsingTable()
{
    parsingTable.clear();

    bool isLL1 = true;

    for (const auto& rule : grammar)
    {
        string A = rule.first;

        for (const auto& production : rule.second)
        {
            set<string> firstAlpha =
                firstOfSequence(production);

            for (const string& terminal : firstAlpha)
            {
                if (terminal == EPSILON)
                    continue;

                if (parsingTable[A].count(terminal))
                {
                    cout << "\nLL(1) CONFLICT at M["
                         << A << ", "
                         << terminal << "]\n";

                    cout << "Existing: "
                         << A << " -> ";

                    for (const string& x :
                         parsingTable[A][terminal])
                    {
                        cout << x << " ";
                    }

                    cout << "\nNew:      "
                         << A << " -> ";

                    for (const string& x : production)
                    {
                        cout << x << " ";
                    }

                    cout << "\n";

                    isLL1 = false;
                }
                else
                {
                    parsingTable[A][terminal] =
                        production;
                }
            }

            if (firstAlpha.count(EPSILON))
            {
                for (const string& terminal :
                     followSet[A])
                {
                    if (parsingTable[A].count(terminal))
                    {
                        cout << "\nLL(1) CONFLICT at M["
                             << A << ", "
                             << terminal << "]\n";

                        isLL1 = false;
                    }
                    else
                    {
                        parsingTable[A][terminal] =
                            production;
                    }
                }
            }
        }
    }

    return isLL1;
}


void printFirst()
{
    cout << "\nFIRST SETS\n";

    for (const string& nt : nonTerminals)
    {
        cout << "FIRST(" << nt << ") = { ";

        for (const string& x : firstSet[nt])
        {
            cout << x << " ";
        }

        cout << "}\n";
    }
}
void printFollow()
{
    cout << "\nFOLLOW SETS\n";

    for (const string& nt : nonTerminals)
    {
        cout << "FOLLOW(" << nt << ") = { ";

        for (const string& x : followSet[nt])
        {
            cout << x << " ";
        }

        cout << "}\n";
    }
}


string productionToString(
    const string& lhs,
    const vector<string>& rhs)
{
    string result = lhs + " -> ";

    for (const string& symbol : rhs)
    {
        result += symbol + " ";
    }

    return result;
}

void printParsingTable()
{
    set<string> terminals;

    for (const auto& row : parsingTable)
    {
        for (const auto& entry : row.second)
        {
            terminals.insert(entry.first);
        }
    }

    cout << "\n\nLL(1) PARSING TABLE\n";

    cout << left << setw(10) << "NT";

    for (const string& terminal : terminals)
    {
        cout << setw(20) << terminal;
    }

    cout << "\n";

    cout << string(
        10 + terminals.size() * 20,
        '-'
    );

    cout << "\n";

    for (const string& nt : nonTerminals)
    {
        cout << left << setw(10) << nt;

        for (const string& terminal : terminals)
        {
            if (parsingTable[nt].count(terminal))
            {
                string value =
                    productionToString(
                        nt,
                        parsingTable[nt][terminal]
                    );

                cout << setw(20) << value;
            }
            else
            {
                cout << setw(20) << "";
            }
        }

        cout << "\n";
    }
}

string stackToString(stack<string> st)
{
    vector<string> temp;

    while (!st.empty())
    {
        temp.push_back(st.top());
        st.pop();
    }

    string result;

    for (auto it = temp.rbegin();
         it != temp.rend();
         ++it)
    {
        result += *it;
        result += " ";
    }

    return result;
}

string inputToString(
    const vector<string>& input,
    int index)
{
    string result;

    for (int i = index;
         i < (int)input.size();
         i++)
    {
        result += input[i] + " ";
    }

    return result;
}

bool parseInput(
    const vector<string>& userInput,
    const string& startSymbol)
{
    vector<string> input = userInput;

    // Add $
    input.push_back(END_MARKER);


    stack<string> st;

    st.push(END_MARKER);
    st.push(startSymbol);


    int index = 0;
    int step = 1;


    cout << "\n\nPARSING STEPS\n";

    cout << left
         << setw(7) << "Step"
         << setw(30) << "Stack"
         << setw(25) << "Input"
         << "Action\n";



    while (!st.empty())
    {
        string top = st.top();

        string current = input[index];


        string stackDisplay =
            stackToString(st);

        string inputDisplay =
            inputToString(input, index);

        if (top == END_MARKER &&
            current == END_MARKER)
        {
            cout << left
                 << setw(7) << step
                 << setw(30) << stackDisplay
                 << setw(25) << inputDisplay
                 << "ACCEPT\n";

            return true;
        }

        if (!isNonTerminal(top))
        {
            if (top == current)
            {
                st.pop();

                index++;

                cout << left
                     << setw(7) << step
                     << setw(30) << stackDisplay
                     << setw(25) << inputDisplay
                     << "Match "
                     << current
                     << "\n";
            }
            else
            {
                cout << left
                     << setw(7) << step
                     << setw(30) << stackDisplay
                     << setw(25) << inputDisplay
                     << "ERROR: expected "
                     << top
                     << "\n";

                return false;
            }
        }


        else
        {
            if (!parsingTable[top].count(current))
            {
                cout << left
                     << setw(7) << step
                     << setw(30) << stackDisplay
                     << setw(25) << inputDisplay
                     << "ERROR: no rule M["
                     << top
                     << ", "
                     << current
                     << "]\n";

                return false;
            }


            vector<string> production =
                parsingTable[top][current];


            st.pop();


            // Don't push epsilon
            if (!(production.size() == 1 &&
                  production[0] == EPSILON))
            {
                for (auto it = production.rbegin();
                     it != production.rend();
                     ++it)
                {
                    st.push(*it);
                }
            }


            cout << left
                 << setw(7) << step
                 << setw(30) << stackDisplay
                 << setw(25) << inputDisplay
                 << productionToString(
                        top,
                        production)
                 << "\n";
        }

        step++;
    }

    return false;
}

int main()
{

    int n;

    cout << "\nEnter number of productions: ";
    cin >> n;


    cout << "\nGrammar format:\n";
    cout << "E=TE'\n";
    cout << "E'=+TE'|#\n";
    cout << "F=(E)|id\n";
    cout << "# = epsilon\n\n";


    for (int i = 0; i < n; i++)
    {
        string input;

        cout << "Production "
             << i + 1
             << ": ";

        cin >> input;


        // Find =
        size_t equalPos =
            input.find('=');


        if (equalPos == string::npos)
        {
            cout << "Invalid production.\n";
            return 0;
        }


        string lhs =
            input.substr(0, equalPos);


        string rhs =
            input.substr(equalPos + 1);


        nonTerminals.insert(lhs);


        vector<string> alternatives;

        string current;

        for (char ch : rhs)
        {
            if (ch == '|')
            {
                alternatives.push_back(current);
                current.clear();
            }
            else
            {
                current += ch;
            }
        }

        alternatives.push_back(current);


        for (string alternative : alternatives)
        {
            vector<string> symbols;

            for (int j = 0;
                 j < (int)alternative.size();)
            {
                // id
                if (j + 1 < alternative.size() &&
                    alternative.substr(j, 2) == "id")
                {
                    symbols.push_back("id");
                    j += 2;
                }

                // E'
                else if (alternative[j] == 'E' &&
                         j + 1 < alternative.size() &&
                         alternative[j + 1] == '\'')
                {
                    symbols.push_back("E'");
                    j += 2;
                }

                // T'
                else if (alternative[j] == 'T' &&
                         j + 1 < alternative.size() &&
                         alternative[j + 1] == '\'')
                {
                    symbols.push_back("T'");
                    j += 2;
                }

                // Single-character symbol
                else
                {
                    symbols.push_back(
                        string(1, alternative[j])
                    );

                    j++;
                }
            }

            grammar[lhs].push_back(symbols);
        }
    }


    string startSymbol;

    cout << "\nEnter start symbol: ";
    cin >> startSymbol;

    calculateFirst();

    calculateFollow(startSymbol);


    printFirst();

    printFollow();

    bool isLL1 =
        generateParsingTable();

    if (!isLL1)
    {
        cout << "Grammar is NOT LL(1) table conflicts.\n";

        return 0;
    }


    printParsingTable();

    cout << "\nEnter input tokens separated by spaces.\n";
    cout << "Example: id + id * id\n";
    cout << "Input: ";


    cin.ignore();

    string line;

    getline(cin, line);


    vector<string> inputTokens;

    string token;

    stringstream ss(line);

    while (ss >> token)
    {
        inputTokens.push_back(token);
    }


    bool result =
        parseInput(
            inputTokens,
            startSymbol
        );


    if (result)
        cout << "RESULT: STRING ACCEPTED\n";
    else
        cout << "RESULT: STRING REJECTED\n";


    return 0;
}