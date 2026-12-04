#include <iostream>
#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>

//template <typename Matrix, typename Vector>
int main(){
    bool FileNotFound = 1;
    std::ifstream file;
    while(FileNotFound){
        std::cout<<"Input file format(\".txt\", \".csv\", \"CommandLine\"): " << "\n";
        std::string format;
        std::cin>> format;
        std::string filename;
        
        if (format == ".txt"||format==".csv"){
            std::cout<<"Input file name (ex. \"MyMatrix.csv\", \"matrix.txt\"): ";
            std::cin >> filename;}
        std::ifstream candidate(filename);
        if (!candidate.is_open()) {
            std::cerr << "File name not recognised"<<"\n";}
        else{
            std::cout<<"File recognised"<<"\n";
            file = std::move(candidate);
            FileNotFound = 0;}
    }
    
    //solver
    //chosen eig

    //char ComplexDelim;
    //std::cout<<"Choose Complex number deliminator \",\",\" \": ";
    //std::cin<<ComplexDelim;

    char MatrixDelim;
    std::cout<<"Choose matrix row deliminator \"\"],\")\": ";
    std::cin>>MatrixDelim;

    char DecimalDelim;
    std::cout<<"Choose decimal deliminator \".\",\",\": ";
    std::cin>>DecimalDelim;

    Eigen::MatrixXd A;
    std::string line;
    int IsEntry = 0;
    int RowNum = 0;
    int ColNum = 0;
    int size;
    std::string MatrixEntry;
    std::vector<double> row;
    
    while (std::getline(file, line)){
        for(char c: line){
            std::cout<< c;
            if(std::isdigit(c)|| c == DecimalDelim ||c == '-'){
                MatrixEntry +=c;
            }
            else{
                if (!MatrixEntry.empty()){
                    row.push_back(std::stod(MatrixEntry));
                    MatrixEntry.clear();
                }
                ColNum++;
                }       
            }
        if (!MatrixEntry.empty()){
            row.push_back(std::stod(MatrixEntry));
            MatrixEntry.clear();
                }

        if (RowNum == 0){
            size = row.size();
            A.resize(size, size);
            std::cout << "Matrix resized as"<<size<<"\n";
        }
        for (int i = 0; i<size; i++){
            A(RowNum,i) = row[i];
        }
        row.clear();
        RowNum++;
    }
    std::cout<<"The read matrix is: "<<"\n"<< A;
    char CorrectMatrix = 'n';
    

    while(CorrectMatrix == 'n'){
        std::cout<<"Is this correct? (y,n): ";
        std::cin>>CorrectMatrix;
        if (CorrectMatrix == 'n'){//run inputc++
            break;
        }
        else if (CorrectMatrix == 'y'){
            break;
        }
    }
    
}