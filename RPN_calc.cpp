#include <stack>
#include <string>
#include <iostream>
#include <stdexcept>

// RPN stands for Reverse Polish Notation

int is_op(char c) {

    bool result = false;
    
    switch (c) {
        case '+':
            result = true;
            break;
        
        case '-':
            result = true;
            break;
        
        case '*':
            result = true;
            break;
        
        case '/':
            result = true;
            break;

        default:
            break;
    }

    return result;
}

int char2int(char c) {return (int)(c - '0');}

int compute(char op, char a, char b) {

    switch (op) {
        case '+':
            return char2int(a) + char2int(b);
            break;
        
        case '-':
            return char2int(a) - char2int(b);
            break;
        
        case '*':
            return char2int(a) * char2int(b);
            break;
        
        case '/':
            return char2int(a) / char2int(b);
            break;

        default:
            throw std::runtime_error("<ERROR> - Unknown operation\n");
            break;
    }

    return 1;
}

int main(int argc, char const *argv[]) {
    
    std::stack<char> calc;
    int result, operand = 0;
    char a, b;
    std::string input;

    std::cout << "Please enter a character sequence to be calculated in RPN:\n";
    std::getline(std::cin, input);
    
    for (char c:input) {
        if (is_op(c)) {
            if (calc.empty()) {result = -1; break;}
            else {
                
                b = calc.top();
                calc.pop();

                if (calc.empty()) {result = -1; break;}
                else {
                    a = calc.top();
                    calc.pop();

                    result = compute(c, a, b);
                    calc.push(result + '0'); // conversion to char to fit stack type
                    result = 0;
                }
            }
        } else {
            if (c < '0' || c > '9') {result = -1; break;}
            else {calc.push(c);}
        }
    }    

    if (result == -1) {
        std::cout << "<ERROR> - Sequence is invalid\n";
        return 1;
    }
    
    std::cout << "Result is " << calc.top() << "\n";
    return 0;
}
