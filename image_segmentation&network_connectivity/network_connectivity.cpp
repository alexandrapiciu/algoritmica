#include <iostream>

using namespace std;

//the matrix of adjacency
int a[101][101];

//the number of nodes beginning from 1
int n;

 //to see whether we went through that node when we traversed the graph
 bool visited[101];

void parcurgere( int node) {
    visited[node] = true;
    for (int i = 1; i <= n; ++i) {
        if (a[node][i]) {
            if (!visited[i])
               parcurgere(i);
        }
    }
}

//we read the input, first the number of nodes then we read until we encounter 0
void citire(){
    cin>>n;
    int c,b;
    cin>>c;
    while(c){
        if(c<0||c>n){
            cout<<"not a valid node, please enter another value"<<endl;
            cin>>c;
        }
        if(c!=0) {
            cin >> b;
            a[c][b] = a[b][c] = 1; ///we add a connection
            cin >> c;
        }
    }
}

int main() {
    citire();
    parcurgere(1);
    bool ok=true;

    ///if all the nodes have been visited then we can say that all devices are connected
    for(int i=1;i<=n&&ok==true;i++)
        if(visited[i]==0)
            ok=false;

    cout<<boolalpha<<ok; ///boolalpha is used in order to appear true instead of 1
    return 0;
}
