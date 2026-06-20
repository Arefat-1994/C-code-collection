#include <iostream>
using namespace std;
class Calculate{
    public:
    void Add(int x,int y){
    int sum=x+y;
        cout <<sum<<endl;
    } 
    void Add(int x,int y,int z){
      int sum=x+y+z;
        
cout <<sum<<endl;
    }
};
    


int main() {
    Calculate c;
    c.Add(25,30);
    c.Add(15,10,5);
    return 0;
}