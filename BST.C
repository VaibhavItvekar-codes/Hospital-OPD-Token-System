#include <stdio.h>
#include <stdlib.h>
#include "structures.h"

struct Patient *insertPatient(struct Patient *root, struct Patient p) {
    if (root == NULL) {
        struct Patient *node = malloc(sizeof(struct Patient));

        if (node == NULL) {
            printf("Memory allocation failed!\n");
            return NULL;
        }

        *node = p;
        node->left = NULL;
        node->right = NULL;

        return node;
    }

    if (p.id < root->id)
        root->left = insertPatient(root->left, p);
    else if (p.id > root->id)
        root->right = insertPatient(root->right, p);

    return root;
}

struct Patient *searchPatient(struct Patient *root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchPatient(root->left, id);

    return searchPatient(root->right, id);
}

void displayPatient(struct Patient *p) {
    printf("\n----- Patient Details -----\n");
    printf("ID    : %d\n", p->id);
    printf("Name  : %s\n", p->name);
    printf("Age   : %d\n", p->age);
    printf("Phone : %s\n", p->phone);
    printf("---------------------------\n");
}

void freePatientTree(struct Patient *root) {
    if (root == NULL)
        return;

    freePatientTree(root->left);
    freePatientTree(root->right);
    free(root);
}