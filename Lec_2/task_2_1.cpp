#include <iostream>
using namespace std;

class Matrix{
public:
  double a,b,c,d;
  Matrix(){}
  Matrix(double x, double y, double z, double w) {
    a = x;
    b = y;
    c = z;
    d = w;
  }
  Matrix operator + (const Matrix &q) const{
    Matrix m;
    m.a = a + q.a;
    m.b = b + q.b;
    m.c = c + q.c;
    m.d = d + q.d;
    return(m);
  }
  Matrix operator * (const Matrix &q) const{
    Matrix m;
    m.a = a * q.a + b * q.c;
    m.b = a * q.b + b * q.d;
    m.c = c * q.a + d * q.c;
    m.d = c * q.b + d * q.d;
    return(m);
  }
  bool operator == (const Matrix &q) const{
    return 
    a == q.a && 
    b == q.b && 
    c == q.c && 
    d == q.d;
  }
};

int main(void){
    const Matrix p(3.23, 1.24, 5.13, 1.34);
    const Matrix q(2.22, 4.21, 3.75,2.18);
    Matrix r = p + q;
    Matrix s = p * q;
    if(p == q){
        cout << "Matrix p and q are identical." << endl;
    }else{
        cout << "Matrix p and q are NOT identical." << endl;
    }
}