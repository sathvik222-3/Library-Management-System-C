#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Book {
    int id;
    char title[50];
    int available;
};

struct Book books[MAX];
int bookCount = 0;

int issuedStack[MAX];
int top = -1;

int waitingQueue[MAX];
int front = 0, rear = -1;

/* ---------------- FILE HANDLING ---------------- */

void saveToFile() {
    FILE *fp = fopen("books.txt", "w");
    for (int i = 0; i < bookCount; i++)
        fprintf(fp, "%d %s %d\n", books[i].id, books[i].title, books[i].available);
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen("books.txt", "r");
    if (fp == NULL) return;

    while (fscanf(fp, "%d %s %d",
                  &books[bookCount].id,
                  books[bookCount].title,
                  &books[bookCount].available) != EOF)
        bookCount++;

    fclose(fp);
}

/* ---------------- MERGE SORT ---------------- */

void merge(int left, int mid, int right) {
    struct Book temp[MAX];
    int i = left, j = mid + 1, k = left;

    while (i <= mid && j <= right) {
        if (books[i].id < books[j].id)
            temp[k++] = books[i++];
        else
            temp[k++] = books[j++];
    }

    while (i <= mid)
        temp[k++] = books[i++];

    while (j <= right)
        temp[k++] = books[j++];

    for (i = left; i <= right; i++)
        books[i] = temp[i];
}

void mergeSort(int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(left, mid);
        mergeSort(mid + 1, right);
        merge(left, mid, right);
    }
}

/* ---------------- BINARY SEARCH ---------------- */

int binarySearch(int id) {
    int left = 0, right = bookCount - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (books[mid].id == id)
            return mid;
        else if (books[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

/* ---------------- STACK ---------------- */

void push(int id) {
    if (top < MAX - 1)
        issuedStack[++top] = id;
}

int pop() {
    if (top >= 0)
        return issuedStack[top--];
    return -1;
}

/* ---------------- QUEUE ---------------- */

void enqueue(int id) {
    if (rear < MAX - 1)
        waitingQueue[++rear] = id;
}

int dequeue() {
    if (front <= rear)
        return waitingQueue[front++];
    return -1;
}

/* ---------------- ADD BOOK ---------------- */

void addBook() {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    mergeSort(0, bookCount - 1);
    if (binarySearch(id) != -1) {
        printf("Book ID already exists!\n");
        return;
    }

    books[bookCount].id = id;

    printf("Enter Title: ");
    scanf("%s", books[bookCount].title);

    books[bookCount].available = 1;
    bookCount++;

    saveToFile();
    printf("Book Added Successfully!\n");
}

/* ---------------- DISPLAY ---------------- */

void displayBooks() {
    if (bookCount == 0) {
        printf("No Books Available!\n");
        return;
    }

    mergeSort(0, bookCount - 1);

    for (int i = 0; i < bookCount; i++) {
        printf("%d %s %s\n",
               books[i].id,
               books[i].title,
               books[i].available ? "Available" : "Issued");
    }
}

/* ---------------- ISSUE BOOK ---------------- */

void issueBook() {
    int id;
    printf("Enter Book ID to Issue: ");
    scanf("%d", &id);

    mergeSort(0, bookCount - 1);
    int index = binarySearch(id);

    if (index == -1) {
        printf("Book Not Found!\n");
        return;
    }

    if (books[index].available) {
        books[index].available = 0;
        push(id);
        saveToFile();
        printf("Book Issued Successfully!\n");
    } else {
        enqueue(id);
        printf("Book Not Available. Added to Waiting List.\n");
    }
}

/* ---------------- RETURN BOOK ---------------- */

void returnBook() {
    if (top == -1) {
        printf("No Issued Books!\n");
        return;
    }

    int id = pop();

    mergeSort(0, bookCount - 1);
    int index = binarySearch(id);

    if (index != -1)
        books[index].available = 1;

    if (front <= rear) {
        int next = dequeue();
        int nextIndex = binarySearch(next);
        if (nextIndex != -1) {
            books[nextIndex].available = 0;
            push(next);
            printf("Book given to next in waiting list.\n");
        }
    }

    saveToFile();
    printf("Book Returned Successfully!\n");
}

/* ---------------- MAIN ---------------- */

int main() {
    int choice;
    loadFromFile();

    do {
        printf("\n--- Final Library Management System ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books (Sorted)\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (choice != 5);

    return 0;
}