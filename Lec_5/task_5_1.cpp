#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

#define NUM_TISSUES 68
#define NUM_GENES 19594

using namespace std;

void LoadExpressionFile(string file_name, vector<string>& tissue_name, vector<string>& gene_name, vector<vector<double>>& expression_matrix){

    ifstream ifs("gene_expression.txt");
    if(!ifs){
        cerr << "Can't open expression file:" << file_name << endl;
        exit(1);
    }
    string tmp;
    ifs >> tmp;

    for(int i=0; i < NUM_TISSUES; i++){
        ifs >> tissue_name[i];
    }

    for(int i=0; i < NUM_GENES; i++){
        ifs >> gene_name[i];
        for(int j=0; j < NUM_TISSUES; j++){
            ifs >> expression_matrix[i][j];
        }
    }
    ifs.close();
}

struct Gene{
    string name;
    double average;
    double dispersion;
    double score;

    bool operator<(const Gene& other) const {
            return average > other.average;
    }
};

int main(void) {
    vector<string> tissue_name(NUM_TISSUES, "");
    vector<string> gene_name(NUM_GENES, "");
    vector<vector<double>> expression_matrix(NUM_GENES, vector<double>(NUM_TISSUES, 0.0));

    LoadExpressionFile("gene_expression.txt", tissue_name, gene_name, expression_matrix);
    
    vector<Gene> gene_list(NUM_GENES);
    vector<double> ave_expression(NUM_GENES,0.0);
    for(int i=0; i < NUM_GENES; i++){
        for(int j=0; j < NUM_TISSUES; j++){
            ave_expression[i] += expression_matrix[i][j] / NUM_TISSUES;
        }
        gene_list[i].name = gene_name[i];
        gene_list[i].average = ave_expression[i];
    }
    
    sort(gene_list.begin(), gene_list.end());
    cout << "平均発現量の高い上位5つの遺伝子名を表示します。" << endl;
    for(int i=0; i<5; i++){
        cout << i+1 << ":" << gene_list[i].name << endl;
    }

    for(int i=0; i < NUM_GENES; i++){
        for(int j=0; j < NUM_TISSUES; j++){
            double diff = expression_matrix[i][j] - ave_expression[i];
            gene_list[i].dispersion += (diff*diff)/NUM_TISSUES;
        }
    }
    double epsilon = 0.01;
    for(int i=0; i < NUM_GENES; i++){
        gene_list[i].score = (ave_expression[i]/ sqrt(gene_list[i].dispersion) + epsilon);
    }
    sort(gene_list.begin(), gene_list.end(), [](const Gene& a, const Gene& b) {
    return a.score > b.score; 
    });
    cout << "スコアの高い上位5つの遺伝子名を表示します。" << endl;
    for(int i=0; i<5; i++){
        cout << i+1 << ":" << gene_list[i].name << endl;
    }
    return 0;
}