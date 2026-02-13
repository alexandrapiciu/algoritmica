This program essentially parses input from a file, evaluates arithmetic expressions involving variables and operators, and writes the result to an output file, handling errors like invalid expressions or division by zero.
Variables meaning:
f=It is used to read input from a file named "input3.txt".
g= It is used to write output to a file named "output3.txt".
Pair=This struct represents a pair consisting of a character variable (var) and an integer value (val)
Calculator=This class encapsulates the functionality of a calculator. It includes private member variables and public member functions to evaluate arithmetic expressions.
expressionStack=instance of the Stack<char>class. It is used as a stack to store characters (operators and operands) during expression evaluation.
rezultate=This variable is an instance of the Stack<int> class. It is used to store the results of evaluated expressions.
Variables=this array of type Pair is used to store the variables and their corresponding values parsed from the input file.
variablesCount=This integer variable keeps track of the number of variables stored in the variables array.
IsOperator(char C)= checks if the character C is one of the common arithmetic operators (+, -, *, /, %)
IsLetter(char C)=checks if the character C is an uppercase letter (A-Z). It returns true if C is an uppercase letter, otherwise false.
isInt(double number): checks if a double number is actually an integer. It does so by comparing the number with its floor value. If the difference between the number and its floor value is zero, then it's considered an integer, and the function returns true, otherwise false.
PerformOperation(char operation, int operand1, int operand2): performs arithmetic operations (+, -, *, /, %) based on the given operation and operands. It returns the result of the operation. If the operation is division (/) or modulo (%), it checks for division by zero and exits with an error message if the second operand is zero.
readInput(const char filename): we use const because without it we will have an error(Attempting to assign a string literal to a non-const char* pointer (which could be modified) violates the const-correctness principle in C++), reads input from a file specified by filename. It parses each line of the file and separates variable assignments from expressions. If a line contains a variable assignment (=), it extracts the variable name and value, stores them in the variables array, and increments variablesCount. If it's an expression, it passes it to evaluateExpression() for evaluation.
evaluateExpression(char line): evaluates an arithmetic expression provided in the line parameter. It iterates through each character of the expression. If it encounters a parenthesis, it handles pushing and popping from the stack. If it finds a variable (a letter), it looks up its value from the variables array and pushes it onto the stack. If it finds an operator, it pushes it onto the stack. If it finds an invalid character, it exits with an error message. After evaluating the expression, it pushes the result onto the stack.
writeOutput()=writes the output to a file (output3.txt). If the rezultate stack is empty, it writes an error message indicating that the expression is empty. Otherwise, it writes the result of the expression, which is at the top of the rezultate stack.
main():In the main() function, an instance of the Calculator class is created. It reads input from the file input3.txt, evaluates the expression, and writes the output to the file output3.txt.
