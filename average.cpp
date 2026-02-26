#include<iostream>

using namespace std ;
int main(int argc,char* argv[]){
    if(argc<=1){
    cout << "Please input numbers to find average.\n";
    }else{
        double sum = 0,n;
        for(int i = 0; i<argc ;i++){
            n = atoi(argv[i]);
            sum+=n;
        }
        cout << "---------------------------------\n";
        double arg = sum/(argc-1);
        cout << "Average of " << argc-1 << " numbers = " << arg << "\n";
        cout << "---------------------------------";
}
return 0;
}
