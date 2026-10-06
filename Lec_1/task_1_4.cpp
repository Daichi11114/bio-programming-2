#include <iostream>
using namespace std;

class Matrix{
public:
  double a,b,c,d;
  void set(double x, double y, double z, double w) {
    a = x;
    b = y;
    c = z;
    d = w;
  };
  Matrix add(Matrix &q) {
    Matrix m;
    m.a = a + q.a;
    m.b = b + q.b;
    m.c = c + q.c;
    m.d = d + q.d;
    return(m);
  }
  Matrix mult(Matrix &q){
    Matrix m;
    m.a = a * q.a + b * q.c;
    m.b = a * q.b + b * q.d;
    m.c = c * q.a + d * q.c;
    m.d = c * q.b + d * q.d;
    return(m);
  }
  double trace(void){
    return a + d;
  }
  Matrix inverse(void){
    Matrix m;
    double determiant;
    determiant = a*d - b*c;
    if(determiant == 0){
        cout << "Can't define inverse for this matrix." << endl;
        exit(1);
    }else{
        m.a = d / determiant;
        m.b = -b / determiant;
        m.c = -c / determiant;
        m.d = a / determiant;
        return(m);
    }
  }
};

int main(void){
    Matrix p;
    p.set(1.0, 2.0, 3.0, 4.0);

    cout << "行列pを表示します" << endl;
    cout << p.a << " " << p.b << endl;
    cout << p.c << " " << p.d << endl;

    cout << "行列pのトレースを表示します" << endl;
    cout << p.trace() << endl;

    Matrix inv = p.inverse();

    cout << "逆行列を表示します" << endl;
    cout << inv.a << " " << inv.b << endl;
    cout << inv.c << " " << inv.d << endl;

    Matrix id = p.mult(inv);
    cout << "行列p＊逆行列pの結果を表示します" << endl;
    cout << id.a << " " << id.b << endl;
    cout << id.c << " " << id.d << endl;

    return 0;
}