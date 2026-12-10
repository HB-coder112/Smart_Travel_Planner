#include <iostream>
#include <stdexcept>
#include "../src/Structures.cpp"

int main() {
    
    BST<int> tree;

    // Insert elements (including a duplicate)
    tree.Insert(50);
    tree.Insert(30);
    tree.Insert(70);
    tree.Insert(20);
    tree.Insert(40);
    tree.Insert(60);
    tree.Insert(80);
    tree.Insert(40); 

    cout << "\nAfter insertions:" << endl;
    cout << "Size: " << tree.getSize() << endl;
    cout << "Is empty: " << (tree.isEmpty() ? "true" : "false") << endl;
    cout << "Min: " << tree.FindMin() << endl;
    cout << "Max: " << tree.FindMax() << endl;

    cout << "Inorder:   ";
    tree.Inorder();
    cout << "Preorder:  ";
    tree.Preorder();
    cout << "Postorder: ";
    tree.Postorder();

    // Search existing and missing values
    cout << "Search 40:  " << (tree.Search(40) ? "Found" : "Not found") << endl;
    cout << "Search 999: " << (tree.Search(999) ? "Found" : "Not found") << endl;

    // Delete leaf, 1-child, 2-child, and missing nodes
    cout << "\nDeleting leaf (20):" << endl;
    tree.Delete(20);
    tree.Inorder();

    cout << "Deleting node with 1 child (30):" << endl;
    tree.Delete(30);
    tree.Inorder();

    cout << "Deleting node with 2 children (50):" << endl;
    tree.Delete(50);
    tree.Inorder();
    cout << "Size: " << tree.getSize() << endl;

    cout << "Deleting missing key (123):" << endl;
    tree.Delete(123);

    return 0;
}