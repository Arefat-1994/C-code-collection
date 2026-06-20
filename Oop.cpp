#include <iostream>
using namespace std;
class Students {
    public:
    string name;
    int age;

};
int main(){
    Students st1;
    Students st2;
    st1.name="Arefat";
    st1.age=24;
    st2.name="Zeyne";
    st2.age=74;
    cout<<"Name"<<" "<<st1.name<<" "<<"Age:"<<st1.age<<endl;
    cout<<"Father Name"<<" "<<st2.name<<" "<<"Age:"<<st2.age<<endl;
    
    return 0;
}
    
