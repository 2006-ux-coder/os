#include<stdio.h>
#include<stdlib.h>

struct node {
    int data;
    struct node* next;
};

struct node *start = NULL, *temp, *newnode, *temp1;

int n, m, i, no, x;
int dir[20][2];  // increased size
int a = 0;

void create() {
    start = NULL;

    for(i = 0; i < n; i++) {
        newnode = (struct node*)malloc(sizeof(struct node));
        newnode->data = -1;
        newnode->next = NULL;

        if(start == NULL)
            start = temp = newnode;
        else {
            temp->next = newnode;
            temp = newnode;
        }
    }

    // initialize directory
    for(i = 0; i < 20; i++) {
        dir[i][0] = 0;
        dir[i][1] = 0;
    }

    printf("Disk created successfully\n");
}

void allocate() {
    int count = 0, found = 0;
    temp1 = start;

    while(temp1 != NULL) {
        struct node *check = temp1;
        count = 0;

        // check contiguous free blocks
        while(check != NULL && check->data == -1 && count < m) {
            count++;
            check = check->next;
        }

        if(count == m) {
            found = 1;
            break;
        }

        temp1 = temp1->next;
    }

    if(!found) {
        printf("Contiguous blocks not available\n");
        return;
    }

    // allocate blocks
    int start_block = 1;
    struct node *t = start;
    while(t != temp1) {
        start_block++;
        t = t->next;
    }

    temp = temp1;

    temp->data = start_block;

    for(i = 1; i < m; i++) {
        temp = temp->next;
        temp->data = 0;
    }

    temp->data = -2;

    dir[a][0] = no;
    dir[a][1] = start_block;
    a++;

    printf("File allocated successfully\n");
}

void deallocate() {
    int bno = -1, j;

    for(j = 0; j < a; j++) {
        if(dir[j][0] == x) {
            bno = dir[j][1];
            dir[j][0] = 0;
            dir[j][1] = 0;
            break;
        }
    }

    if(bno == -1) {
        printf("File not found\n");
        return;
    }

    temp1 = start;
    int count = 1;

    while(count < bno) {
        temp1 = temp1->next;
        count++;
    }

    while(temp1 != NULL && temp1->data != -2) {
        temp1->data = -1;
        temp1 = temp1->next;
    }

    if(temp1 != NULL)
        temp1->data = -1;

    printf("File deallocated successfully\n");
}

void display() {
    int free = 0, used = 0;

    temp1 = start;

    while(temp1 != NULL) {
        printf("%d\t", temp1->data);

        if(temp1->data == -1)
            free++;
        else
            used++;

        temp1 = temp1->next;
    }

    printf("\nTotal allocated blocks: %d", used);
    printf("\nTotal free blocks: %d\n", free);

    printf("\nFile\tStart Block\n");
    for(i = 0; i < a; i++) {
        if(dir[i][0] != 0)
            printf("%d\t%d\n", dir[i][0], dir[i][1]);
    }
}

int main() {
    int ch;

    while(1) {
        printf("\n1. Create Disk");
        printf("\n2. Allocate File");
        printf("\n3. Deallocate File");
        printf("\n4. Display");
        printf("\n5. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1:
                printf("Enter disk size: ");
                scanf("%d", &n);
                create();
                break;

            case 2:
                printf("Enter file number: ");
                scanf("%d", &no);
                printf("Enter number of blocks: ");
                scanf("%d", &m);
                allocate();
                break;

            case 3:
                printf("Enter file number to delete: ");
                scanf("%d", &x);
                deallocate();
                break;

            case 4:
                display();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }
}
