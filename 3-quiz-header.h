#ifndef COMPUTER_H
#define COMPUTER_H
#include <iostream>
#include "memory.h"
#include "cpu.h"

class Computer{
    private:
        static int total_mem_so_far;
        static int total_cores_so_far;
        memory mem;
        cpu cpu1;
        cpu cpu2;
    public:
        Computer();
        ~Computer(){}
        Computer(const Computer& o);
        Computer& operator=(const Computer& o);

        int getMemory(){return mem.getUsedMemory();  }
        float getCPU1(){return cpu1.getClockSpeed();}
        float getCPU2(){return cpu2.getClockSpeed();}
        int getCoresCPU1(){return cpu1.getCores();}
        int getCoresCPU2(){return cpu2.getCores();}
        
        void setMemory(int m){mem.setUsedMemory(m);}
        void setCPU1(float c){cpu1.setClockSpeed(c);}
        void setCPU2(float c){cpu2.setClockSpeed(c);}
        void setCoresCPU1(int c){cpu1.setCores(c);}
        void setCoresCPU2(int c){cpu2.setCoewa(c);}

        int getTotalMemSoFar();
        int getTotalCoresSoFar();
}






#endif