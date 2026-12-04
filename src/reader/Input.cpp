#include <iostream>
#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>

template <typename Matrix>
class Input{
    public:
    Matrix inputer();
};

std::vector<std::complex<double>> linereader(std::string line, char DecimalDelim){
    std::vector<std::complex<double>> row;
    std::string MatrixEntry;
    double imag = 0;
    double real;
    for(char c: line){
        
        if(std::isdigit(c)|| c == DecimalDelim || c == '-' || c == '+'){
            MatrixEntry +=c;
        }

        else{
            if (!MatrixEntry.empty()){
                std::size_t pos = 0;
                real = std::stod(MatrixEntry, &pos);
                if (pos< MatrixEntry.size()){
                    imag = std::stod(MatrixEntry.substr(pos));
                }
                
                row.push_back({real,imag});
                MatrixEntry.clear();
            }
            }
        
        }
    row.push_back({real,imag});
    return row;
    }

template <typename Matrix>
Matrix Input<Matrix>::inputer(){
    bool FileNotFound = 1;
    std::ifstream file;
    while(FileNotFound){
        std::cout<<"Input file format(\".txt\", \".csv\", CommandLine(\"CL\")): " << "\n";
        std::string format;
        std::cin>> format;
        std::string filename;
        
        if (format == ".txt"||format==".csv"){
            std::cout<<"Input file name (ex. \"MyMatrix.csv\", \"matrix.txt\"): ";
            std::cin >> filename;
            std::ifstream candidate(filename);
            if (!candidate.is_open()) {
                std::cerr << "File name not recognised"<<"\n";}
            else{
                std::cout<<"File recognised"<<"\n";
                file = std::move(candidate);
                FileNotFound = 0;}
        }
        else if (format == 'CL'){
            FileNotFound = 0;
        }
    }
    
    

    char DecimalDelim;
    std::cout<<"Choose decimal deliminator \".\",\",\": ";
    std::cin>>DecimalDelim;

    if(format == 'CL'){
        char MatrixDelim;
        std::cout<<"Choose matrix row deliminator \"\"],\")\": ";
        std::cin>>MatrixDelim;
    }

    std::vector<std::complex<double>> row;
    std::string line;
    int RowNum = 0;
    int size;
    Matrix A;
    while (std::getline(file, line)){
        row = linereader(line,DecimalDelim);
        if (RowNum == 0){
            size = row.size();
            A.resize(size, size);
            std::cout << "Matrix resized as"<<size<<"\n";
        }
        for (int i = 0; i<size; i++){
            std::cout<<row[i] << "  ";
            A(RowNum,i) = row[i];
        }
        std::cout<<"\n";
        RowNum++;
    }
    std::cout<<"The read matrix is: "<<"\n"<< A<<"\n";
    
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

    //solver
    //chosen eig

    return A;
}    

int main(){
    auto A = Input<Eigen::MatrixXcd>{}.inputer();
    return 0;
}