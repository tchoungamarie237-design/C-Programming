#include <stdio.h>

#define MAX 10   // Maximum number of disks allowed
// 2D array to represent the three rods
int rods[3][MAX];

// Array to track the number of disks on each rod (top index)
int top[3] = {0, 0, 0};

int n; // Number of disks
// Function to convert rod name (A, B, C) to array index (0,1,2)

int getIndex(char rod) {
    if (rod == 'A') return 0;
    if (rod == 'B') return 1;
    return 2; // for rod 'C'
}
// Function to move a disk from one rod to another
void moveDisk(char from, char to) {
    int f = getIndex(from); // source rod index
    int t = getIndex(to);   // destination rod index

    // Move top disk from source rod to destination rod
    rods[t][top[t]] = rods[f][top[f] - 1];

    // Update the top positions
    top[t]++;
    top[f]--;
}
// Function to display the current state of the towers
void display() {
    int i, j, k;

    printf("\n");

    // Loop through each level from top to bottom
    for (i = n - 1; i >= 0; i--) {
        for (j = 0; j < 3; j++) {

            // If there is a disk at this level
            if (i < top[j]) {
                int size = rods[j][i];

                // Print spaces to center the disk
                for (k = 0; k < n - size; k++) printf(" ");

                // Print disk using '*' 
                for (k = 0; k < size * 2 - 1; k++) printf("*");

                // Print spaces after disk
                for (k = 0; k < n - size; k++) printf(" ");
            } 
            else {
                // Print rod if no disk is present
                for (k = 0; k < n - 1; k++) printf(" ");
                printf("|");
                for (k = 0; k < n - 1; k++) printf(" ");
            }

            printf("   "); // space between rods
        }
        printf("\n");
    }

    // Print base of rods
    for (j = 0; j < 3; j++) {
        for (k = 0; k < 2 * n - 1; k++) printf("-");
        printf("   ");
    }

    // Print rod labels
    printf("\n  A");
    for (k = 0; k < 2*n - 2; k++) printf(" ");
    printf("   B");
    for (k = 0; k < 2*n - 2; k++) printf(" ");
    printf("   C\n");
}


// Recursive function to solve Tower of Hanoi
void towerOfHanoi(int n, char from, char to, char aux) {

    // Base case: only one disk
    if (n == 1) {
        printf("\nMove disk 1 from rod %c to rod %c\n", from, to);

        moveDisk(from, to); // perform the move
        display();          // show updated towers
        return;
    }

    // Step 1: Move n-1 disks from source to auxiliary rod
    towerOfHanoi(n - 1, from, aux, to);

    // Step 2: Move the largest disk to destination
    printf("\nMove disk %d from rod %c to rod %c\n", n, from, to);

    moveDisk(from, to);
    display();

    // Step 3: Move n-1 disks from auxiliary to destination
    towerOfHanoi(n - 1, aux, to, from);
}


// Main function
int main() {
    int i;

    // Ask user for number of disks
    printf("Enter number of disks (max %d): ", MAX);
    scanf("%d", &n);

    // Initialize rod A with disks (largest at bottom)
    for (i = n; i >= 1; i--) {
        rods[0][top[0]++] = i;
    }

    // Display initial state
    printf("\nInitial State:\n");
    display();

    // Solve the Tower of Hanoi problem
    towerOfHanoi(n, 'A', 'C', 'B');

    return 0;
}
