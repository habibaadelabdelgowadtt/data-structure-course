#include <iostream>
#include <climits>
#include<stdexcept>
using namespace std;


/*
### Day1 - Dynamic Array:
#### 1- Implement Your Own Vector Class in C++
- Your implementation must satisfy the following requirements:
  - Implement dynamic memory allocation using new and delete[].
  - Implement automatic capacity doubling (2 → 4 → 8 → 16).
  - Implement dynamic resizing by allocating new memory and copying existing elements.
  - Overload operator[] to access and modify elements using indexing.
  - Implement push_back() to add new elements and handle capacity expansion.
  - Implement pop_back() to remove the last element.
  - Implement clear() to remove all elements while keeping allocated capacity.
  - **Bonus Challenge:** Test your MyVector implementation with both primitive data types (int, double) and user-defined classes such as Customer.

*/

template <typename H>
class vector3ady{
int capcity;
int sizee;
H* arr;

public:

vector3ady(int sizee=5){
capcity=0;//there is no items yet
this->sizee=sizee;
arr=new H[sizee];
}

int GetSize(){
return sizee;
}

int GetCapacity(){
return capcity;
}

//implementing the capacity trick
void doubleCapacity(){
H* newone=new H[2*sizee];
for(int i=0;i<sizee;i++){
newone[i]=arr[i];
}
sizee=2*sizee;
delete [] arr;
arr=newone;

}

//Overload operator[] to access and modify elements using indexing.
H& operator[] (int idx){
return arr[idx];//and here we return it by reference and that to make it working for both of access and modifying
//so if we make this arr[] to be working and if we make this arr[]=val will be working too
}

//1 2 3
bool isfull(){
return capcity==sizee;
}

bool isempty(){
return capcity==0;
}


//Implement push_back() to add new elements and handle capacity expansion.
void push_back(H data){
if(isfull())//that meaning we are full
{
doubleCapacity();
}
//and then we will continue normally
arr[capcity++]=data;


}


//Implement pop_back() to remove the last element.
H pop_back(){
if(isempty()){
throw out_of_range("Vector is empty");
}

//othereise we will just need to return the capcity one step and return its value
return arr[--capcity];//and the value will be overriden later
}

//Implement clear() to remove all elements while keeping allocated capacity.
void clear(){
capcity=0;
}


//lets make the destructor to delete this dynammic allocation we made
~vector3ady(){
delete []arr;
}




};

int main()
{
    vector3ady<int> myvec;

    cout << "========== TEST 1: EMPTY VECTOR ==========" << endl;

    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;

     // Expected:
    // Size = 5
    // Capacity = 0

    cout << "\n========== TEST 2: PUSH BACK ==========" << endl;

    myvec.push_back(10);
    myvec.push_back(20);
     // Expected:
    // Size = 5
    // Capacity = 2

    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;




    cout << "\n========== TEST 3: CAPACITY DOUBLING ==========" << endl;

    myvec.push_back(30);

    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;

    // Expected:
    // Size = 5
    // Capacity = 3

    myvec.push_back(40);
    myvec.push_back(50);

    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;

    // Expected:
    // Size = 5
    // Capacity = 5

    myvec.push_back(60);
    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;
    // Expected:
    // Size = 10
    // Capacity = 6 the capacity points to the index of the next item will be putted in


    cout << "\n========== TEST 4: ACCESS USING [] ==========" << endl;

    cout << myvec[0] << endl;
    cout << myvec[1] << endl;
    cout << myvec[2] << endl;
    cout << myvec[3] << endl;
    cout << myvec[4] << endl;

    // Expected:
    // 10
    // 20
    // 30
    // 40
    // 50


    cout << "\n========== TEST 5: MODIFY USING [] ==========" << endl;

    myvec[0] = 100;
    myvec[2] = 300;

    cout << myvec[0] << endl;
    cout << myvec[2] << endl;

    // Expected:
    // 100
    // 300


    cout << "\n========== TEST 6: POP BACK ==========" << endl;

    cout << "Removed: " << myvec.pop_back() << endl;

    cout << "Size: " << myvec.GetSize() << endl;

    // Expected:
    // Removed: 60
    // Size: 10


    cout << "\n========== TEST 7: CLEAR ==========" << endl;

    myvec.clear();

    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;

    // Expected:
    // Size = 10
    // Capacity = 0


    cout << "\n========== TEST 8: PUSH AFTER CLEAR ==========" << endl;

    myvec.push_back(999);

    cout << "First element: " << myvec[0] << endl;
    cout << "Size: " << myvec.GetSize() << endl;
    cout << "Capacity: " << myvec.GetCapacity() << endl;

    // Expected:
    // First element = 999
    // Size = 10
    // Capacity = 1

    cout << "\n========== TEST 9:testing the bonus that the vector class is using template ==========" << endl;

    vector3ady<int> numbers;

    numbers.push_back(10);
    numbers.push_back(20);

    cout << numbers[0] << endl;


    vector3ady<double> prices;

    prices.push_back(10.5);
    prices.push_back(20.75);

    cout << prices[0] << endl;


    vector3ady<float> values;

    values.push_back(3.14f);
    values.push_back(5.6f);

    cout << values[0] << endl;

    return 0;
}
