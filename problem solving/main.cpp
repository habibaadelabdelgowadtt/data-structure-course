#include <iostream>
using namespace std;



/*
Day1 - LinkedList:

	// 1- insert node after given node
        void InsertAfter(int data, int afterData);
        // 2- insert node before given node
	void InsertBefore(int data, int beforeData);

	// 3- get number of nodes
        int GetCount();
        // 4- get data in the given
        4.a- int GetDataByIndex(int index);
        //mylist.GetDataByIndex(0)
        //mylist.GetDataByIndex(1)
        //mylist.GetDataByIndex(2)
        4.b- Overloading Operator for []
        mylist[0]
        mylist[1]

*/

struct Node {
	int val { };
	Node *prev { };
	Node *next { };
	Node(int val) {
			this->val=val;
	}
};

class  linkedlist {
	Node *head { };
	Node *tail { };
	int size;

	public:
	//list constructor
	linkedlist(){
			head=tail=nullptr;
			size=0;
	}

	bool isEmpty(){
	return size==0;
	}

	//first we need to get the node that its data equal to data
	Node* getNode(int data){
	if(isEmpty()){
	cout<<"the list is empty \n";
	return NULL;
	}
	Node* current=head;
	while(current)//until the current not equal null we will search
	{
	if(current->val==data)return current;
    current=current->next;
	}

	//if we reach here that meaning there is no nodes with this mentioned data
	return nullptr;

	}


	 void InsertAfter(int data, int afterData){
	 Node* temp=new Node(afterData);
	 size++;
	 //then we will need to get the node that its data is equal to data
	 Node* previousme=getNode(data);

	 if(!previousme)//that meaning it is null so we need to just return
	 return;

	 //now this previous node may be in the middle so it has next
	 if(previousme->next){
	 //so here we will need to make the
	 Node* nextme=previousme->next;
	 nextme->prev=temp;
	 temp->next=nextme;

	 previousme->next=temp;
	 temp->prev=previousme;
	 }else{
	 //that meaning its next is null so that meaning it is the tail
	  previousme->next=temp;
	 temp->prev=previousme;
	 tail=temp;
	 }

	 }


	void InsertBefore(int data, int beforeData){
	 Node* temp=new Node(beforeData);
	 size++;

	 Node* afterme=getNode(data);
	  if(!afterme)//that meaning it is null so we need to just return
	 return;

	 if(afterme->prev){
	 //so here we will need to make the
	 Node* beforeme=afterme->prev;

	 afterme->prev=temp;
	 temp->next=afterme;

	 beforeme->next=temp;
	 temp->prev=beforeme;
	 }else{
	 //that meaning it is the head and thats cause its prev was null
	  afterme->prev=temp;
	 temp->next=afterme;
	 head=temp;
	 }


	}

	int GetCount(){
	//it is already the size
	return size;
	}

	void InsertFirst(int data) {
    Node* temp = new Node(data);

    if (isEmpty()) {
        head = tail = temp;
    }
    else {
        temp->next = head;
        head->prev = temp;
        head = temp;
    }

    size++;
}


	int GetDataByIndex(int index){
	//we can check the index is out of boundries from start or no
	if(index<0 || index>=size) return -1;//that meaning invalid

	int counter=0;
	Node* current=head;
	while(current)//we will repeat unless the current become null and has no value
	{
	if(counter==index)return current->val;

	//then making the normal behaviour
	current=current->next;
	counter++;
	}

	//if we reach here and didnot find anything we need to return -1
	return -1;




	}


	//now lets making the overloading operator with using the prev function of getdatabyindex
	int operator[] (int idx){
	return  GetDataByIndex(idx);
	}

	void display(){
	Node* current=head;
	while(current){
	cout<<current->val<<" ";
	current=current->next;
	}
	cout<<endl;
	}

	//we want to make the  destructor here too to prevent the memory leak
	~linkedlist(){
	Node* temp;
	while(head){
	temp=head;
	head=head->next;
	delete temp;
	}

	head=tail=nullptr;
	}

};

int main() {

    linkedlist mylist;

    cout << "========== TEST 1: INITIAL LIST ==========" << endl;

    mylist.InsertFirst(10);
    mylist.InsertFirst(20);
    mylist.InsertFirst(30);

    // Expected list: 30 <-> 20 <-> 10

    cout << "Count: " << mylist.GetCount() << endl;
    cout<<" the list content now is : "<<endl;
    mylist.display();
    // Expected: 3


    cout << "\n========== TEST 2: InsertAfter ==========" << endl;

    mylist.InsertAfter(20, 15);

    // Expected list if arguments are (target, newData):
    // 30 <-> 20 <-> 15 <-> 10

    cout << "Count: " << mylist.GetCount() << endl;
    cout<<" the list content now is : "<<endl;
    mylist.display();


    cout << "\n========== TEST 3: InsertBefore ==========" << endl;

    mylist.InsertBefore(20, 25);

    // Expected list if arguments are (target, newData):
    // 30 <-> 25 <-> 20 <-> 15 <-> 10

    cout << "Count: " << mylist.GetCount() << endl;
    cout<<" the list content now is : "<<endl;
    mylist.display();


    cout << "\n========== TEST 4: GetDataByIndex ==========" << endl;

    cout << "Index 0: " << mylist.GetDataByIndex(0) << endl;
    cout << "Index 1: " << mylist.GetDataByIndex(1) << endl;
    cout << "Index 2: " << mylist.GetDataByIndex(2) << endl;
    cout << "Index 3: " << mylist.GetDataByIndex(3) << endl;
    cout << "Index 4: " << mylist.GetDataByIndex(4) << endl;

    // Expected:
    // 30
    // 25
    // 20
    // 15
    // 10


    cout << "\n========== TEST 5: Invalid Index ==========" << endl;

    cout << "Index -1: " << mylist.GetDataByIndex(-1) << endl;
    cout << "Index 5: " << mylist.GetDataByIndex(5) << endl;

    // Expected: -1, -1


    cout << "\n========== TEST 6: Operator [] ==========" << endl;

    cout << "mylist[0]: " << mylist[0] << endl;
    cout << "mylist[1]: " << mylist[1] << endl;
    cout << "mylist[2]: " << mylist[2] << endl;
    cout << "mylist[3]: " << mylist[3] << endl;
    cout << "mylist[4]: " << mylist[4] << endl;

    // Expected: 30, 25, 20, 15, 10


    cout << "\n========== TEST 7: Invalid Operator Index ==========" << endl;

    cout << "mylist[-1]: " << mylist[-1] << endl;
    cout << "mylist[5]: " << mylist[5] << endl;

    // Expected: -1, -1


    cout << "\n========== TEST 8: Final Count ==========" << endl;

    cout << "Count: " << mylist.GetCount() << endl;

    // Expected: 5

    return 0;
}
