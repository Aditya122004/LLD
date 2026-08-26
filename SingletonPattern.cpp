#include<bits/stdc++.h>
using namespace std;
class Singleton{
    private:
        Singleton(){
            cout<<"Constructor"<<endl;
        }
        Singleton(const Singleton&)=delete;
        Singleton operator =(const Singleton&)=delete;
    public:
        static Singleton& getSingletonClass(){
            static Singleton instance;
            return instance;
        }
};
int main(){
    Singleton& s1=Singleton::getSingletonClass();
    Singleton& s2=Singleton::getSingletonClass();
    cout<<(&s1==&s2)<<endl;
}