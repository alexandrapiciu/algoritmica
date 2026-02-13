#include<iostream>
#include<fstream>//files
#include<cstring>
#include<cmath>//for floor
#include "mystack.h"
using namespace std;

#define NMAX 50

ifstream f("input3.txt");
ofstream g("output3.txt");

struct Pair {
    char var;
    int val;
};

class Calculator {
private:
    Stack<char> expressionStack;
    Stack<int> rezultate; //stack for our results,easier to acces the result
    Pair variables[NMAX];//set a dimension for our variables
    int variablesCount; //nr de variabile

public:
    Calculator() : variablesCount(0) {}//constructor

    bool IsOperator(char C) {
        return (C == '+' || C == '-' || C == '*' || C == '/' || C == '%');
    }
     bool IsLetter(char C)
    {
	bool result = (C >= 'A' && C <= 'Z');
	return result;
    } 
  bool isInt(double number) {
        int x=floor(number);//floor aproximates to an int our number 
    return (number-x== 0);
    
   }

   int PerformOperation(char operation, int operand1, int operand2) {
    switch (operation) {
        case '+': return operand1 + operand2;
        case '-': return operand1 - operand2;
        case '*': return operand1 * operand2;
        case '/': 
            if (operand2 == 0) {
                g << "Error: Division by zero." << endl;
                exit(1);// it means that the program is terminating abnormally due to an error condition
            }
            return operand1 / operand2;
        case '%': 
            if (operand2 == 0) {
                g << "Error: Modulo by zero." << endl;
                exit(1);
            }
            return operand1 % operand2;
        default:
            g << "Invalid operator" << endl;
            exit(1);
    }
}
    void readInput(const char* filename) {
        char line[40];
        while(f >> line) {
     if(strchr(line, '=')) {
    char* ptr = strtok(line, "="); 
    char var; 
    int val; 
    if (ptr != NULL) {
        var = *ptr; 
        if(!IsLetter(var)){//if is not upper letter our char we have an error
            g<<"Invalid numerical values and/or variable names";
            exit(1);
        }
    }

    ptr = strtok(NULL, "="); 

    if (ptr != NULL) {
        val = atoi(ptr);///char-to-int
         if(!isInt(val)){
            g<<"Invalid numerical values and/or variable names";
            exit(1);
        }
        
    }
       variables[variablesCount++] = { var, val };
      } else {
                evaluateExpression(line);//our expression to calculate
            }
        }
    }

   void evaluateExpression(char* line) {
    int nrpar=0;
    int result=0;
    for(int i = 0; line[i] != '\0'; i++) {
        if(line[i] == '(') {
            nrpar++;
            expressionStack.push(line[i]); 
        } else if(line[i] == ')' && !expressionStack.isEmpty()) {
            nrpar--;
            int operand1=expressionStack.pop();//last elem added in the stack that we need to perform op on
            char op=expressionStack.pop();
             if(IsOperator(op)){
            int operand2=expressionStack.pop();//first element added in the stack that we need to perform op on
              result = PerformOperation(op,operand2,operand1);//is a stack that's why we chose this order for operations
             expressionStack.push(result);
             rezultate.push(result);
              }
            if(nrpar<0){//if we don t have an odd number->we didn't close correctly our paranthesis
               g << "Error: Unmatched closing parenthesis." << endl;
                exit(1);
            } 
        } else if(IsLetter(line[i])) {
            bool ok=false;
            char var = line[i];
            int val = 0;
            for(int j = 0; j < variablesCount; j++) {
                if(variables[j].var == var) {//we verify if our char coresponds to a Pair variables[index].char and we search for it s int value in order to get the int value in the expression
                   {
                    val = variables[j].val;
                   ok=true;
                  break;
                   }
                }
            }
            if (ok==false)
                {
                    g<<"Variable used in expression is not defined"; //if we don't finde the variable->it is not defined
                    exit(1);
                }
        expressionStack.push(val);
        } else if(IsOperator(line[i])) {
            expressionStack.push(line[i]); // Push operator onto stack
        } else {
            // Invalid character in expression
            g << "Error: Invalid character '" << line[i] << "' in expression." << endl;
            exit(1);
        }  
        }
    expressionStack.push(result);
   }

    void writeOutput() {
 
       if (rezultate.isEmpty()) {
        g << "Error: Expression is empty." << endl;
    } else {
        g << "Result=" << rezultate.peek() << endl;
    }
    }

    ~Calculator() {}//destructor 
};

int main() {
    Calculator calculator;
    calculator.readInput("input3.txt");
    calculator.writeOutput();
    return 0;
}