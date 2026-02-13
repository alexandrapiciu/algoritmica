#include <iostream>
#include <cmath>



/*
 230 128 255 128 255 230
1 255 1 230 204 255
1 230 1 255 100 255
1 1 1 255 133 255
1 255 1 1 255 255
255 128 255 128 230 255
 */
using namespace std;

///queue's template
#define NMAX 100


using namespace std;



/// the initial matrix with brightness
int a[6][6];
///the new matrix
int n[6][6];
/// the adjacency matrix
int adj[38][38];
///residual graph
int r[38][38];
int source=0;
int sink=37;


void dfs(int start, bool visited[]) {
    visited[start] = true;

    for(int i = 0; i < 38; i++) {
        if(adj[start][i] && !visited[i]) {
            dfs(i, visited);
        }
    }
}


int minFlow(){
    int min=256;
    for(int i=1;i<37;i++){
        for(int j=1;j<37;j++){
            if(r[i][j]<min&&r[i][j])
                min=r[i][j];
        }
    }
    return min;
}

void cut(){
    int min=minFlow();
   /// cout << "=" << min << "=" << endl;
    for(int i=1;i<37;i++)
        for(int j=1;j<37;j++){
            if(r[i][j]>min){
                adj[i][j]=adj[j][i]=0;
                adj[source][i]=adj[i][source]=adj[i][sink]=adj[sink][i]=0;
                adj[source][j]=adj[j][source]=adj[j][sink]=adj[sink][j]=0;

            }
        }
}
int main() {
    ///reading the input
    for(int i=0; i<6; i++) {
        for(int j=0; j<6; j++) {
            cin >> a[i][j];
        }
    }

    /// create the adjacency matrix and the residual graph
    for(int i=0; i<6; i++)
        for(int j=0; j<6; j++) {
            int current = i*6 + j + 1;
            // connect to the right (i, j+1)
            if (j < 5) {
                adj[current][current + 1] = adj[current + 1][current] = 1;
                int val=abs(a[i][j]-a[i][j+1]);
                if(val>=10)
                    r[current][current + 1] = r[current + 1][current] = 255-val;
            }
            // connect to the left (i, j-1)
            if (j > 0) {
                adj[current][current - 1] = adj[current - 1][current] = 1;
                int val=abs(a[i][j]-a[i][j-1]);
                if(val>=10)
                    r[current][current - 1] = r[current - 1][current] = 255-val;
            }
            // connect to the top (i-1, j)
            if (i > 0) {
                adj[current][current - 6] = adj[current - 6][current] = 1;
                int val=abs(a[i][j]-a[i-1][j]);
                if(val>=10)
                    r[current][current - 6] = r[current - 6][current] = 255-val;
            }
            // connect to the bottom (i+1, j)
            if (i < 5) {
                adj[current][current + 6] = adj[current + 6][current] = 1;
                int val=abs(a[i][j]-a[i+1][j]);
                if(val>=10)
                    r[current][current +6] = r[current + 6][current] = 255-val;
            }
        }


    /// connect the starting node to every node
    for(int j=1; j<=36; j++) {
        adj[0][j] = 1;
        adj[j][37] = 1; /// connect every node to the ending node (37)
    }

    /// set connections to and from the starting and ending nodes
    for(int i=0; i<37; i++) {
        adj[i][0] = adj[37][i] = 0;
    }
    for(int i=1;i<37;i++){
        r[i][0]=r[37][i]=255;
    }


    /// display the adjacency matrix
    /*for(int i=0; i<=37; i++) {
        for(int j=0; j<=37; j++) {
            cout << adj[i][j] << " ";
        }
        cout << '\n';
    }
     */
    /*
    cout<<"residual graph"<<endl;
    for(int i=0; i<=37; i++) {
        for(int j=0; j<=37; j++) {
            cout << r[i][j] << " ";
        }
        cout << '\n';
    }
*/

    cut();
    bool visited1[38];
    for(int i = 0; i < 38; i++) {
        visited1[i] = 0;
    }

    dfs(0, visited1);

    for(int i=1;i<37;i++){
        ///cout << visited1[i] << " = ";
        int r1=(i-1)/6 , c1=(i-1)%6;
        if(visited1[i] && ((minFlow() + a[r1][c1]) <= 255)){
            n[r1][c1]=a[r1][c1];
        }
    }

    cout<<"new image:"<<endl;
    for(int i=0;i<6;i++){
        for(int j=0;j<6;j++)
            cout<<n[i][j]<<" ";
        cout<<endl;
    }
    return 0;
}