#include <stdio.h>
#include <stdlib.h>

struct Node
{
    char data;
    int freq;
    struct Node *left;
    struct Node *right;
};

struct MinHeap
{
    int size;
    int capacity;
    struct Node **array;
};

struct Node *newNode(char data, int freq)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct MinHeap *createMinHeap(int capacity)
{
    struct MinHeap *heap = (struct MinHeap *)malloc(sizeof(struct MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (struct Node **)malloc(capacity * sizeof(struct Node *));
    return heap;
}

void swapNode(struct Node **a, struct Node **b)
{
    struct Node *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(struct MinHeap *heap, int index)
{
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if(left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq)
        smallest = left;

    if(right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
        smallest = right;

    if(smallest != index)
    {
        swapNode(&heap->array[smallest], &heap->array[index]);
        minHeapify(heap, smallest);
    }
}

struct Node *extractMin(struct MinHeap *heap)
{
    struct Node *temp = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    minHeapify(heap, 0);
    return temp;
}

void insertMinHeap(struct MinHeap *heap, struct Node *node)
{
    int i = heap->size;
    heap->size++;

    while(i > 0 && node->freq < heap->array[(i - 1) / 2]->freq)
    {
        heap->array[i] = heap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    heap->array[i] = node;
}

struct Node *buildHuffmanTree(char data[], int freq[], int n)
{
    struct MinHeap *heap = createMinHeap(n);

    for(int i = 0; i < n; i++)
        insertMinHeap(heap, newNode(data[i], freq[i]));

    while(heap->size > 1)
    {
        struct Node *left = extractMin(heap);
        struct Node *right = extractMin(heap);

        struct Node *parent = newNode('$', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        insertMinHeap(heap, parent);
    }

    struct Node *root = extractMin(heap);
    free(heap->array);
    free(heap);
    return root;
}

void printCodes(struct Node *root, int code[], int top, int *totalBits, int *totalFreq)
{
    if(root->left)
    {
        code[top] = 0;
        printCodes(root->left, code, top + 1, totalBits, totalFreq);
    }

    if(root->right)
    {
        code[top] = 1;
        printCodes(root->right, code, top + 1, totalBits, totalFreq);
    }

    if(!root->left && !root->right)
    {
        printf("%-12c %-12d ", root->data, root->freq);

        for(int i = 0; i < top; i++)
            printf("%d", code[i]);

        printf("\n");

        *totalBits += root->freq * top;
        *totalFreq += root->freq;
    }
}

void freeTree(struct Node *root)
{
    if(root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main()
{
    int n;

    printf("Enter number of characters: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Number of characters must be positive.\n");
        return 1;
    }

    char *data = malloc(n * sizeof(char));
    int *freq = malloc(n * sizeof(int));

    printf("Enter characters:\n");
    for(int i = 0; i < n; i++)
        scanf(" %c", &data[i]);

    printf("Enter frequencies:\n");
    for(int i = 0; i < n; i++)
        scanf("%d", &freq[i]);

    struct Node *root = buildHuffmanTree(data, freq, n);

    int code[100];
    int totalBits = 0;
    int totalFreq = 0;

    printf("\n--- Huffman Codes ---\n");
    printf("%-12s %-12s %-15s\n", "Character", "Frequency", "Code");
    printf("------------------------------------------\n");

    printCodes(root, code, 0, &totalBits, &totalFreq);

    printf("------------------------------------------\n");
    if(totalFreq > 0)
    {
        printf("Total Bits for Encoded Data = %d bits\n", totalBits);
        printf("Fixed-length (8-bit) Data   = %d bits\n", totalFreq * 8);
        printf("Average Code Length         = %.2f bits/character\n", (double)totalBits / totalFreq);
    }
    printf("Time Complexity             = O(n log n)\n");

    freeTree(root);
    free(data);
    free(freq);

    return 0;
}
