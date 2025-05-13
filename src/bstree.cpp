#include "bstree.h"
#include "bst.h"

void BSTree::insert(const string & key);
bool BSTree::find(const string & key) const;
void BSTree::remove(const string & key);
bool BSTree::is_empty() {
    return count == 0;
}
int BSTree::get_height()const {
    //call compute height hekper func
    int height = compute_height(root);
    return height;
}
Node * BSTree::insert_node(Node * t, string key);
Node * BSTree::find_node(Node * t, string key);
Node * left_most(Node * t){
    //loop thru until left isnt nbullptr then retunr that 
    Node* curr_node = t;
    for(;curr_node!=nullptr;){
        if(curr_node->left == nullptr){
            break;
        }
        curr_node = curr_node->left;
    }
    return curr_node;
}
Node * BSTree::delete_node(Node * t, string key);

int BSTree::compute_height(Node * t){
    //look thru recursively
    //base case is if its nullprt return 1
    if(t==nullptr){
        return 0; //base case
    }
    int left_tree = compute_height(t->left);
    int right_tree = compute_height(t->right); 
    if (left_tree>right_tree){
        return left_tree+1;
    }
    return right_tree+1;
}
BSTree::BSTree():BST("BSTree"){}
