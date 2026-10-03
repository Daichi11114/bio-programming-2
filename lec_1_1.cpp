#include <iostream>
#include <string>
using namespace std;

int main(void){
    cout << ">";
    string s;
    getline(cin, s);
    cout << "You typed " << s << endl;

    cout << ">";
    int a; double b;
    cin >> a >> b;
    cout << "Input values are " << a << "," << b << endl;
}