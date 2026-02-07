#include "5-quiz.h"
namespace{
    bool checkGPA(double gpa_check){
        if(gpa_check > 4.00 || gpa_check < 0.00){
            return false;
        }
        return true;
    }

}
namespace GTUSpace{
class Student : public Person{
    private:
        double GPA;
        string major;
    public:
        Student(string name, double GPA, string major) : Person(name), GPA(GPA), major(major){}
        double getGPA()const{return GPA;}
        void setGPA(double GPA){this->GPA = GPA;}
        string getMajor()const{return major;}
        void setMajor(string major){this->major = major;}
};
}
