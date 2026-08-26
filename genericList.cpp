#include<bits/stdc++.h>
using namespace std;

class Object{
    public:
    virtual void print()=0;
    virtual ~Object() {}
};

class Integer:public Object{
    int v;
    public:
    Integer(int value){
        v=value;
    }
    void print() override {
        cout<<v<<" ";
    }
};

class String:public Object{
    string s;
    public:
    String(string value){
        s=value;
    }
    void print() override {
        cout<<s<<" ";
    }
};

class Node{
    public:
    Object* data;
    Node* next;
    Node(Object* o){
        data=o;
        next=nullptr;
    }
};

class List{
    Node* head;
    public:
    List(){
        head=nullptr;
    }
    void add(Object* o){
        Node* n=new Node(o);
        if(head==nullptr)head=n;
        else{
            Node* temp=head;
            while(temp->next!=nullptr)temp=temp->next;
            temp->next=n;
        }
    }
    void print(){
        Node* temp=head;
        while(temp!=nullptr){
            temp->data->print();
            temp=temp->next;
        }
    }
};

int main(){
    List l;
    l.add(new Integer(10));
    l.add(new String("Aditya"));
    l.add(new Integer(15));
    l.print();

}

