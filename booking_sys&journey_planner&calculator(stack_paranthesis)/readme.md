Big Homework


I.Flight Booking System

This is a simple flight booking system implemented in C++. It allows you to manage flight bookings, check seat availability, book seats for passengers, and cancel bookings.

How to Use:

1.Setup

-Compile and run the code using a C++ compiler.

-Enter the number of flights you want to manage when prompted, then read the instructions showed.

!!!!Do not put more than one space between the operation you want done and the name, please!

2.Booking a Seat

-Use the bookSeat function to reserve a seat for a passenger.
example: f.booSeat("passengerName");

3.Canceling a Booking

-Use the cancelBooking function to cancel a booking by seat index.
example:f.cancelBooking(seatIndex);

4.Displaying Flight Information

-Use the displaySystem function to view the current seat allocation for all flights.

5.Checking Passenger at a Seat
-Use the getPassenger function to check the passenger's name at a specific seat index.
example:f.getPassenger(seatIndex);

Code Structure
-Flight Struct
-Represents a flight with 5 seats.
-FlightBookingSystem Class
-Manages flight bookings.
-Tracks flights, seats, and passenger details.

Code Details
-Constructor
-Initializes the flight booking system with the number of flights.
-Member Functions:
-isfull(): Checks if all seats are booked.
-displaySystem(): Displays the current seating arrangement, meaning it displays for each flight the name of the passenger and, in the end, the fully unoccupied flights.
-getPassenger(seatIndex): Retrieves passenger name at a specified seat and, in case the seat is unbooked it displays this. In addition, it displays if the seat number is valid or not.
-bookSeat(passengerName): Books a seat for a passenger, checking if there is still place in any flight.
-cancelBooking(seatIndex): Cancels a booking for a specific seat index, checking if the index is valid or the seat is unoccupied. It also move the other passengers a seat in front in order not to leave an unoccupied seat. The first seats in the flights are moved into the previous flight.

Variables: a-vector that contains the passengers in a flight
nmax- the maximum value of flights
el-the number of flights that are currently in use
nrflight- the flight where we can find the seatIndex
nrseat-the number of the seat in that flight

-------------
II. Oasis Journey Planner

This program is designed to determine the optimal oasis from which to start a journey across a desert, considering water consumption rates and distances between oases. The goal is to find a starting point that allows for a complete journey without running out of water.

How It Works

Input Reading

The program reads input from a file (input.in) containing data about each oasis.
Each oasis has a specified amount of water (w) and distance to the next oasis (d).

Data Structures

It uses a circular queue (QueueCirc) to manage and iterate through potential starting points efficiently.

Functions

-citire():
Reads the number of oases and the water consumption rate.
Populates the initial circular queue (queueInit) with oasis data.

-parcurgere(QueueCirc<Oasis>& q):

Simulates a journey starting from a given oasis (from the provided queue q).
It calculates the distance that can be covered with the available water.
Continues to the next oasis until it's not possible to proceed further due to insufficient water.
Returns true if the entire journey can be completed with the starting oasis, otherwise, false

-index():

Attempts to find the optimal starting oasis.
Iterates through each oasis as a potential starting point.
Checks if a complete journey is feasible starting from that oasis using parcurgere().
Returns the index of the optimal starting oasis if found; otherwise, returns 0 if no valid starting point is identified.

-main():
Calls citire() to initialize the data.
Determines the optimal oasis index by calling index().
Writes the result to an output file (output.out), indicating either the starting oasis or that the journey is not feasible.
Output
If a valid starting oasis is found, the program outputs the index of the optimal oasis.
Otherwise, it indicates that the journey cannot be completed.

III.Calculator

This program essentially parses input from a file, evaluates arithmetic expressions involving variables and operators, and writes the result to an output file, handling errors like invalid expressions or division by zero.

Variables meaning:

-f=It is used to read input from a file named "input3.txt".
-g= It is used to write output to a file named "output3.txt".

-->Pair=This struct represents a pair consisting of a character variable (var) and an integer value (val)

-->Calculator=This class encapsulates the functionality of a calculator. It includes private member variables and public member functions to evaluate arithmetic expressions.
expressionStack=instance of the Stack<char>class. It is used as a stack to store characters (operators and operands) during expression evaluation.
rezultate=This variable is an instance of the Stack<int> class. It is used to store the results of evaluated expressions.

-->Variables=this array of type Pair is used to store the variables and their corresponding values parsed from the input file.

-variablesCount=This integer variable keeps track of the number of variables stored in the variables array.

-IsOperator(char C)= checks if the character C is one of the common arithmetic operators (+, -, *, /, %)

-IsLetter(char C)=checks if the character C is an uppercase letter (A-Z). It returns true if C is an uppercase letter, otherwise false.

-isInt(double number): checks if a double number is actually an integer. It does so by comparing the number with its floor value. If the difference between the number and its floor value is zero, then it's considered an integer, and the function returns true, otherwise false.

-PerformOperation(char operation, int operand1, int operand2): performs arithmetic operations (+, -, *, /, %) based on the given operation and operands. It returns the result of the operation. If the operation is division (/) or modulo (%), it checks for division by zero and exits with an error message if the second operand is zero.

-readInput(const char filename): we use const because without it we will have an error(Attempting to assign a string literal to a non-const char* pointer (which could be modified) violates the const-correctness principle in C++), reads input from a file specified by filename. It parses each line of the file and separates variable assignments from expressions. If a line contains a variable assignment (=), it extracts the variable name and value, stores them in the variables array, and increments variablesCount. If it's an expression, it passes it to evaluateExpression() for evaluation.

-evaluateExpression(char line): evaluates an arithmetic expression provided in the line parameter. It iterates through each character of the expression. If it encounters a parenthesis, it handles pushing and popping from the stack. If it finds a variable (a letter), it looks up its value from the variables array and pushes it onto the stack. If it finds an operator, it pushes it onto the stack. If it finds an invalid character, it exits with an error message. After evaluating the expression, it pushes the result onto the stack.

-writeOutput()=writes the output to a file (output3.txt). If the rezultate stack is empty, it writes an error message indicating that the expression is empty. Otherwise, it writes the result of the expression, which is at the top of the rezultate stack.

-main():In the main() function, an instance of the Calculator class is created. It reads input from the file input3.txt, evaluates the expression, and writes the output to the file output3.txt.
