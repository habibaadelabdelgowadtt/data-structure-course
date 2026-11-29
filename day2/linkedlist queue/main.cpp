#include <iostream>
using namespace std;


/*
Lab 4 — Linked List Queue
Implement the same operations using Nodes.

Requirements:
Maintain front and rear pointers.
Enqueue at rear.
Dequeue from front.
Handle the empty Queue.
Handle removing the final node.
Implement clear and destructor.
Define a safe copying policy.

==================================================================

*/
class node{
public:
//we will make this ones public to can access them from the linkedlist stack class
int data;
node* next;

public:
node(int d){
data=d;
next=nullptr;
}

};


class queue{

public:
node* frontt;
node*rear;

queue(){
frontt=rear=nullptr;
}

void enque(int data){
node* newone=new node(data);
//if it is first item
if(!rear){
rear=newone;
frontt=newone;

}else{
//that meaning it is not the first item so we will care only about the rare
rear->next=newone;
rear=rear->next;
}

}


//Dequeue from front.
int deque(){
//if it is empty
if(isempty()){
throw "the queue is emppty to deque from it \n";
}
int data=frontt->data;
//now if it is just one item
if(frontt==rear){
delete frontt;
frontt=rear=nullptr;
}
else{
//that meaning it is not just one node
node* temp=frontt;
frontt=frontt->next;
delete temp;

return data;
}
}

//making the copy constructor
queue(const queue& other){
//we will need to traverse over the other frontt until it is not null and making new node and updating the things
//now we will need

frontt=rear=nullptr;
node* temp=other.frontt;

while(temp){
//while there is node still existed we will get its data and enque it
enque(temp->data);
temp=temp->next;
}



}

bool isempty(){
return (!frontt&&!rear);
}



void clear(){
while(frontt){
cout<<"calling clear function \n";
cout<<" the deleted item is :"<<deque()<<" ";
}
}


~queue(){
clear();
}


};


int main()
{
    queue q;

    // 1. Test enqueue
    cout << "Enqueue operations:\n";

    q.enque(10);
    q.enque(20);
    q.enque(30);
    q.enque(40);

    cout << "Queue elements: ";
    node* temp = q.frontt;
    while(temp){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;

    // 2. Test dequeue
    cout << "\nDequeue operations:\n";

    try {
        cout << "Removed: " << q.deque() << endl;
        cout << "Removed: " << q.deque() << endl;
    }
    catch(const char* msg){
        cout << msg;
    }

    // 3. Test remaining elements
    cout << "\nRemaining queue elements: ";

    temp = q.frontt;
    while(temp){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;

    // 4. Test copy constructor
    cout << "\nTesting copy constructor:\n";

    queue q2(q);

    cout << "Original queue: ";
    temp = q.frontt;
    while(temp){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;

    cout << "Copied queue: ";
    temp = q2.frontt;
    while(temp){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;

    // 5. Test independence of copied queue
    cout << "\nRemoving from copied queue:\n";

    cout << "Removed from copy: " << q2.deque() << endl;

    cout << "Original queue after copying: ";
    temp = q.frontt;
    while(temp){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;

    // 6. Test clear
    cout << "\nClearing original queue:\n";

    q.clear();

    cout << "Is original queue empty? " << q.isempty() << endl;

    // 7. Test dequeue from empty queue
    cout << "\nTrying to dequeue from empty queue:\n";

    try {
        q.deque();
    }
    catch(const char* msg){
        cout << msg;
    }

    // Destructor automatically runs for q and q2
    return 0;
}
