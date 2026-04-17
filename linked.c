#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 200

typedef struct dir {
    char fname[20];
    int start;
    struct dir* next;
} NODE;

NODE *first = NULL, *last = NULL;
int n, fb, bit[MAX];

void init() {
    int i;
    printf("Enter total number of disk blocks:\n");
    scanf("%d", &n);

    fb = n;

    for(i = 0; i < n; i++)
        bit[i] = 0;   // all blocks free
}

void show_bit() {
    int i;
    for(i = 0; i < n; i++)
        printf("%d ", bit[i]);
    printf("\n");
}

void show_dir() {
    NODE *p;
    int i;

    printf("FILE\tChain\n");

    p = first;
    while(p != NULL) {
        printf("%s\t", p->fname);

        i = p->start;
        while(i != -1) {
            printf("%d->", i);
            i = bit[i];
        }
        printf("NULL\n");

        p = p->next;
    }
}

void create() {
    NODE *p;
    char fname[20];
    int i, j, nob;

    printf("Enter file name:\n");
    scanf("%s", fname);

    printf("Enter number of blocks:\n");
    scanf("%d", &nob);

    if(nob > fb) {
        printf("File creation failed\n");
        return;
    }

    // find first free block
    for(i = 0; i < n; i++) {
        if(bit[i] == 0)
            break;
    }

    p = (NODE*)malloc(sizeof(NODE));
    strcpy(p->fname, fname);
    p->start = i;
    p->next = NULL;

    if(first == NULL)
        first = p;
    else
        last->next = p;

    last = p;

    fb -= nob;

    j = i + 1;
    nob--;

    while(nob > 0 && j < n) {
        if(bit[j] == 0) {
            bit[i] = j;
            i = j;
            nob--;
        }
        j++;
    }

    bit[i] = -1;   // last block

    printf("File %s created successfully\n", fname);
}

void delete_file() {
    char fname[20];
    NODE *p, *q;
    int i, j, nob = 0;

    printf("Enter file name to delete:\n");
    scanf("%s", fname);

    p = q = first;

    while(p != NULL) {
        if(strcmp(p->fname, fname) == 0)
            break;
        q = p;
        p = p->next;
    }

    if(p == NULL) {
        printf("File not found\n");
        return;
    }

    i = p->start;

    while(i != -1) {
        nob++;
        j = i;
        i = bit[i];
        bit[j] = 0;
    }

    fb += nob;

    if(p == first)
        first = first->next;
    else if(p == last) {
        last = q;
        last->next = NULL;
    } else
        q->next = p->next;

    free(p);

    printf("File %s deleted successfully\n", fname);
}

int main() {
    int ch;

    init();

    while(1) {
        printf("\n1. Show Bit Vector\n");
        printf("2. Create File\n");
        printf("3. Show Directory\n");
        printf("4. Delete File\n");
        printf("5. Exit\n");

        printf("Enter choice:\n");
        scanf("%d", &ch);

        switch(ch) {
            case 1: show_bit(); break;
            case 2: create(); break;
            case 3: show_dir(); break;
            case 4: delete_file(); break;
            case 5: exit(0);
        }
    }
}
