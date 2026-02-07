#include <iostream>
#include <string>

using namespace std;

class StudentList{
    private:
        struct Student{
            string name;
            int grade;
        };
        Student* students;
        size_t sz;
        size_t capacity;

    public:
        StudentList(size_t initial_capacity) : capacity(initial_capacity){
            students = new Student[capacity];
        }
        ~StudentList(){
            delete[] students;
        }
        StudentList(const StudentList& other){
            sz = other.sz;
            capacity = other.capacity;
            students = new Student[capacity];
            for(int i = 0; i < sz; i++){
                students[i].name = other.students[i].name;
                students[i].grade = other.students[i].grade;
            }

        }
        StudentList(StudentList&& other) noexcept{
            sz = other.sz;
            capacity = other.capacity;
            students = other.students;
            other.students = nullptr;
            other.sz = 0;
            other.capacity = 0;
        }
        StudentList& operator=(const StudentList& other){
            if(this != &other){
                sz = other.sz;
                capacity = other.capacity;
                delete[] students;
                students = new Student[capacity];
                for(int i = 0; i < sz; i++){
                    students[i].name = other.students[i].name;
                    students[i].grade = other.students[i].grade;
                }
                
            }
            return *this;
        }
        StudentList& operator=(StudentList&& other){
            if(this != &other){
                sz = other.sz;
                capacity = other.capacity;
                delete[] students;
                students  = other.students;
                other.students = nullptr;
                other.sz = 0;
                other.capacity = 0;
            }

            return *this;
        }
        class Iterator{
            private:
                Student* ptr;
                
                
            public:
                Iterator(Student* p) : ptr(p) {
                    
                }
                Student& operator*(){
                    return *ptr;
                }
                Iterator operator++(int){//post increment 
                    Iterator temp = *this;
                    
                    ptr++;
                    return temp;

                }
                Iterator& operator++(){//pre-increment
                    ptr++;
                    return *this;
                }
                bool operator==(const Iterator& other){
                    return ptr == other.ptr;
                }
                bool operator!=(const Iterator& other){
                    return ptr != other.ptr;
                }
                


        };
        Iterator begin()const{
            return Iterator(students);
        }
        Iterator end()const{
            return Iterator(students + sz);
        }
        void addStudent(const  string& name, int grade){
            if(sz >= capacity){
                capacity *= 2;
                Student* new_student = new Student[capacity];
                for(size_t i = 0; i < sz; i++){
                    new_student[i] = students[i];
                }
                
                delete[] students;
                students = new_student;
            }
            students[sz].name = name;
            students[sz].grade = grade;
            sz++;
            
           

        }




};

int main(){
    StudentList sl(3);
    sl.addStudent("alice", 40);
    sl.addStudent("bob", 12);
    sl.addStudent("carl", 62);
    string h_name;
    int highest = 0;
    for(auto it = sl.begin() ; it !=sl.end(); ++it){
        if((*it).grade > highest ){
            highest = (*it).grade;
            h_name = (*it).name;
        }
        cout << (*it).name << "," << (*it).grade << endl;
    }
    cout << "highest person name and grade: " << h_name << "," << highest << endl;
    


    return 0;
}