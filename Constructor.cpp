#include <iostream>
using namespace std;
class Rectangle{
    public:
    int l,w;
    Rectangle(){
        l=45;
        w=50;
    }
    Rectangle(int a,int b){
        l=a;
        w=b;
    }
    Rectangle(Rectangle&r){
        l=r.l;
        w=r.w;
    }
};

int main() {
    Rectangle r1;
    cout<<r1.l<<" "<<r1.w<<endl;
    Rectangle r2(5,10);
    cout<<r2.l<<" "<<r2.w<<endl;
    Rectangle r3;
    r3=r2;
    
    cout<<r3.l<<" "<<r3.w<<endl;
    
    return 0;
}