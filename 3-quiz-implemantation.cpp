#include "computer.h"
using namespace std;

int Computer::total_mem_so_far = 0;
int Computer::total_cores_so_far = 0;
Computer::Computer(){
    total_mem_so_far += getMemory();
    total_cores_so_far += getCoresCPU1() + getCoresCPU2();
}
Computer::Computer(const Computer&o){
    if(this != o){
        mem = o.mem;
        cpu1 = o.cpu1;
        cpu2 = o.cpu2;
    }
    
}
Computer& Computer::operator=(const Computer&o){
    if(this != o){
        mem = o.mem;
        cpu1 = o.cpu1;
        cpu2 = o.cpu2;        
    }
    return *this;

}
int Computer::getTotalMemSoFar(){
    
    return total_mem_so_far;
}
int Computer::getTotalCoresSoFar(){
    return total_cores_so_far;
}

