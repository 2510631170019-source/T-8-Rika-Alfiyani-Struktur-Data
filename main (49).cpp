#include <iostream>
#include <conio.h>
using namespace std;

#define MAX 999
int graph[MAX][MAX]; // Deklarasi matriks 2D sebagai fondasi graf
int n;

void cetakCostList(){
    cout << "Cost List :" << endl;
    for(int i=0; i<n; i++){
        cout << "\t";
        for(int j=0; j<n; j++){
            cout << graph[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
}

void tspGreedy(int start){
    int visited[MAX] = {0}; // Tandai simpul yang sudah dikunjungi
    int path[MAX];
    int totalCost = 0;
    int idx = 0;

    int current = start;
    visited[current] = 1;
    path[idx++] = current;

    for(int step=0; step<n-1; step++){
        int next = -1;
        int minCost = MAX;

        // Cari simpul terdekat yang belum dikunjungi
        for(int j=0; j<n; j++){
            if(!visited[j] && graph[current][j] != 0 && graph[current][j] < minCost){
                minCost = graph[current][j];
                next = j;
            }
        }

        totalCost += minCost;
        visited[next] = 1;
        path[idx++] = next;
        current = next;
    }

    // Kembali ke titik awal
    totalCost += graph[current][start];
    path[idx++] = start;

    cout << "Jalur Terpendek :" << endl;
    for(int i=0; i<idx; i++){
        cout << path[i]+1;
        if(i < idx-1) cout << "--->";
    }
    cout << endl << endl;
    cout << "Minimum Cost : " << totalCost << endl;
}

int main(){
    int start;

    cout << "Masukkan jumlah simpul (n) : ";
    cin >> n;

    // Input nilai bobot antar simpul ke adjacency matrix
    cout << "\nMasukkan nilai Cost List :" << endl;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cout << "Simpul " << i+1 << " ke Simpul " << j+1 << " = ";
            cin >> graph[i][j];
        }
    }

    cout << endl;
    cetakCostList();

    cout << "Masukkan titik awal : ";
    cin >> start;
    cout << endl;

    tspGreedy(start-1); // Konversi ke index 0-based

    getch();
    return 0;
}