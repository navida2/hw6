#include "avltree.h"
AVLTree::AVLTree(): BST("AVL Tree"){}

void AVLTree::insert(const string & key){
    //vall insert_node
    count+=1;
    root=insert_node(root, key);
}

bool AVLTree::find(const string & key) const{
    Node* find = find_node(root, key);
    return find != nullptr;
    }
void AVLTree::remove(const string & key){
    root = delete_node(root, key);
    count-=1;
}//IMPLETMENT

bool AVLTree::is_empty() const{
        return count ==0;
    }
int AVLTree::get_height() const{
       return get_height(root);
    }
int AVLTree::get_height(Node * node){
    if(node==nullptr){
        return 0;
    }
    else{
        return node->height;
    }
    }
int AVLTree::get_balance(Node * node){
        int balance_fact = get_height(node->left) - get_height(node->right);
        return balance_fact;
    }
void AVLTree::set_height(Node * node){
        int left_tree_height = get_height(node->left);
        int right_tree_height = get_height(node->right);
        if (left_tree_height>right_tree_height){
            node->height = left_tree_height+1;
        }
        else{node->height = right_tree_height+1;
        }
    }
Node * AVLTree::right_rotate(Node * y){
    //literallt the same but opposite of left rotate
    //again look at comments on the left_torate finvt or goodnote chart 
    Node* new_root = y->left;
    Node* temp_sub_right  = new_root->right;

    new_root->right = y;
    y->left = temp_sub_right;
    set_height(y);
    set_height(new_root);
    
    return new_root;
}
Node * AVLTree::left_rotate(Node * x){
    //bascially get the root right and make it the new root
    Node* new_root = x->right;
    Node* temp_sub_left  = new_root->left;
    //old root is now the left side thingy
    //look ar ur goodnotes chart thing u made to make it clearer
    new_root->left = x;
    x->right = temp_sub_left; // the old root is now the left subroot thingy and the right-left subroot is not the right child of the old root
    //js update the hieghts
    set_height(x);
    set_height(new_root);
    
    
    return new_root;

}

Node * AVLTree::rebalance(Node * t){
    //klefsatd gave perm to reuse this funtion
    set_height(t);
    int balance = get_balance(t);
    if (balance>1){
        if(get_balance(t->left)<0){
            t->left = left_rotate(t->left);

        }
        return right_rotate(t);
    }
    else if(balance<-1){
        if(get_balance(t->right)>0){
            t->right=right_rotate(t->right);
        }
        return left_rotate(t);
    }
    return t;

}
Node * AVLTree::insert_node(Node * t, string key){//IMPELMETN
//same as insert bst do it recusrively though
    if(t==nullptr){
        
        return new Node(key);
        
    }//base case
    if(t->key>key){//the key is less than the node
        t->left= insert_node(t->left,key);

    }
    else if(t->key<key){
        t->right= insert_node(t->right,key);
    }
    else{
        return t;
    }
    set_height(t);
    
    return rebalance(t);
}

Node * AVLTree::find_node(Node * t, string key){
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
Node * AVLTree::delete_node(Node * t, string key){//REMOVE
//recursive rebalance
    if(t==nullptr){
        return nullptr;}
    if(key>t->key){
        t->right = delete_node(t->right,key);//calll on right if its greater
    }
    else if(key<t->key){//call on left
        
        t->left=delete_node(t->left,key);
    }
    else{
        if(t->left==nullptr){
            Node* child_node = t->right;
            delete t;
            return child_node;
        }else if(t->right==nullptr) {
            Node* child_node = t->left;
            delete t;
            return child_node;

        }
        // work this out using a fraigram
    //look at slides again to see the case 2 part
        else{
            Node* successor_node = left_most(t->right);
            t->key = successor_node->key;
            t->right = delete_node(t->right, successor_node->key);
        }
    }
    set_height(t);
    
    
    return rebalance(t);
}