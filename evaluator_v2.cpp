#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <cctype>
#include <vector>

using namespace std;

// Check if a character is an operator
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Return precedence of an operator
int getPrec(const string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    return 0;
}

// Split expression into tokens (numbers, variables, operators)
vector<string> tokenize(const string& expr) {
    vector<string> tokens;
    int i = 0;
    int n = (int)expr.size();

    while (i < n) {
        if (expr[i] == ' ') {
            i++;
            continue;
        }
        // Variable name
        if (isalpha(expr[i]) || expr[i] == '_') {
            string var = "";
            while (i < n && (isalnum(expr[i]) || expr[i] == '_')) {
                var += expr[i];
                i++;
            }
            tokens.push_back(var);
        }
        // Number
        else if (isdigit(expr[i])) {
            string num = "";
            while (i < n && (isdigit(expr[i]) || expr[i] == '.')) {
                num += expr[i];
                i++;
            }
            tokens.push_back(num);
        }
        else if (expr[i] == '(' || expr[i] == ')') {
            tokens.push_back(string(1, expr[i]));
            i++;
        }
        else if (isOperator(expr[i])) {
            tokens.push_back(string(1, expr[i]));
            i++;
        }
        else {
            cerr << "Syntax error: unknown character '" << expr[i] << "'" << endl;
            exit(1);
        }
    }
    return tokens;
}

// Convert infix tokens to postfix
vector<string> toPostfix(const vector<string>& tokens) {
    vector<string> out;
    stack<string> stk;

    for (int i = 0; i < (int)tokens.size(); i++) {
        const string& tok = tokens[i];

        // Operand: number or variable
        if (!tok.empty() && (isdigit(tok[0]) || isalpha(tok[0]) || tok[0] == '_')) {
            out.push_back(tok);
        }
        else if (tok == "(") {
            stk.push(tok);
        }
        else if (tok == ")") {
            bool found = false;
            while (!stk.empty()) {
                if (stk.top() == "(") {
                    stk.pop();
                    found = true;
                    break;
                }
                out.push_back(stk.top());
                stk.pop();
            }
            if (!found) {
                cerr << "Syntax error: mismatched parentheses" << endl;
                exit(1);
            }
        }
        else if (tok.size() == 1 && isOperator(tok[0])) {
            while (!stk.empty() && stk.top() != "(" && getPrec(stk.top()) >= getPrec(tok)) {
                out.push_back(stk.top());
                stk.pop();
            }
            stk.push(tok);
        }
    }

    while (!stk.empty()) {
        if (stk.top() == "(") {
            cerr << "Syntax error: mismatched parentheses" << endl;
            exit(1);
        }
        out.push_back(stk.top());
        stk.pop();
    }

    return out;
}

// Collect unique variable names in order of first appearance
vector<string> getVariables(const vector<string>& tokens) {
    vector<string> vars;
    for (int i = 0; i < (int)tokens.size(); i++) {
        const string& tok = tokens[i];
        if (!tok.empty() && (isalpha(tok[0]) || tok[0] == '_')) {
            bool found = false;
            for (int j = 0; j < (int)vars.size(); j++) {
                if (vars[j] == tok) { found = true; break; }
            }
            if (!found) vars.push_back(tok);
        }
    }
    return vars;
}

// Evaluate postfix expression with variable values
double evaluate(const vector<string>& postfix, const map<string, double>& mp) {
    stack<double> st;

    for (int i = 0; i < (int)postfix.size(); i++) {
        const string& tok = postfix[i];

        if (!tok.empty() && isdigit(tok[0])) {
            st.push(stod(tok));
        }
        else if (!tok.empty() && (isalpha(tok[0]) || tok[0] == '_')) {
            map<string, double>::const_iterator it = mp.find(tok);
            if (it == mp.end()) {
                cerr << "Runtime error: variable '" << tok << "' not found" << endl;
                exit(2);
            }
            st.push(it->second);
        }
        else if (tok.size() == 1 && isOperator(tok[0])) {
            if (st.size() < 2) {
                cerr << "Runtime error: not enough operands for operator '" << tok << "'" << endl;
                exit(2);
            }
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            if      (tok[0] == '+') st.push(a + b);
            else if (tok[0] == '-') st.push(a - b);
            else if (tok[0] == '*') st.push(a * b);
            else if (tok[0] == '/') {
                if (b == 0.0) {
                    cerr << "Logical error: division by zero" << endl;
                    exit(3);
                }
                st.push(a / b);
            }
        }
    }

    if (st.size() != 1) {
        cerr << "Runtime error: expression evaluation failed" << endl;
        exit(2);
    }
    return st.top();
}

int main() {
    string input;
    cout << "Enter expression: ";
    getline(cin, input);

    if (input.empty()) {
        cerr << "Syntax error: empty expression" << endl;
        return 1;
    }

    vector<string> tokens = tokenize(input);
    vector<string> vars = getVariables(tokens);
    map<string, double> mp;

    for (int i = 0; i < (int)vars.size(); i++) {
        cout << "Enter value for " << vars[i] << ": ";
        double val;
        cin >> val;
        mp[vars[i]] = val;
    }

    vector<string> postfix = toPostfix(tokens);
    double result = evaluate(postfix, mp);

    cout << "Result: " << result << endl;
    return 0;
}
