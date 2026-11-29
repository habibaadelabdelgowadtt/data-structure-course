#include <iostream>
using namespace std;



/*
Lab 2 — Compute Factorial Using an Explicit Stack (No Recursion)
Given a non-negative integer n, write a program to compute its factorial (n!) using an explicit stack data structure (without using recursion).

*/

class stack
{

    int size;
    int *arr;

public:
 int top;
    stack(int s)
    {
        size = s;
        top = -1;
        arr = new int[s];
    }

    // now lets implement the push function
    //o(1)
    void push(int num)
    {
        if (top == size - 1)
        {
            cout << "Stack Overflow" << endl;
            return;
        }
//        cout<<"the num "<<num<<endl;
//        cout<<"now the top is "<<top<<endl;
        arr[++top] = num;
        //cout<<"arr[top] "<<arr[top]<<endl;
    }

    // now lets implement the pop function
    //o(1)
    int pop()
    {
        if (top == -1)
        {
            cout << "Stack is empty" << endl;
            return -1;
        }
        int retutrned=arr[top];
        top--;
        return retutrned;
    }

    // we can implement just easy needed operations
    //o(1)
    int peek()
    {
        if (top == -1)
        {
            cout << "Stack is empty" << endl;
            return -1;
        }
        return arr[top];
    }

    //o(1)
    bool isEmpty()
    {
        return top == -1; // that means the stack is empty
    }

    //o(1)
    bool isFull()
    {
        return top == size - 1; // that means the stack is full
    }

    //o(n)
    void display()
    {

        if (top == -1)
        {
            cout << "Stack is empty" << endl;
            return;
        }
        for (int i = top; i >= 0; i--)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }



~stack() {
    delete[] arr;
}


};

int main()
{
stack s(100);
int n=5;
int originalN = n;

//making now the factorial logic using this stack
//pushing 5 4 3 2 1
while(n>=1){
//once the n arrive to 0 that meaning false so it will return back
s.push(n);//5 4 3 2 1
n--;
}

cout<<"displaying the current stack content ";
s.display();

//now we will need to making the factorial logic
while(!s.isEmpty()){

//we will take the top pop it and multiply it from with the next top after poping it and then  multiply and then pushing it again
int top1=s.pop();
int top2=s.pop();
//we need to check if there is only one item in the stack so we will just stop
if(top1==-1&&top2!=-1)//that meanning there is only one item
{
s.push(top2);
break;
}else if(top1!=-1&&top2==-1){
s.push(top1);
break;
}

s.push(top1*top2);

}


cout<<"the factorial result of "<<originalN<<" is "<<s.pop()<<endl;

    return 0;
}
