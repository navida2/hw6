#include "bstree.h"
#include "bst.h"

void BSTree::insert(const string & key){
    //vall insert_node
    count+=1;
    root=insert_node(root, key);
}
bool BSTree::find(const string & key) const{
    Node* find = find_node(root, key);
    return find != nullptr;
}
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
    //per ed do NOT use recursive since a sorted one will be super long etc

Node * BSTree::find_node(Node * t, string key){
    //recur func
    if(t==nullptr){//sad path
        return nullptr;
    }
    if(t->key == key){//happy pathr
        return t;
    }
    else if(t->key > key){
        return find_node(t->left, key);
    }
    else if(t->key <key){
        return find_node(t->right, key);
    }
    return nullptr;
}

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
