#include <iostream>
#include <vector>
#include <ctime>
#include <algorithm>
using namespace std;

#define DISPLAY_LIMIT 20

// --------------------------------------
// Bubble Sort
// --------------------------------------
void bubbleSort(vector<int> &arr) {
    int n = arr.size();
    for(int i = 0; i < n-1; i++)
        for(int j = 0; j < n-i-1; j++)
            if(arr[j] > arr[j+1])
                swap(arr[j], arr[j+1]);
}

// --------------------------------------
// Insertion Sort
// --------------------------------------
void insertionSort(vector<int> &arr) {
    int n = arr.size();
    for(int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i-1;
        while(j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

// --------------------------------------
// Heap Sort (max heap)
// --------------------------------------
void heapify(vector<int> &arr, int n, int i) {
    int largest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    if(l < n && arr[l] > arr[largest]) largest = l;
    if(r < n && arr[r] > arr[largest]) largest = r;

    if(largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int> &arr) {
    int n = arr.size();
    for(int i = n/2 - 1; i >= 0; i--) heapify(arr, n, i);

    for(int i = n-1; i >= 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// --------------------------------------
// AVL Tree for sorting
// --------------------------------------
struct Node {
    int key;
    Node *left, *right;
    int height;
};

int height(Node* N) {
    return N ? N->height : 0;
}

int getBalance(Node* N) {
    return N ? height(N->left) - height(N->right) : 0;
}

Node* newNode(int key) {
    Node* node = new Node();
    node->key = key;
    node->left = node->right = nullptr;
    node->height = 1;
    return node;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

Node* insertNode(Node* node, int key) {
    if(!node) return newNode(key);

    if(key < node->key)
        node->left = insertNode(node->left, key);
    else if(key > node->key)
        node->right = insertNode(node->right, key);
    else 
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if(balance > 1 && key < node->left->key) return rightRotate(node);
    if(balance < -1 && key > node->right->key) return leftRotate(node);
    if(balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if(balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

void inorder(Node* root, vector<int> &arr) {
    if(!root) return;
    inorder(root->left, arr);
    arr.push_back(root->key);
    inorder(root->right, arr);
}

// --------------------------------------
// Main
// --------------------------------------
int main() {
    int n;
    cout << "Enter number of elements (n >= 10000): ";
    cin >> n;

    if(n < 10000) {
        cout << "n must be at least 10000!" << endl;
        return 0;
    }

    vector<int> arr(n), backup(n);
    cout << "Enter " << n << " integers:\n";
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
        backup[i] = arr[i];
    }

    double t_bubble, t_insert, t_heap, t_avl;
    clock_t start, end;

    // Bubble Sort
    arr = backup;
    start = clock();
    bubbleSort(arr);
    end = clock();
    t_bubble = double(end - start) / CLOCKS_PER_SEC;

    // Insertion Sort
    arr = backup;
    start = clock();
    insertionSort(arr);
    end = clock();
    t_insert = double(end - start) / CLOCKS_PER_SEC;

    // Heap Sort
    arr = backup;
    start = clock();
    heapSort(arr);
    end = clock();
    t_heap = double(end - start) / CLOCKS_PER_SEC;

    // AVL Tree Sort
    Node* root = nullptr;
    start = clock();
    for(int x : backup) root = insertNode(root, x);
    vector<int> sortedAVL;
    inorder(root, sortedAVL);
    end = clock();
    t_avl = double(end - start) / CLOCKS_PER_SEC;

    // Comparison Output
    cout << "\n--- CPU TIME COMPARISON ---\n";
    cout << "Bubble Sort      : " << t_bubble << " sec\n";
    cout << "Insertion Sort   : " << t_insert << " sec\n";
    cout << "Heap Sort        : " << t_heap << " sec\n";
    cout << "AVL Tree Sort    : " << t_avl << " sec\n";

    return 0;
}
