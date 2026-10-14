#include <iostream>
#include <vector>
#include <string>
using namespace std;

double CalcGCContent(const string &seq){
    int gc_count = 0;
    for(int i=0; i < seq.size(); i++){
        if(seq[i] == 'G'||seq[i] == 'C')
        gc_count++;
    }
    double content_rate = gc_count * 100/ seq.size();
    return content_rate;
}

int main(void){
    vector<string> sequences = {
        "ATGCGAT",
        "GCGCGCGC",
        "ATATATAC",
        "CCCGGGTT",
        "TTAACCGA"
    };

    vector<string> high_gc_sequences; 
    
    for(int i=0; i < sequences.size(); i++){
        if(CalcGCContent(sequences[i]) >= 50){
            high_gc_sequences.push_back(sequences[i]);
        }
    }

    cout << "GC含量が50%以上の配列：" << endl;
    for(int i = 0; i < high_gc_sequences.size();i++){
        cout << high_gc_sequences[i] << endl;
    }
    return 0;
}