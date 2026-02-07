#include <iostream>
#include <vector>
#include <list>
#include <forward_list>
#include <stdexcept>

using namespace std;

template <class T1, class T2>
auto findInContainer(T1& container, T2 value){
    
 

    for(auto it = container.begin(); it != container.end(); it++){

        if(*it == value){
            return it;
        }
  
    }
    throw runtime_error("couldnt find value!");
    

}

int main(){
    vector<int> vec; 
    vec.push_back(1);
    vec.push_back(2);
    
    list<double> li;
    li.push_back(31.31);
    li.push_back(13.4);
    li.push_back(11.3);

    forward_list<char> fl;
    fl.push_front('a');
    fl.push_front('e'); 
    try{

        cout <<  *findInContainer(vec,2)<< endl;
        cout <<  *findInContainer(li,13.4)<<endl;
        cout <<  *findInContainer(fl,'b')<<endl;

    }
    catch(runtime_error& e){
        cout << "we catched error! type of: " << e.what() << endl;
    }
    

    return 0;
}
