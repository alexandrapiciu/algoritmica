#include<iostream>
#include<string>
#include<cstring>

using namespace std;

struct Flight{
    Flight *next;
    Flight *prev;
    string a[5];
    Flight() {  ///constructor
        for (int i = 0; i < 5; i++)
            a[i] = "";
        next=prev=NULL;
    }
};
class FlightBookingSystem {
public:
    Flight *pfirst;
    Flight *plast;
    int el;
    int nmax;
    int isfull(){
        if(el==nmax*5)
            return 1;
        return 0;
    }
    void displaySystem(){
        Flight *paux;

        paux = pfirst; //an auxiliary node in order to go through all flights
        int cel=1; //it is a variable used to know at what node we are
        while (paux != NULL)
        {
            cout<<"For flight "<<cel<<" the following passengers have a seat "<<'\n';
            for(int i=0;i<5;i++){ ///for the unoccupied seats we display -
                if(paux->a[i]=="")
                    cout<<"- "<<endl;
                else
                    cout<<paux->a[i]<<endl;
            }
            cout<<endl;
            cel++;
            paux = paux->next;
        }
        for(int i=cel;i<=nmax;i++) ///the rest of the flights
            cout<<"Flight "<<i<<" is fully unbooked"<<endl<<endl;
    }
    string getPassenger(int seatIndex){
        if(seatIndex<0 || seatIndex>nmax*5)
            return "not a valid seat number";
        int nrflight=seatIndex/5+1;
        int nrseat=seatIndex%5;

        Flight *paux;
        paux = pfirst;
        int cel=1;
        while (paux != NULL)
        {
            if(cel==nrflight){ ///we verify if the flight number is correct
                if(paux->a[nrseat]=="") ///because we initially initialized with "" the elements in a
                    return "unbooked";
                return paux->a[nrseat];  ///because we know it is booked and valid
            }
            cel++;
            paux = paux->next;
        }
        return "unbooked";  ///because it is not in the flights we checked, meaning it is in the fully unoccupied flights
    }
    void bookSeat(string passengerName){
        int i=0;
        if(pfirst!=NULL) {
            while (plast->a[i] != "" && i < 5) { //if there are unbooked seats in that flight
                i++;
            }
            if (i < 5){
                plast->a[i] = passengerName;
                el++;
            }
            else {
                if (isfull() == 1)
                    cout << "no available seats" << endl;
                else { ///meaning we go into a fully unbooked flight
                    Flight *paux=new Flight();

                    paux->a[0] = passengerName;
                    paux->prev = plast;
                    paux->next = NULL;

                    if (plast != NULL)
                        plast->next = paux;

                    plast = paux;
                    el++;
                }
            }
        }
        else { ///it is the first booked seat in the system
            Flight *paux=new Flight();
            paux->a[0] = passengerName;
            pfirst = plast = paux;
            pfirst->prev = NULL;
            plast->next = NULL;
            el++;
        }
    }

    void cancelBooking(int seatIndex) {

        if (seatIndex < 0 || seatIndex >= nmax * 5) {    // Validate seatIndex
            cout << "invalid seat numberxs please enter a seat index between 0 and " << (nmax * 5 - 1) << "." << endl;
            return;
        }


        int flightNumber = seatIndex / 5 + 1; /// calculate flight number and seat number within the flight the same way as before
        int seatNumber = seatIndex % 5;

        Flight *currentFlight = pfirst;
        int currentFlightNum = 1;
        while (currentFlight != NULL && currentFlightNum < flightNumber) { ///parcurgem pana gasim zborul
            currentFlightNum++;
            currentFlight = currentFlight->next;
        }

        if (currentFlight == NULL) {       /// check if the specified flight exists
            cout << "flight " << flightNumber << " does not exist." << endl;
            return;
        }

        if (currentFlight->a[seatNumber].empty()) {        /// check if the seat is already unbooked
            cout << "seat " << seatIndex << " in flight " << flightNumber << " is already unbooked." << endl;
            return;
        }

        for (int i = seatNumber; i < 4; i++)     // Move passengers to the left to fill the canceled seat within the same flight
            currentFlight->a[i] = currentFlight->a[i + 1];

        currentFlight->a[4] = ""; ///unbooks he seat

        Flight *nextFlight = currentFlight->next;    /// move passengers from next flights to fill the canceled seat
        while (nextFlight != nullptr) {
            currentFlight->a[4] = nextFlight->a[0];   /// move the first passenger from the next flight to the current flight

            for (int i = 0; i < 4; i++)     // moves passengers within the next flight to the left

                nextFlight->a[i] = nextFlight->a[i + 1];
            nextFlight->a[4] = "";     /// clear the last seat in the next flight
            currentFlight = nextFlight;      /// Moves to the next flight
            nextFlight = nextFlight->next;
        }

        cout << "Booking canceled for seat " << seatIndex << " in flight " << flightNumber << "." << endl;
        el--; // decrement the count of booked seats
    }



    FlightBookingSystem( int n){ //constructor
        el=0;
        nmax=n;
        pfirst=NULL;
        plast=NULL;
    }
};


int main() {
    int n;
    cout << "Enter the number of flights: ";
    cin >> n;

    FlightBookingSystem f(n);

    cout << "Available commands:" << endl;
    cout << "book <passengerName> - Book a seat for the passenger" << endl;
    cout << "cancel <seatIndex> - Cancel booking for the seat (0-24)" << endl;
    cout << "get <seatIndex> - Get passenger name for the seat (0-24)" << endl;
    cout << "display - Display the flight booking system" << endl;
    cout << "done - Exit the program" << endl;

    char command[20];
    while (true) {
        cout << "Enter command: ";
        cin >> command;

        if (strcmp(command, "done") == 0) {
            cout << "Exiting program" << endl;
            break;
        } else if (strcmp(command, "book") == 0) {
            char passengerName[100];
            cin.ignore(); /// clear buffer
            cin.getline(passengerName, 100);
            f.bookSeat(passengerName);
        } else if (strcmp(command, "cancel") == 0) {
            int seatIndex;
            cin >> seatIndex;
            f.cancelBooking(seatIndex);
        } else if (strcmp(command, "get") == 0) {
            int seatIndex;
            cin >> seatIndex;
            cout << "Passenger at seat " << seatIndex << " is: " << f.getPassenger(seatIndex) << endl;
        } else if (strcmp(command, "display") == 0)
            f.displaySystem();
        else
            cout << "Invalid command. Please try again" << endl;
    }

    return 0;
}