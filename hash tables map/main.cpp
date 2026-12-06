#include <iostream>
#include <string>
using namespace std;


//implementing the hash table as dictinary of pyhton
class node{
public:
string key;
string value;
node* next;

node(string key ,string value ){
next=nullptr;
this->key=key;
this->value=value;

}


};


class hashtable{
int size;

node** table;
public:

hashtable(int size){
this->size=size;
table=new node*[size];
for(int i=0;i<size;i++){
table[i]=nullptr;
}
}


int hashfunction(string key){
//we need to convert this string to get the index

 long long hashvalue=0;
for(char ch: key){
//it is better to multiply in odd and large number cause this will decrease the collision better
hashvalue=hashvalue*31+ch;
}

int idx=hashvalue%size;
return idx;

}


void insert(string key, string value){
int index=hashfunction(key);
//if the key is already existed before we will
//not create new one we will just overridd its value

node* current=table[index];
while(current){
if(current->key==key){
current->value=value;
return;
}
current=current->next;
}


node* temp=new node(key,value);
temp->next=table[index];
table[index]=temp;

}


string search(string key ){

int index=hashfunction(key);
node* current=table[index];

while(current){
if(current->key==key){
return current->value;
}
current=current->next;
}

return "key not found";//it means there is no existed here

}


void display(){

for(int i=0;i<size;i++){
node* current=table[i];
cout<<"index  "<<i<<" : ";
while(current){
cout<<current->key<<" : "<<current->value<<",  ";
current=current->next;

}
cout<<endl;
}

}


~hashtable(){
for(int i=0;i<size;i++){
node* current=table[i];
while(current){
node* temp=current;
current=current->next;
delete temp;
}
cout<<endl;

}

delete [] table;
}

};



int main()
{
    // Create a hash table with 10 buckets
    hashtable dict(10);

    // 1. Insert some key-value pairs
    dict.insert("name", "habiba");
    dict.insert("age", "21");
    dict.insert("city", "Cairo");
    dict.insert("university", "ain shams  University");
    dict.insert("language", "C++");

    cout << "========== Initial Hash Table ==========\n";
    dict.display();


    // 2. Search for existing keys
    cout << "\n========== Searching ==========\n";

    cout << "name: " << dict.search("name") << endl;
    cout << "age: " << dict.search("age") << endl;
    cout << "city: " << dict.search("city") << endl;


    // 3. Search for a key that doesn't exist
    cout << "\n========== Searching for Missing Key ==========\n";

    cout << "country: " << dict.search("country") << endl;


    // 4. Update an existing key
    cout << "\n========== Updating ==========\n";

    dict.insert("name", "bla bla bla");

    cout << "Updated name: " << dict.search("name") << endl;


    // 5. Display the table after updating
    cout << "\n========== Final Hash Table ==========\n";

    dict.display();

    return 0;
}
