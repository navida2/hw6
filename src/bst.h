#ifndef BST_H
#define BST_H

#include <iostream>
#include <stack>
#include <string>
using namespace std;

// constexpr int NWORDS = 45;
constexpr int NWORDS = 45392;

struct Node
{
    string key;
    int value;
    Node * left, * right;
    int height;
    Node(const string & new_key, Node * new_left=nullptr, Node * new_right=nullptr)
        : key(new_key),
          value(0), // for map, BST needs both key and value, but ignore for our measurement
          left(new_left), right(new_right),
          height(1)
    {}

};
struct Iterator{//reveiw again for final to udnerstand better
        //TA and ed said to use stack to make it easy
        stack<Node*> srh;
        Iterator() :Iterator(nullptr){}
        Iterator(Node* root){
            put_on_stack(root);
        }
        void put_on_stack(Node* t){
            for(;t!=nullptr;){
                srh.push(t);
                t=t->left;
            }
        }
        
        Iterator operator++(int){
            Iterator old_one = *this;
            ++(*this);
            return old_one;
        }
        Iterator& operator++(){
            Node* top = srh.top();
            srh.pop();
            if(top->right !=nullptr){
                put_on_stack(top->right);
            }
            return *this;
        }
        string operator*(){
            return srh.top()->key;
        }
        string* operator->(){
            return&(srh.top()->key);
        }
        bool operator==(const Iterator& other)const{
            if(srh.empty() && other.srh.empty()){
                return true;//both empty its eqqual
            }
            if(srh.empty() || other.srh.empty()){
                return false; //if one is empty false wont fail the next return
            }
            return srh.top()==other.srh.top();
        }
        bool operator!=(const Iterator& other)const{
            return !(*this==other);
        }
    };
   
struct BST
{
    Node * root;
    const string name;
    int count;

    BST(const string & new_name)
        : root(nullptr), name(new_name), count(0) { }

    virtual void insert( const string & word) = 0;
    virtual bool find( const string & word ) const = 0;
    virtual void remove( const string & word ) = 0;

    virtual bool is_empty() const = 0;
    virtual int size() const { return count; }
    virtual int get_height() const = 0;

    static void pre_order_print(ostream & out, Node * t);
    static void in_order_print(ostream & out, Node * t);
    static void post_order_print(ostream & out, Node * t);

    void print(ostream & out) const
    {
        // pre_order_print(out, root);
        in_order_print(out, root);
        // post_order_print(out, root);
    }

    virtual ~BST(); // must delete any Nodes in the tree pointed to by root
    BST(const BST & L) = delete;
    BST& operator =(const BST & L) = delete;
    using iterator = Iterator;
    Iterator begin(){
        return Iterator(root);
    }
    Iterator end(){
        return Iterator(nullptr);
    }
    
    
};

ostream & operator << (ostream & out, BST & L);

void error(string word, string msg);
void insert_all_words(int k, string file_name, BST & L);
void find_all_words(int k, string file_name, BST & L);
void remove_all_words(int k, string file_name, BST & L);
void measure_BST(string file_name, BST & L);
void measure_BSTs(string input_file);

#endif
