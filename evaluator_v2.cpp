#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <cctype>
#include <vector>
#include <cmath>

using namespace std;

// Check if a character is a binary operator
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Return precedence of a binary operator token
int binaryPrec(const string& op) {
    if (op == "+" || op == "-") {
        return 1;
    }
    if (op == "*" || op == "/") {
        return 2;
    }
    return 0;
}

// Replace [ ] { } with ( ) so all bracket types are handled uniformly
string normalizeBrackets(const string& expr) {
    string result = expr;
    for (int i = 0; i < (int)result.size(); i++) {
        if (result[i] == '[' || result[i] == '{') {
            result[i] = '(';
        } else if (result[i] == ']' || result[i] == '}') {
            result[i] = ')';
        }
    }
    return result;
}

// Split the expression into tokens
// Unary minus is represented as the special token "~"
vector<string> tokenize(const string& expr) {
    vector<string> tokens;
    int i = 0;
    int n = (int)expr.size();

    while (i < n) {
        // Skip spaces
        if (expr[i] == ' ') {
            i++;
            continue;
        }

        // Variable name (starts with letter or underscore)
        if (isalpha(expr[i]) || expr[i] == '_') {
            string var = "";
            while (i < n && (isalnum(expr[i]) || expr[i] == '_')) {
                var += expr[i];
                i++;
            }
            tokens.push_back(var);
        }
        // Number (integer or decimal)
        else if (isdigit(expr[i])) {
            string num = "";
            while (i < n && (isdigit(expr[i]) || expr[i] == '.')) {
                num += expr[i];
                i++;
            }
            tokens.push_back(num);
        }
        // Parentheses
        else if (expr[i] == '(' || expr[i] == ')') {
            tokens.push_back(string(1, expr[i]));
            i++;
        }
        // Operators
        else if (isOperator(expr[i])) {
            // '-' is unary if it appears at the start, or after '(', '~', or another operator
            if (expr[i] == '-') {
                bool unary = tokens.empty();
                if (!unary) {
                    const string& prev = tokens.back();
                    if (prev == "(" || prev == "~" || (prev.size() == 1 && isOperator(prev[0]))) {
                        unary = true;
                    }
                }
                if (unary) {
                    tokens.push_back("~");
                    i++;
                    continue;
                }
            }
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

//after an operand is sent to output, flush any pending unary ~ from the stack
void flushUnary(stack<string>& stk, vector<string>& out) {
    while (!stk.empty() && stk.top() == "~") {
        out.push_back("~");
        stk.pop();
    }
}

// Convert infix token list to postfix
vector<string> toPostfix(const vector<string>& tokens) {
    vector<string> out;
    stack<string> stk;

    for (int i = 0; i < (int)tokens.size(); i++) {
        const string& tok = tokens[i];

        // Operand: number or variable
        if (!tok.empty() && (isdigit(tok[0]) || isalpha(tok[0]) || tok[0] == '_')) {
            out.push_back(tok);
            flushUnary(stk, out);
        }
        // Unary minus push to stack will be out after its operand
        else if (tok == "~") {
            stk.push(tok);
        }
        
        else if (tok == "(") {
            stk.push(tok);
        }
        // pop until matching (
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
           
            flushUnary(stk, out);
        }
        
        else if (tok.size() == 1 && isOperator(tok[0])) {
           
            while (!stk.empty() && stk.top() != "(" && stk.top() != "~") {
                if (binaryPrec(stk.top()) >= binaryPrec(tok)) {
                    out.push_back(stk.top());
                    stk.pop();
                } else {
                    break;
                }
            }
            stk.push(tok);
        }
        else {
            cerr << "Syntax error: unexpected token '" << tok << "'" << endl;
            exit(1);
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
                if (vars[j] == tok) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                vars.push_back(tok);
            }
        }
    }
    return vars;
}


double evaluate(const vector<string>& postfix, const map<string, double>& mp) {
    stack<double> st;

    for (int i = 0; i < (int)postfix.size(); i++) {
        const string& tok = postfix[i];

        // Unary minus: negate the top of the stack
        if (tok == "~") {
            if (st.empty()) {
                cerr << "Runtime error: not enough operands for unary minus" << endl;
                exit(2);
            }
            double a = st.top();
            st.pop();
            st.push(-a);
        }
        // Number literal
        else if (!tok.empty() && isdigit(tok[0])) {
            try {
                st.push(stod(tok));
            } catch (...) {
                cerr << "Runtime error: bad number '" << tok << "'" << endl;
                exit(2);
            }
        }
        // Variable: look up its value
        else if (!tok.empty() && (isalpha(tok[0]) || tok[0] == '_')) {
            map<string, double>::const_iterator it = mp.find(tok);
            if (it == mp.end()) {
                cerr << "Runtime error: variable '" << tok << "' not found" << endl;
                exit(2);
            }
            st.push(it->second);
        }
        // Binary operator
        else if (tok.size() == 1 && isOperator(tok[0])) {
            if (st.size() < 2) {
                cerr << "Runtime error: not enough operands for operator '" << tok << "'" << endl;
                exit(2);
            }
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            char op = tok[0];

            if (op == '+') {
                st.push(a + b);
            } else if (op == '-') {
                st.push(a - b);
            } else if (op == '*') {
                st.push(a * b);
            } else if (op == '/') {
                if (b == 0.0) {
                    cerr << "Logical error: division by zero" << endl;
                    exit(3);
                }
                st.push(a / b);
            }
        }
        else {
            cerr << "Runtime error: unknown token '" << tok << "'" << endl;
            exit(2);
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
    getline(cin, input);

    if (input.empty()) {
        cerr << "Syntax error: empty expression" << endl;
        return 1;
    }

    // Normalize all bracket types to ( )
    string normalized = normalizeBrackets(input);

    // Tokenize
    vector<string> tokens = tokenize(normalized);

    if (tokens.empty()) {
        cerr << "Syntax error: no valid tokens found" << endl;
        return 1;
    }

    // Expression must not start with a binary operator (unary - is already converted to ~)
    const string& firstToken = tokens[0];
    if (firstToken.size() == 1 && isOperator(firstToken[0]) && firstToken[0] != '-') {
        cerr << "Syntax error: expression starts with operator '" << firstToken << "'" << endl;
        return 1;
    }

    // Expression must not end with any operator
    const string& lastToken = tokens.back();
    if ((lastToken.size() == 1 && isOperator(lastToken[0])) || lastToken == "~") {
        cerr << "Syntax error: expression ends with operator" << endl;
        return 1;
    }

    // Two consecutive operands without an operator between them
    for (int i = 0; i + 1 < (int)tokens.size(); i++) {
        const string& curr = tokens[i];
        const string& next = tokens[i + 1];
        bool currIsOperand = !curr.empty() && (isdigit(curr[0]) || isalpha(curr[0]) || curr[0] == '_');
        bool nextIsOperand = !next.empty() && (isdigit(next[0]) || isalpha(next[0]) || next[0] == '_');
        if (currIsOperand && nextIsOperand) {
            cerr << "Syntax error: missing operator between '" << curr << "' and '" << next << "'" << endl;
            return 1;
        }
    }


    vector<string> postfix = toPostfix(tokens);

    vector<string> vars = getVariables(tokens);
    map<string, double> mp;

    for (int i = 0; i < (int)vars.size(); i++) {
        cerr << "Enter value for " << vars[i] << ": ";
        double val;
        if (!(cin >> val)) {
            cerr << "Runtime error: invalid input for variable '" << vars[i] << "'" << endl;
            return 2;
        }
        mp[vars[i]] = val;
    }

    // Print postfix expression 
    for (int i = 0; i < (int)postfix.size(); i++) {
        if (i != 0) {
            cout << " ";
        }
        cerr << postfix[i];
    }
    cerr << endl;

    // Evaluate and print result to stdout
    double result = evaluate(postfix, mp);

    if (result == floor(result) && !isinf(result) && fabs(result) < 1e15) {
        cout << (long long)result << endl;
    } else {
        cout << result << endl;
    }

    return 0;
}
