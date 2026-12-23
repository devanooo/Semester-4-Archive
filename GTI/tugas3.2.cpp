
#include <iostream>
using namespace std;

struct Point {
    int x;
    int y;
};

Point transform(Point p, int v){
    Point result;
    result.x = p.x;        // x tetap
    result.y = v - p.y;    // y dibalik
    return result;
}

int main(){
    int u, v;
    cout << "Masukkan ukuran layar (u v): ";
    cin >> u >> v;

    // titik persegi panjang
    Point A = {5,0};
    Point B = {10,0};
    Point C = {10,15};
    Point D = {5,15};

    // titik garis
    Point P = {20,0};
    Point Q = {20,20};

    // transformasi
    A = transform(A,v);
    B = transform(B,v);
    C = transform(C,v);
    D = transform(D,v);
    P = transform(P,v);
    Q = transform(Q,v);

    cout << "\nKoordinat pada layar:\n";

    cout << "A'(" << A.x << "," << A.y << ")\n";
    cout << "B'(" << B.x << "," << B.y << ")\n";
    cout << "C'(" << C.x << "," << C.y << ")\n";
    cout << "D'(" << D.x << "," << D.y << ")\n";

    cout << "P'(" << P.x << "," << P.y << ")\n";
    cout << "Q'(" << Q.x << "," << Q.y << ")\n";

    return 0;
}