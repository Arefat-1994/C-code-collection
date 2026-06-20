#include <iostream>
using namespace std;
Class Students {
    public:
    String name;
    int age;

};
int main(){
    Students st1;
    Students st2;
    st1.name="Arefat";
    st1.age=24;
    st2.name="Zeyne";
    st1.age=74;
    cout<<st1.name<<" "<<st1.age<<endl;
    
    cout<<st2.name<<" "<<st2.age;
    return 0;
}
    
