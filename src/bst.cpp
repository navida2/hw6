
static void pre_order_print(ostream & out, Node * t);
static void in_order_print(ostream & out, Node * t);
static void post_order_print(ostream & out, Node * t);


ostream & operator << (ostream & out, BST & L);

void error(string word, string msg);
void insert_all_words(int k, string file_name, BST & L);
void find_all_words(int k, string file_name, BST & L);
void remove_all_words(int k, string file_name, BST & L);
void measure_BST(string file_name, BST & L);
void measure_BSTs(string input_file);
