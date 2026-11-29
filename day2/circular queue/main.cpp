#include <iostream>
using namespace std;
/*
Lab 3 — Circular Queue
Implement:

void enqueue(int value);
void dequeue();
int front();
int back();
bool empty();
bool full();
int size();
Requirements:
Use a fixed array.
Start with capacity 5.
Use modulo for wrap-around.
Track the number of elements.
Avoid shifting elements.

*/

class queue{
int* arr;

int capacity;


public:
int rear;
int frontt;
queue(int cap=5){
capacity=cap;
arr=new int[capacity];
frontt=rear=-1;
}



//void enqueue(int value);
void enqueue(int value){
if(full()){
cout<<"we cannot enque the queue already full \n";
return ;
}
//we will put the new item after increasg the front
rear=(rear+1)%capacity;
arr[rear]=value;
if(frontt==-1){
//that meaning it is the first item we push in this queue
//so we will need to update the f too
frontt=rear;
}
}

int dequeue(){
if(empty()){
throw "we cannot deque the queue already empty \n";
}
//if the current rare == frontt that meaning we will delete the last item in the queue
int data=arr[frontt];
if(frontt==rear){
frontt=rear=-1;
}else{
frontt=(frontt+1)%capacity;
}
return data;

}

int getfront(){
//the front index now is points in the one
return arr[frontt];
}
int getback(){
return arr[rear];
}

bool empty(){
if(rear==-1&&frontt==-1)return true;
return false;

}

bool full(){
return (((rear+1)%capacity==frontt));
}

int getsize(){
int answer=0;
if(empty())return answer;
 int i = frontt;

while(true){
     answer++;
    if(i == rear)
        break;

    i = (i+1)%capacity;
}

return answer;
}

~queue(){
delete []arr;
}

void display() {
    if (empty()) {
        cout << "Queue is empty\n";
        return;
    }

    int i = frontt;

while(true){
    cout << arr[i] << " ";

    if(i == rear)
        break;

    i = (i+1)%capacity;
}
    cout << endl;
}


};

int main() {

    queue q; // Default capacity = 5

    // 1. Test enqueue
    cout << "Enqueue operations:\n";

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.enqueue(50);

    q.display();//10 20 30 40 50

    cout << "Size: " << q.getsize() << endl;//5
    cout << "Front: " << q.getfront() << endl;//10
    cout << "Back: " << q.getback() << endl;//50

    // 2. Test full
    cout << "\nIs queue full? " << q.full() << endl;

    q.enqueue(60); // Should print Queue is full

    // 3. Test dequeue
    cout << "\nDequeue two elements:\n";

    try {
        cout << "Removed: " << q.dequeue() << endl;
        cout << "Removed: " << q.dequeue() << endl;
    }
    catch (const char* msg) {
        cout << msg;
    }

    q.display();//30 40 50

    cout << "Front: " << q.getfront() << endl;//30
    cout << "Back: " << q.getback() << endl;//50

    // 4. Test circular behavior (wrap-around)
    cout << "\nEnqueue after dequeue (wrap-around):\n";
   // cout<<"front is "<<q.frontt<<" and the back is "<<q.rear<<endl;

    q.enqueue(60);
        //cout<<"front is "<<q.frontt<<" and the back is "<<q.rear<<endl;

    q.enqueue(70);
       // cout<<"front is "<<q.frontt<<" and the back is "<<q.rear<<endl;


    q.display();//30 40 50 60 70

    cout << "Front: " << q.getfront() << endl;//30
    cout << "Back: " << q.getback() << endl;//70

    // 5. Test size and full
    cout << "\nCurrent size: " << q.getsize() << endl;
    cout << "Is queue full? " << q.full() << endl;

    // 6. Empty the queue
    cout << "\nRemoving all elements:\n";

    while (!q.empty()) {
        try {
            cout << "Removed: " << q.dequeue() << endl;
        }
        catch (const char* msg) {
            cout << msg;
            break;
        }
    }

    q.display();

    cout << "Is queue empty? " << q.empty() << endl;
    cout << "Current size: " << q.getsize() << endl;

    // 7. Test dequeue when empty
    cout << "\nTrying to dequeue from an empty queue:\n";

    try {
        cout << q.dequeue() << endl;
    }
    catch (const char* msg) {
        cout << msg;
    }

    return 0;
}
