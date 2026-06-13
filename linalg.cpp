#include<iostream>
#include<vector>

using namespace std;

class Vector{
  int d; 
  vector<double> data;
public:
  Vector(int dimensions)
    : d(dimensions),
      data(vector<double>(d))
  {}
  int dimensions() const { return d;}

  double get(int column) const{ return data[column];}

  void set(int val, int column){
    if(column >=0 && column < d){
    data[column] = val;
    } else {
      cout << "invalid entry"<< endl;
    }
  }
};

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

  int rows()const {
    return r;
  }

  int columns()const {
    return c;
  }
  
  void set(int row, int col, double value){
    data[row][col] = value;
  }
  
  double get(int row, int col)const {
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

  void multiply_col(int col, double scalar){
    for(int i = 0; i < r; i++){
      data[i][col] = scalar*data[i][col];
    }
  }

  void add_rows(int target,int source,double scalar){
    for(int i=0; i<c; i++){
      data[target][i] += scalar*data[source][i];
    }
  }

  void eliminate_below(int pivot_row, int pivot_col){
    for(int i = pivot_row + 1; i<r; i++){
      add_rows(i, pivot_row, -data[i][pivot_col]/data[pivot_row][pivot_col]);
    }
  }

  void eliminate_above(int pivot_row, int pivot_col){
    for(int i = pivot_row -1; i>=0; i--){
      add_rows(i, pivot_row, -data[i][pivot_col]/data[pivot_row][pivot_col]);
    }
  }
  
  int find_pivot_row(int start_row, int col){
    for(int i = start_row; i<r; i++){
      if(data[i][col] != 0) return i;
    }
    return -1;
  }

  int find_pivot_col(int row, int start_col){
    for(int i = start_col; i<c; i++){
      if(data[row][i] != 0) return i;
    }
    return -1;
  }

  int REF(){
    int pivot_col=0;
    int pivot_row=0;
    int rank = 0;
    while(pivot_row < r && pivot_col < c){
      int found_row = find_pivot_row(pivot_row, pivot_col);

      if(found_row == -1){
	pivot_col++;
	continue;
      }
      rank++;
      if(found_row != pivot_row){
      swap_rows(pivot_row, found_row);
      }
      
      eliminate_below(pivot_row, pivot_col);

      pivot_row++;
      pivot_col++;
    }
    return rank;
  }

  int RREF(){
    int pivot_row = 0;
    int pivot_col = 0;
    int rank = 0;
    while(pivot_row< r && pivot_col < c){
      int found_row = find_pivot_row(pivot_row, pivot_col);

      if(found_row == -1){ pivot_col++;
	continue;
      }
      rank++;
      if(found_row != pivot_row){
	swap_rows(pivot_row, found_row);
      }
      multiply_row(pivot_row, 1.0/ data[pivot_row][pivot_col]);
      eliminate_below(pivot_row, pivot_col);
      pivot_row++;
      pivot_col++;
  }
    for(int i = rank - 1; i>=0; i--){
      
      int pivot = find_pivot_col(i,0);
      if(pivot != -1){
	eliminate_above(i,pivot);
      }
    }
    return rank;
  }
  
};

  Vector Vector_transformation(const Matrix& A, const Vector& x){
    if(A.columns() != x.dimensions()){
      cout<<"Invalid entries"<<endl;
      return Vector(0);
    }
    Vector B(A.rows());
    
    for(int i = 0; i < A.rows(); i++){
      double dot_product = 0.0;
      for(int j = 0; j < A.columns(); j++){
	dot_product += A.get(i,j) * x.get(j);
	}
      B.set(dot_product, i);
    }
    return B;
  }
 
  
int main(){


    Matrix A(3,3);

    A.input();

    cout << "\nOriginal:\n";
    A.print();

    int rank = A.RREF();

    cout << "\nRREF:\n";
    A.print();

    cout << "\nRank = "
         << rank
         << endl;
    return 0;

}
