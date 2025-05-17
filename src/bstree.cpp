#include "bstree.h"

BSTree::BSTree():BST("BSTree"){}
void BSTree::insert(const string & key){
    //vall insert_node
    count+=1;
    root=insert_node(root, key);
}
bool BSTree::find(const string & key) const{
    Node* find = find_node(root, key);
    return find != nullptr;
}
void BSTree::remove(const string & key){
    root = delete_node(root, key);
    count -= 1;
}
int BSTree::compute_height(Node * t){
    //look thru recursively
    //base case is if its nullprt return 0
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
bool BSTree::is_empty()const {
    return count == 0;
}
int BSTree::get_height()const {
    //call compute height hekper func
    int height = compute_height(root);
    return height;
}
Node * BSTree::insert_node(Node * t, string key){
    //per ed do NOT use recursive since a sorted one will be super long etc
    if (t==nullptr){
        //if root is null then insert it att root
        return new Node(key);
    }
    Node* temp_node = t;
    for(;temp_node->key!=key;){
        if(key>temp_node->key){
            if(temp_node->right==nullptr){
                //check if the right node is null if it is then insert it there
                Node* to_insert = new Node(key);
                temp_node->right =to_insert;
                break;
            }
            else{
                temp_node=temp_node->right;
            }
        }
        else if(key<temp_node->key){
            if(temp_node->left==nullptr){
                //check if the left node is null if it is then inser it there
                Node* to_insert = new Node(key);
                temp_node->left =to_insert;
                break;
            }
            else{
                temp_node=temp_node->left;
            }
        }
    
    }
    return t;
}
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

Node * BSTree::left_most(Node * t){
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
Node * BSTree::delete_node(Node * t, string key){
    if(t==nullptr){
        return nullptr;}
    if(key>t->key){
        t->right = delete_node(t->right,key);//calll on right if its greater
    }
    else if(key<t->key){//call on left
        
        t->left=delete_node(t->left,key);
    }
    else{
        //case numero uno NODE HAS ONE OR NO CHILED //refactored to make it better
        if(t->left==nullptr || t->right ==nullptr){
            Node* child_node = nullptr;
            if(t->left==nullptr){
                child_node = t->right;
            }
            else{
                child_node = t->left;
            }
            delete t;
            return child_node;
            
        }
        else {
            //CASE TRES TWO CHIDLERENN
            Node* successor = left_most(t->right);
            t->key = successor->key;
            t->right = delete_node(t->right,successor->key);

        }
    
}   
    return t;
}



