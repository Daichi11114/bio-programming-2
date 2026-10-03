#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(void){
    int num1, num2;
    cin >> num1 >> num2;
    cout << num1 + num2 << endl;

    ifstream ist("input.txt");
    if(!ist){
        cout << "Can't open this file." << endl;
        exit(1);
    }

    string word;
    ist >> word;

    ist.close();

    ofstream ost("output.txt");
    if(!ost){
        cout << "Can't load this file." << endl;
        exit(1);
    }
    ost << word << endl;

    ost.close();
}