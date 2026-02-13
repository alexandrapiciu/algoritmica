#include<iostream>
#include <fstream>
#include "queue.h"
using namespace std;

ifstream f("input.in");
ofstream g("output.out");

struct Oasis {
    double water;
    double distanceToNext;
};

int numOasis, consumptionRate;
Oasis oasis;
QueueCirc<Oasis> queueInit;

void citire(){
          int w,d;
          f>>numOasis;
          f>>consumptionRate;
          for(int i=1;i<=numOasis;i++){ ///we read each oasis and we add them to the initial queue
                    f>>w>>d;
                    oasis.distanceToNext=d;
                    oasis.water=w;
                    queueInit.enqueue(oasis);
          }
}
 bool parcurgere(QueueCirc<Oasis>&q){ ///we check if we can do the journey from that oasis
                    oasis=q.dequeue();
                    double w=oasis.water;
                    double D=100.0*w/consumptionRate;
                    while(D>oasis.distanceToNext && !q.isEmpty()){  ///if the distance we can cover with the water we have
                              w-=oasis.distanceToNext*consumptionRate/100.0;  ///we have consumed said water
                              oasis=q.dequeue(); ///we go to a new oasis
                              w+=oasis.water; ///we take the water from that oasis ,too
                              D=100.0*w/consumptionRate; ///the new distance we can cover
                    }
                    if(q.isEmpty()) ///if we went through all the oases
                              return true;
                    return false; ///there are some oases we have not been through
 }
int index(){ ///returning the index of the oasis we should start our journey from(if its possible)

          QueueCirc<Oasis> queueaux;
          for(int i=1;i<=numOasis;i++){ ///we try all the possibilities
                    queueaux=queueInit;

                    if(parcurgere(queueaux)==true)
                              return i;
                    oasis=queueInit.dequeue(); ///we add the first oasis to the end of the queue and we start again
                    queueInit.enqueue(oasis);
          }
          return 0; ///we have found no option
}


int main() {

          citire();
    f.close();
    int indice=index();
          if(indice!=0) ///if we have found the oasis
                    g << indice << " is the oasis from where we can start our journey";
          else
                    g<<"the journey cannot be made";
    g.close();
    return 0;
}
