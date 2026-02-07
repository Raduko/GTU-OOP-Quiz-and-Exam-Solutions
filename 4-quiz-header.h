#ifndef MATRIX_2D
#define MATRIX_2D
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

class Error_Matrix : public exception{
    private:
        string msg;
    public:
        Error_Matrix(string m) : msg(m){}
        const char* what() const noexcept override{
            return msg.c_str();
        }
};
class Matrix2D{
    private:
        vector<vector<int>> v;
        int row, column;
    public:
        Matrix2D(int r, int c) : row(r), column(c){
            v.resize(row, vector<int>(column, 0));
        }
        ~Matrix2D(){}
        void setElement(int r, int c, int value){
            v[r][c] = value;

        }
        int getElement(int r, int c){
            return v[r][c];
        }
        Matrix2D operator+(const Matrix2D& o){
         


            
                if(row != o.row || column != o.column){
                    throw Error_Matrix("error! row or columns are different!");
                    return;
                }
                Matrix2D new_matrix(row,column);
                
                    for(int i = 0; i < row; i++){
                        for(int j = 0; j < column; j++){
                            new_matrix.setElement(i,j,(v[i][j] + o.v[i][j]));  
                        }
                    }
         
            return new_matrix;
            

        }
        Matrix2D operator-(){
            Matrix2D new_matrix(row,column);
            for(int i = 0; i < row; i++){
                for(int j =0; j < column; j++){
                    new_matrix[i][j] = -new_matrix[i][j];
                }
            }
            return new_matrix;
            
        }
        bool operator==(const Matrix2D& o){
            if(row != o.row || column != o.column){
                   
                    return false;
            }
                    for(int i = 0; i < row; i++){
                        for(int j = 0; j < column; j++){
                            if(v[i][j] != o.v[i][j]){
                                return false;
                            }  
                        }
                    }
            return true;
        

        }
         friend ostream& operator<<(ostream& os, const Matrix2D& matrix ){
                    for(int i = 0; i < matrix.row; i++){
                        for(int j = 0; j < matrix.column; j++){
                            os << matrix.v[i][j];
                        }
                    }

            return os;
         }


};
#endif
