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
void AVLTree::remove(const string & key);

bool AVLTree::is_empty() const{
        return count ==0;
    }
int AVLTree::get_height() const{
        get_height(root);
    }
int AVLTree::get_height(Node * node){
        return node->height;
    }
int AVLTree::get_balance(Node * node){
        int balance_fact = get_height(node->left) - get_height(node->right);
        retrun balance_fact;
    }
void AVLTree::set_height(Node * node){
        int left_tree_height = get_height(node->left);
        int right_tree_height = get_height(node->right);
        if (left_tree_height>right_tree_height){
            node->height = left_tree_height+1;
        }
        node->height = right_tree_height+1;
    }
Node * AVLTree::right_rotate(Node * y);
Node * AVLTree::left_rotate(Node * x);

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
Node * AVLTree::insert_node(Node * t, string key);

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

Node * AVLTree::delete_node(Node * t, string key);