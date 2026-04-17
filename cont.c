#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_FILES 50
#define MAX_NAME 20

int *bitvector;
int n;

struct Directory {
    char filename[MAX_NAME];
    int start;
    int length;
} dir[MAX_FILES];

int filecount = 0;

void showBitVector() {
    printf("\nBit Vector:\n");
    for(int i = 0; i < n; i++)
        printf("%d ", bitvector[i]);
    printf("\n");
}

void createFile() {
    char name[MAX_NAME];
    int len;

    if(filecount >= MAX_FILES) {
        printf("Directory full!\n");
        return;
    }

    printf("\nEnter File name: ");
    scanf("%s", name);

    printf("Enter File length (blocks): ");
    scanf("%d", &len);

    if(len <= 0 || len > n) {
        printf("Invalid length!\n");
        return;
    }

    // search contiguous blocks
    for(int i = 0; i <= n - len; i++) {
        int j;
        for(j = 0; j < len; j++) {
            if(bitvector[i + j] == 1)
                break;
        }

        if(j == len) {
            for(j = 0; j < len; j++)
                bitvector[i + j] = 1;

            strcpy(dir[filecount].filename, name);
            dir[filecount].start = i;
            dir[filecount].length = len;

            filecount++;

            printf("File '%s' allocated successfully\n", name);
            printf("Start block: %d, Length: %d\n", i, len);
            return;
        }
    }

    printf("Not enough contiguous space!\n");
}

void showDir() {
    if(filecount == 0) {
        printf("Directory is empty\n");
        return;
    }

    printf("\nDirectory:\n");
    printf("File Name\tStart\tLength\n");

    for(int i = 0; i < filecount; i++) {
        printf("%s\t\t%d\t%d\n",
               dir[i].filename,
               dir[i].start,
               dir[i].length);
    }
}

void deleteFile() {
    char name[MAX_NAME];

    printf("Enter file name to delete: ");
    scanf("%s", name);

    for(int i = 0; i < filecount; i++) {
        if(strcmp(dir[i].filename, name) == 0) {

            for(int j = 0; j < dir[i].length; j++)
                bitvector[dir[i].start + j] = 0;

            for(int k = i; k < filecount - 1; k++)
                dir[k] = dir[k + 1];

            filecount--;

            printf("File '%s' deleted successfully\n", name);
            return;
        }
    }

    printf("File not found\n");
}

int main() {
    int choice;

    printf("Enter number of disk blocks: ");
    scanf("%d", &n);

    bitvector = (int*)malloc(n * sizeof(int));

    // initialize all free
    for(int i = 0; i < n; i++)
        bitvector[i] = 0;

    do {
        printf("\n--- Contiguous File Allocation ---\n");
        printf("1. Show Bit Vector\n");
        printf("2. Create File\n");
        printf("3. Show Directory\n");
        printf("4. Delete File\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: showBitVector(); break;
            case 2: createFile(); break;
            case 3: showDir(); break;
            case 4: deleteFile(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice\n");
        }

    } while(choice != 5);

    free(bitvector);
    return 0;
}
