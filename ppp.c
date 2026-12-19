#include <stdio.h>
#include <math.h>

#define N 10
#define F 2
#define col 3
#define max_nodes 7

int split_f[max_nodes];
double split_th[max_nodes];
int left_th[max_nodes];
int right_th[max_nodes];

double sse(const double data[][col], int n){
    if (n ==0) return .0;
    double sum=.0;
    for (int i =0 ; i<n ; i++){
        sum+=data[i][2];
    }
    double mean = sum/ n;

    double sse = .0;
    for (int i =0; i<n; i++){
        double diff = data[i][2]-mean;
        sse+= diff*diff;
    }
    return sse;
}

int do_left(const double data[][col], int n, int f, double th, double result[][col]){
    int th_count = 0;
    for (int i= 0; i<n; i++){
        if (data[i][f]<=th){
            for (int j=0; j <col; j++){
                result[th_count][col]= data[i][f];
            }
            th_count ++;
        } 
    }
    return th_count;
}


int do_right(const double data[][col], int n, int f, double th, double result[][col]){
    int th_count = 0;
    for (int i= 0; i<n; i++){
        if (data[i][f]>th){
            for (int j=0; j <col; j++){
                result[th_count][col]= data[i][f];
            }
            th_count ++;
        } 
    }
    return th_count;
}

double pr_sse(const double data[][col], int n, int f, double th){
    int th_count_lf = do_left(data,N, F, th, data_left);
    int th_count_rg = do_right(data,N, F, th, data_right);

    if (th_count_lf == 0 || th_count_rg ==0){
        return .0;
    }

    double before = sse(data,n);
    double after = sse(data,n);

    return before - after;


}

double find_th(const double  data[][col], int n, int f, double th){
    if (n ==0) return .0;
    double sum=.0;
    for (int i =0 ; i<n ; i++){
        sum+=data[i][f];
    }
    double mean = sum/ n;

    return mean;
}


int main(){


}