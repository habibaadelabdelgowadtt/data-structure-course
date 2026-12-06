#include <iostream>
#include <queue>
# include <algorithm>
using namespace std;

class node{
public:
int val;
node* left;
node* right;

node(int val){
this->val=val;
left=right=nullptr;
}
};


class bt{
public:

node* root;

bt(){
root=nullptr;
}

bt(int val){
root=new node(val);
}


//now we need to implement the get max depth in this tree
//the first way to make that by using the recursion DFS

int maxdepth(node* root){
if(!root)return 0;

int leftt=maxdepth(root->left);
int rightt=maxdepth(root->right);

return max(leftt,rightt)+1;

}


//now lets implement it in the second way is by using the level order traversal
//BY USING BFS and the max depth will be the number of levels
int maxdepthBFS(node* root){
if(!root)return 0;
int level=0;
queue<node*>q;
q.push(root);

while(!q.empty()){
//now we will take the size to making seperation of levels which will also force us to make another internal loop
//to making the seperation
int sizee=q.size();
while(sizee--){
node* topp=q.front();
q.pop();

//now we will enter its childs
if(topp->left)q.push(topp->left);
if(topp->right)q.push(topp->right);

}
//now we done with this level so we will need to increment it
level++;
}

//and once we reach here that meaning we done with all levels and get the max depth now
return level;

}



};

int main()
{
    // Create a binary tree
    bt tree(1);

    // Build the tree manually
    tree.root->left = new node(2);
    tree.root->right = new node(3);

    tree.root->left->left = new node(4);
    tree.root->left->right = new node(5);

    tree.root->right->left = new node(6);
    tree.root->right->right = new node(7);

    // Test DFS
    cout << "Maximum Depth using DFS: "
         << tree.maxdepth(tree.root) << endl;

    // Test BFS
    cout << "Maximum Depth using BFS: "
         << tree.maxdepthBFS(tree.root) << endl;

    return 0;
}

/*
Lab 4 Tree
1. Write a function that takes the root of a binary tree and returns its Maximum Depth / Height, measured by the number of nodes along the longest path.
            1.a.  Approach 1 (Recursive - DFS): Using recursion to explore subtrees.
            1.b. Approach 2 (Iterative - BFS): Using a Queue to traverse the tree level by level without recursion
            */


