#include <iostream>
#include <stdexcept>
using namespace std;

class Time{
    private:
        int hours, minutes;
    public:
        Time() : hours(0), minutes(0){}
        Time(int  h, int m){
            if(h < 0 || h > 24 ){
                throw runtime_error("entered invalid hours!");
            }
            if(m < 0 || m > 60){
                throw runtime_error("entered invalid minutes!");
            }
            minutes = m;
            hours   = h;
        }
        Time(int h){
            if(h < 0 || h > 24 ){
                throw runtime_error("entered invalid hours!");
            }

            hours = h;
            minutes = 0;
        }
        void printTime()const{
            if(hours <= 9 && hours >= 0){
                cout << "0";
            }
            cout << hours << ":";
            if(minutes <= 9 && minutes >= 0){
                cout << "0";
            }
            cout << minutes << endl;
        }
        ~Time(){}
        Time(const Time& other){
            hours = other.hours;
            minutes = other.minutes;
            
        }
        Time(Time&& other) noexcept{
            hours = other.hours;
            minutes = other.minutes;
            
            other.hours = 0;
            other.minutes = 0;
            
        }
        Time& operator=(const Time& other){
            if(this != &other){
                hours = other.hours;
                minutes = other.minutes; 
            }
            return *this;

        }
        Time& operator=(Time&& other){
            if(this != &other){
                hours = other.hours;
                minutes = other.minutes; 

                other.hours = 0;
                other.minutes = 0;
            }
            return *this;


        }

        bool isEarlier(const Time& rhs)const{
            if(hours < rhs.hours){
                return true;
            }
            else{
                if(hours == rhs.hours && minutes < rhs.minutes){
                    return true;
                }
                return false;
            }
        }
        bool isEqual(const Time& rhs)const{
            if(hours == rhs.hours && minutes == rhs.minutes){
                return true;
            }
            return false;
        }
        void addMinutes(int m){
            minutes += m;
            int temp_hour = minutes / 60;
            hours += temp_hour;
            minutes = minutes%60;
            if(hours >= 24 ){
                hours = hours % 24;
            }
        }
        void setHours(int h){
            if(h < 0 || h > 24 )
                throw runtime_error("invalid hours!");
            hours = h;
        }
        void setMinutes(int m){
            if(m < 0 || m > 60)
                throw runtime_error("invalid minutes!");  
            minutes = m;
        }
        int getHours()const{
            return hours;
        }
        int getMinutes()const{
            return minutes;
        }


        

};

int main(){
    Time t1(12,1);
    t1.printTime();
}