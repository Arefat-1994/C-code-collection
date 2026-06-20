#include <iostream>
using namespace std;
class Parent1{
    public:
    
    Parent1(){
        cout<<"Parent:Munaja and Zeyne "<<endl;
    
    }
};

class Child1:Parent1{
    public:
    
    Child1(){
        cout<<"Child:Arefat and Amir"<<endl;
    
    }
};
class Grandchild:Child1{
    public:
    Grandchild(){
        cout<<"Grand child:Abubeker"<<endl;
    }
};

int main() {
    Parent1 p1;
    Child1 c1;
    Grandchild gc;
    return 0;
}