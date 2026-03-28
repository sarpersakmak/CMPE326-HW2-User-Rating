/**
 * Title:       hw2.c
 * Author:      Sarper Sakmak
 * ID:          14008175400
 * Section:     1
 * Assignment:  CMPE 326 Homework 2: User Rating
 * Description:
 *   - Entry point for the user rating system using a singly linked list.
 *   - STEP 1 : Read commands from standard input line by line until EOF.
 *   - STEP 2 : Parse each command (INSERT / REMOVE / RATING / AVERAGE).
 *   - STEP 3 : Execute the corresponding linked list operation.
 *   - STEP 4 : Print the result of each operation to standard output.
 *   - STEP 5 : Free all remaining heap memory before program exit.
 *
 * Compilation:
 *   gcc -Wall -Wextra -o hw1 hw1.c
 *
 * Usage:
 *   ./hw1
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 
 * Data Structure
 * Each node in the singly linked list stores:
 *   - userID  : ID of the user who gave the rating
 *   - itemID  : ID of the item being rated
 *   - rating  : numerical rating value (double)
 *   - next    : pointer to the next node in the list
  */
typedef struct Node {
    int    userID;
    int    itemID;
    double rating;
    struct Node *next;
} Node;

 
Node *head = NULL; //* Head pointer — points to the first node (NULL if the list is empty)


/* 
 * findNode
 * Traverses the linked list and returns a pointer
 * to the node matching (userID, itemID).
 * Returns NULL if no such node exists.
 */
Node *findNode(int userID, int itemID) {
    Node *cur = head;
    while (cur) {
        if (cur->userID == userID && cur->itemID == itemID)
            return cur;
        cur = cur->next;
    }
    return NULL;
}


/* 
 * insertRating
 * Handles the INSERT command:
 *   - If (userID, itemID) already exists → update rating value.
 *   - If (userID, itemID) does not exist → allocate a new node
 *     and append it to the end of the list.
 */
void insertRating(int userID, int itemID, double value) {
    Node *existing = findNode(userID, itemID);

    if (existing) {
        // Node found — update the rating value in place 
        existing->rating = value;
        printf("Customer rating (%d, %d) is updated\n", userID, itemID);
    } else {
        // Node not found — create and append a new node 
        Node *newNode    = (Node *)malloc(sizeof(Node));
        newNode->userID  = userID;
        newNode->itemID  = itemID;
        newNode->rating  = value;
        newNode->next    = NULL;

        if (!head) {
            // List is empty — new node becomes the head 
            head = newNode;
        } else {
            // Traverse to the last node and link the new node 
            Node *cur = head;
            while (cur->next) cur = cur->next;
            cur->next = newNode;
        }
        printf("Customer rating (%d, %d) is added successful\n", userID, itemID);
    }
}


/* 
 * removeRating
 * Handles the REMOVE command:
 *   - If (userID, itemID) exists → unlink the node from the
 *     list and free its memory.
 *   - If it does not exist → print "does not exit" message.
 *     (Note: "exit" is intentional per the assignment spec.)
 */
void removeRating(int userID, int itemID) {
    Node *cur  = head;
    Node *prev = NULL;

    while (cur) {
        if (cur->userID == userID && cur->itemID == itemID) {
            
            if (prev) prev->next = cur->next; // Unlink the node from the list 
            else      head       = cur->next;

            free(cur);
            printf("Customer rating (%d, %d) is removed successful\n", userID, itemID);
            return;
        }
        prev = cur;
        cur  = cur->next;
    }

    // Node was not found in the list 
    printf("Customer rating (%d, %d) does not exit\n", userID, itemID);
}


/*
 * getRating
 * Handles the RATING command:
 *   - If (userID, itemID) exists → print the stored rating.
 *   - If it does not exist     → print 0.0.
 */
void getRating(int userID, int itemID) {
    Node *n = findNode(userID, itemID);

    if (n)
        printf("Customer rating (%d, %d) is: %.1f\n", userID, itemID, n->rating);
    else
        printf("Customer rating (%d, %d) is: 0.0\n", userID, itemID);
}


/* 
 * getAverage
 * Handles the AVERAGE command:
 *   - Iterates over all nodes to find those with the given itemID.
 *   - Computes and prints the arithmetic mean of their ratings.
 *   - If no ratings exist for itemID → print 0.0.
 */
void getAverage(int itemID) {
    double sum   = 0.0;
    int    count = 0;
    Node  *cur   = head;

    while (cur) {
        if (cur->itemID == itemID) {
            sum += cur->rating;
            count++;
        }
        cur = cur->next;
    }

    if (count == 0)
        printf("Average rating (%d) is: 0.0\n", itemID);
    else
        printf("Average rating (%d) is: %.1f\n", itemID, sum / count);
}


/* 
 * main
 * STEP 1 : Read input line by line until EOF.
 * STEP 2 : Parse the command keyword from each line.
 * STEP 3 : Dispatch to the appropriate handler function.
 * STEP 4 : Free all remaining nodes before exit.
  */
int main(void) {
    char line[256];

    //STEP 1-3: Read and dispatch commands 
    while (fgets(line, sizeof(line), stdin)) {
        char   cmd[16];
        int    userID, itemID;
        double value;

        if (sscanf(line, "%15s", cmd) != 1) continue;

        if (strcmp(cmd, "INSERT") == 0) {
            if (sscanf(line, "%*s %d %d %lf", &userID, &itemID, &value) == 3)
                insertRating(userID, itemID, value);

        } else if (strcmp(cmd, "REMOVE") == 0) {
            if (sscanf(line, "%*s %d %d", &userID, &itemID) == 2)
                removeRating(userID, itemID);

        } else if (strcmp(cmd, "RATING") == 0) {
            if (sscanf(line, "%*s %d %d", &userID, &itemID) == 2)
                getRating(userID, itemID);

        } else if (strcmp(cmd, "AVERAGE") == 0) {
            if (sscanf(line, "%*s %d", &itemID) == 1)
                getAverage(itemID);
        }
    }

    //STEP 4: Free all remaining nodes to avoid memory leaks 
    Node *cur = head;
    while (cur) {
        Node *tmp = cur->next;
        free(cur);
        cur = tmp;
    }

    return 0;
}