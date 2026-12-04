#include <iostream>
#include <fstream>
#include <string>
#include <Eigen/Dense>

//template <typename Matrix, typename Vector>
int main(){
    bool FileNotFound = 1;
    std::ifstream file;
    while(FileNotFound){
        std::cout<<"Input file format(\".txt\", \".csv\", \"CommandLine\"): " << "\n";
        std::string format;
        std::cin>> format;
        std::string filename;
        if (format == ".txt"||format=="csv"){
            std::cout<<"Input file name (ex. \"MyMatrix.csv\", \"matrix.txt\"): ";
            std::cin >> filename;
        }
        std::ifstream file(filename);

        if (!file.is_open()) {
            std::cerr << "File name not recognised"<<"\n";}
            if 
    }
    
    //solver
    //chosen eig

    
    //char EntryDelim;
    //std::cout<<"Choose matrix entry deliminator \",\",\" \": ";
    //std::cin<<EntryDelim;
    //char ComplexDelim;
    //std::cout<<"Choose Complex number deliminator \",\",\" \": ";
    //std::cin<<ComplexDelim;

    char MatrixDelim;
    std::cout<<"Choose matrix row deliminator \"\"],\")\": ";
    std::cin>>MatrixDelim;

    Eigen::MatrixXd A;
    std::string line;
    int IsEntry = 0;
    int RowNum = 0;
    int ColNum = 0;
    std::string MatrixEntryS;
    double MatrixEntryD;
    while (std::getline(file, line, MatrixDelim)){
        for(char c: line){
            //if(std::isspace(c)){}
            if(std::isdigit(c)){
                MatrixEntryS +=c;
            }
            else if(c == '-'){
                MatrixEntryS +=c;
            }
            else{
                MatrixEntryD = std::stod(MatrixEntryS);
                A(RowNum, ColNum) = MatrixEntryD;
                MatrixEntryS = "";
                ColNum++;
            }
            
            //isentry++
        }
        RowNum++;
    }
}