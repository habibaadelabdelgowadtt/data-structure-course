// this is the basic implementation of the stack using array with having the basic operations implemented
#include <iostream>
#include<vector>
using namespace std;



/*
Lab 1 — Linked List Stack
Implement the same operations using Nodes.

Requirements:

Push at head.
Pop from head.
Implement destructor.
Implement clear.
Prevent unsafe shallow copying.

*/
class node{
public:
//we will make this ones public to can access them from the linkedlist stack class
int data;
node* prev;

public:
node(int d){
data=d;
prev=nullptr;
}

};

class stacklinked{
node* head;

public:
stacklinked(){
head=nullptr;
}


//Push at head.
void push(int d){
node* temp=new node(d);
temp->prev=head;
head=temp;
}


//Pop from head.
int pop(){
if(!head)//that meaning it is empty
throw "the stack is empty \n";
node* temp=head;
int data=temp->data;
head=head->prev;
delete temp;
return data;
}

//to display the stack content
void display() {
    node* current = head;

    while (current != nullptr) {
        cout << current->data << " ";
        current = current->prev;
    }

    cout << endl;
}

//Implement destructor.
~stacklinked(){
//we need to traverse over the head to get all the nodes and delete them
clear();
}


//Implement clear.
void clear(){
while(head){
pop();
}

}



//Prevent unsafe shallow copying.

stacklinked(const stacklinked& other) {
//the current this object is the s1 the one we want to copy the things on it
//and the other is the object we want to take the data from it
//s1=s2
    head = nullptr;

    vector<int> v;

    node* current = other.head;

    while (current != nullptr) {
        v.push_back(current->data);
        current = current->prev;
    }

    //but this will get the stack values but not in the stack normal behavior so we will need to making traverse


    for (int i = v.size() - 1; i >= 0; i--) {
        push(v[i]);//this will creating its new own nodes which will make it deep copy
    }
}

};



int main() {

    // 1. Test push
    stacklinked s1;

    s1.push(10);
    s1.push(20);
    s1.push(30);

    cout << "Original stack: ";
    s1.display();// 30 20 10


    // 2. Test copy constructor (Deep Copy)
    stacklinked s2(s1);

    cout << "Copied stack: ";
    s2.display();


    // 3. Test independence of the two stacks
    s2.push(40);

    cout << "\nAfter pushing 40 into s2:\n";

    cout << "Original stack: ";
    s1.display();//30 20 10

    cout << "Copied stack: ";
    s2.display();//40 30 20 10


    // 4. Test pop
    cout << "\nPopped element from s2: " << s2.pop() << endl;//40

    cout << "s2 after pop: ";
    s2.display();//30 20 10


    // 5. Test clear
    s2.clear();

    cout << "\ns2 after clear: ";
    s2.display();//nothing


    // 6. Check that s1 is unaffected
    cout << "s1 after clearing s2: ";
    s1.display();//30 20 10


    // 7. Test destructor
    // Both objects will automatically be destroyed
    // when main finishes.

    return 0;
}



//
