    #ifndef MONEY_H
    #define MONEY_H
    #include <iostream>

    using namespace std;

    class Money{

        private:
            int dollars, cents;
        public:
            Money() : dollars(0), cents(0){}
            Money(int d) : dollars(d), cents(0){}
            Money(int d, int c) : dollars(d), cents(c){}
            Money(const Money& other){
                if(this != &other){
                    dollars = other.dollars;
                    cents = other.cents;
                }
                ;
            }
            Money(Money&& other){
                if(this != &other){
                    dollars = other.dollars;
                    cents = other.cents;
                    other.dollars = 0;
                    other.cents = 0;
                }
                
            }
            Money& operator=(const Money& rhs){
                if(this != &rhs){
                    dollars = rhs.dollars;
                    cents = rhs.cents;
                }
                return *this;
            }
            Money& operator=(Money&& rhs){
                if(this != &rhs){
                    dollars = rhs.dollars;
                    cents = rhs.cents;
                    rhs.dollars = 0;
                    rhs.cents = 0;
                }
                return *this;
            }

            ~Money(){}
            friend ostream& operator<<(ostream& os, const Money& m){
                os << m.dollars << ".";
                if(m.cents > 0 && m.cents < 10){
                    os << "0";
                }
                os << m.cents;
                return os;
            }
            Money operator+(const Money& rhs){
                int totalCents = (dollars * 100 + cents) + (rhs.dollars * 100 + rhs.cents);
                return Money(totalCents / 100, totalCents % 100);
            }
            double operator+(double other){
                double temp = 0.0;
                temp = dollars;
                temp += cents / 100.00;
                return temp;
            }
            friend double operator+(int a, const Money& m){
                double temp = 0.0;
                temp = (a + m.dollars) * 100 + m.cents;
                temp = temp / 100.00;
                return temp;
            
            }
            Money operator++(int){ // post increment m1++ 
                Money temp;
                temp.dollars = dollars;
                temp.cents = cents;
                dollars++;

                return temp;
            }
            Money& operator++(){ //pre increment ++m1
                dollars++;
                return *this;
            }
            
    };

    #endif