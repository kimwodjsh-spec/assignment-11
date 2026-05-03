#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int coef;
    int exp;
    struct Node* next;
} Node;

// create new node
Node* createNode(int coef, int exp) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->coef = coef;
    newNode->exp = exp;
    newNode->next = NULL;
    return newNode;
}

// insert node in sorted order (by exponent descending)
void insert(Node** head, int coef, int exp) {
    if (coef == 0) return;

    Node* newNode = createNode(coef, exp);

    if (*head == NULL || (*head)->exp < exp) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    Node* temp = *head;
    while (temp->next && temp->next->exp > exp) {
        temp = temp->next;
    }

    if (temp->next && temp->next->exp == exp) {
        temp->next->coef += coef;
        free(newNode);
    }
    else {
        newNode->next = temp->next;
        temp->next = newNode;
    }
}

// multiply two polynomials
Node* multiply(Node* p1, Node* p2) {
    Node* result = NULL;

    for (Node* i = p1; i != NULL; i = i->next) {
        for (Node* j = p2; j != NULL; j = j->next) {
            insert(&result, i->coef * j->coef, i->exp + j->exp);
        }
    }

    return result;
}

// print polynomial
void printPoly(Node* head) {
    Node* temp = head;
    while (temp) {
        printf("%dX^%d", temp->coef, temp->exp);
        if (temp->next) printf(" + ");
        temp = temp->next;
    }
    printf("\n");
}

// input polynomial
Node* inputPoly() {
    int n, coef, exp;
    Node* head = NULL;

    scanf("%d", &n); // number of terms
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &coef, &exp);
        insert(&head, coef, exp);
    }

    return head;
}

int main() {
    Node* p1, * p2, * result;

    // input format:
    // n
    // coef exp
    // coef exp ...
    p1 = inputPoly();
    p2 = inputPoly();

    result = multiply(p1, p2);

    printPoly(result);

    return 0;
}