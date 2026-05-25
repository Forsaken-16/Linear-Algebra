#include<iostream>
#include<vector>

using namespace std;

class Matrix{
  int r;
  int c;
  vector<vector<double>> data;
public:
  Matrix(int rows, int columns)
    : r(rows), c(columns),
    data(r, vector<double>(c))
    {}

  void input(){
    cout<< "Enter matrix elements:"<<endl;
    for(int i = 0; i <r; i++){
      for(int j = 0; j < c; j++){
      cout<< "element["<<i<<"]["<<j<<"]: ";
      cin >> data[i][j];
      }
    }
  }
  void print(){
    cout << "\n Matrix:\n";
    for(int i = 0; i< r; i++){

      for(int j = 0; j<c; j++){
	cout<< data [i][j]<< " ";
      }
      cout<< endl;
    }
  }

  void set(int row, int col, double value){
    data[row][col] = value;
      }
  double get(int row, int col){
    return data[row][col];
  }


  void swap_rows(int r1, int r2){
    swap(data[r1], data[r2]);
  }

  void multiply_row(int row, double scalar){
    for(int i = 0; i < c;i++){
      data[row][i] = scalar*data[row][i];
    }
  }

  void add_rows(int target,int source,double scalar){
    for(int i=0; i<c; i++){
      data[target][i] += scalar*data[source][i];
    }
  }
  

  
};

int main(){
  cout<<"hello";
}
