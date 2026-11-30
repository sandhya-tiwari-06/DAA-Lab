#include <stdio.h>
#include <stdlib.h>

struct node {
    char ch;
    int freq;
    struct node *left, *right;
};

// Create new node
struct node* newNode(char ch, int freq) {
    struct node* temp = (struct node*)malloc(sizeof(struct node));
    temp->ch = ch;
    temp->freq = freq;
    temp->left = temp->right = NULL;
    return temp;
}

// Compare function for qsort
int cmp(const void* a, const void* b) {
    return ((struct node*)a)->freq - ((struct node*)b)->freq;
}

// Inorder traversal
void inorder(struct node* root) {
    if (root) {
        inorder(root->left);
        if (root->ch != '#') printf("%c ", root->ch);
        inorder(root->right);
    }
}

int main() {
    int n, i;
    printf("Enter number of distinct alphabets: ");
    scanf("%d", &n);
    
    struct node arr[n];
    printf("Enter alphabets: ");
    for (i = 0; i < n; i++) scanf(" %c", &arr[i].ch);
    printf("Enter frequencies: ");
    for (i = 0; i < n; i++) scanf("%d", &arr[i].freq);

    for (i = 0; i < n; i++) arr[i].left = arr[i].right = NULL;

    // Build Huffman Tree
    int size = n;
    while (size > 1) {
        qsort(arr, size, sizeof(struct node), cmp);
        struct node *l = newNode('#', arr[0].freq + arr[1].freq);
        l->left = newNode(arr[0].ch, arr[0].freq);
        l->right = newNode(arr[1].ch, arr[1].freq);
        arr[0] = *l;
        arr[1] = arr[size - 1];
        size--;
    }

    printf("In-order traversal of the tree (Huffman): ");
    inorder(&arr[0]);
    printf("\n");
    return 0;
}
