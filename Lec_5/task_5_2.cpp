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
    string tissue;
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
    vector<double> max_expression(NUM_GENES,-1.0);
    vector<double> tau(NUM_GENES,0.0);
    vector<int> tau_count(NUM_TISSUES, 0);
    int max_tau_count = 0;
    int max_tau_idx = -1;
    int max_tissue_idx = -1;
    for(int i=0; i < NUM_GENES; i++){
        for(int j=0; j < NUM_TISSUES; j++){
            if(expression_matrix[i][j] > max_expression[i]){
                max_expression[i] = expression_matrix[i][j];
                max_tissue_idx = j;
            }
        }
        for(int j=0; j < NUM_TISSUES; j++){
           tau[i] += (1 - (expression_matrix[i][j] / max_expression[i]));
        }
        tau[i] = tau[i] / (NUM_TISSUES - 1);

        if(tau[i] >= 0.85 && max_tissue_idx != -1){
            tau_count[max_tissue_idx]++;
        }
    }
    for(int j=0; j < NUM_TISSUES; j++){
        if(tau_count[j] > max_tau_count){
                max_tau_count = tau_count[j];
                max_tau_idx = j;
        }
    }
    cout << "各組織の特異的発現遺伝子数は以下の通りです。" << endl;
    for(int j=0; j < NUM_TISSUES; j++){
        cout  << tissue_name[j] << ":" <<tau_count[j] <<  endl;
    }
    cout << "最も組織特異的発現遺伝子数が多いのは" << tissue_name[max_tau_idx] << "です。" << endl;
    cout << "TPM1000以上でτが0.95以上の遺伝子は以下の通りです。" << endl;
     for(int i=0; i < NUM_GENES; i++){
        if(tau[i] >= 0.95 && expression_matrix[i][max_tau_idx] >= 1000){
            cout <<  gene_name[i] << endl;
        }
    }
  
    return 0;
}