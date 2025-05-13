#include "bstree.h"
#include "bst.h"

void insert(const string & key);
bool find(const string & key) const;
void remove(const string & key);
bool BSTree::is_empty() {
    return count == 0;
}
int get_height() const;
static Node * insert_node(Node * t, string key);
static Node * find_node(Node * t, string key);
static Node * left_most(Node * t);
static Node * delete_node(Node * t, string key);
static int compute_height(Node * t);
BSTree::BSTree():BST("BSTree"){}
