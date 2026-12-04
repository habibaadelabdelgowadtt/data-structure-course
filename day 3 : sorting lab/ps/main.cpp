#include <iostream>
#include <vector>
using namespace std;

/*
Insertion sort on array
Bubble sort,
selection sort,
binary search all three on linked list

*/
void insertionsort(vector<int>&arr){
int siz=arr.size();

for(int i=0;i<siz-1;i++){
int j=i,targetidx=i+1;

while(j>=0&&arr[targetidx]<arr[j]){
swap(arr[targetidx],arr[j]);
j--;
targetidx--;
}
}

}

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

	Node* GetHead() {
    return head;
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

	//we will need to get the mid node for this list
	//and to make it we will need to use the slow and fast 2 pointers
	Node* GetMiddle(Node* start, Node* last) {

    if (!start)
        return nullptr;

    Node* slow = start;
    Node* fast = start;

    while (fast != last && fast->next != last) {

        slow = slow->next;
        fast = fast->next->next;

    }

    return slow;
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





void bubblesort(linkedlist& list) {

    for (int i = 0; i < list.GetCount() - 1; i++) {

        Node* current = list.GetHead();

        while (current->next) {

            if (current->val > current->next->val) {
                swap(current->val, current->next->val);
            }

            current = current->next;
        }
    }
}



void selectionsort(linkedlist& list) {

    Node* current = list.GetHead();

    while (current) {

        Node* minNode = current;//this will have the node that hasing the smallest value
        Node* temp = current->next;

        while (temp) {

            if (temp->val < minNode->val) {
                minNode = temp;
            }

            temp = temp->next;
        }

        swap(current->val, minNode->val);

        current = current->next;
    }
}



int binarysearch(linkedlist& list, int target) {

//it will be exactly the same array logic for making binary search on it
//except that the way of getting the mid node will be different and its time will be longer than the array

    Node* start = list.GetHead();
    Node* last = nullptr;

    while (start != last) {

        Node* mid = list.GetMiddle(start, last);

        if (mid->val == target) {
            return mid->val;
        }

        else if (mid->val < target) {
            start = mid->next;
        }

        else {
            last = mid;
        }
    }

    return -1;
}



int main()
{
vector<int>v;
v.push_back(7);
v.push_back(2);
v.push_back(5);

v.push_back(6);
v.push_back(4);
v.push_back(8);
cout<<"the result of insertion sort for this array : ";
cout<<" 7 2 5 6 4 8 is "<<endl;
insertionsort(v);
for(int i=0;i<v.size();i++){
cout<<v[i]<<" ";
}
cout<<endl;

linkedlist list;

    list.InsertFirst(8);
    list.InsertFirst(4);
    list.InsertFirst(6);
    list.InsertFirst(2);
    list.InsertFirst(5);
    list.InsertFirst(7);

    cout << "Before sorting: ";
    list.display();

    bubblesort(list);

    cout << "After bubble sort: ";
    list.display();

    selectionsort(list);

    cout << "After selection sort: ";
    list.display();

    int result = binarysearch(list, 6);

    if (result != -1)
        cout << "Found: " << result << endl;
    else
        cout << "Not found" << endl;

    return 0;
}
