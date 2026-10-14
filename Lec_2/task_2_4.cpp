#include <iostream>
#include<fstream>
#include <vector>
#include <map>
using namespace std;

int main(void){
    ifstream ist("human_protein_interaction.txt");
    string line;
    map<string, int> name2matches;

    while(getline(ist,line)){
        int space_num = line.find(" ");
        string protein1 = line.substr(0, space_num);
        string protein2 = line.substr(space_num + 1);
        name2matches[protein1]++;
        name2matches[protein2]++;
    }
    string max_protein = " ";
    int max_matches = -1;
    for (map<string, int>::const_iterator it = name2matches.begin(); it != name2matches.end(); it++) {
        if(it->second > max_matches){
            max_matches = it->second;
            max_protein = it->first;
        }
    }
    cout << "Most interacting protein: " << max_protein << " (" << max_matches << " interactions)" << endl;
    return 0;
}