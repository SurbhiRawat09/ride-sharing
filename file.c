#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>  

#define MAX_LOCATIONS 5
#define MAX_NAME 50
#define HASH_SIZE 10

struct Ride {
    int time;  
    char pickup[MAX_NAME];
    char drop[MAX_NAME];
    int fare;  
    struct Ride *left, *right;
};

struct Driver {
    char name[MAX_NAME];
    char phone[15];
};
struct Driver* hashTable[HASH_SIZE];

struct PriorityQueue {
    struct Ride* rides[100];
    int size;
};

struct CabNode {
    char location[MAX_NAME];
    int capacity;
    char driver[MAX_NAME];
    char model[MAX_NAME];
    struct CabNode* next;
};

// GLOBAL
int graph[MAX_LOCATIONS][MAX_LOCATIONS];
char *locations[MAX_LOCATIONS] = {"Rajpur Road", "ISBT", "Clock Tower", "Railway Station", "Sahastradhara"};

// HASH FUNCTIONS
unsigned int hash(char *str) {
    unsigned int hashVal = 0;
    while (*str) hashVal = (hashVal << 5) + *str++;
    return hashVal % HASH_SIZE;
}

void insertDriver(char *name, char *phone) {
    unsigned int index = hash(name);
    struct Driver* d = (struct Driver*)malloc(sizeof(struct Driver));
    strcpy(d->name, name);
    strcpy(d->phone, phone);
    hashTable[index] = d;
}

void getDriver(char *name) {
    unsigned int index = hash(name);
    if (hashTable[index])
        printf("Driver: %s, Phone: %s\n", hashTable[index]->name, hashTable[index]->phone);
    else
        printf("Driver not found.\n");
}

// GRAPH FUNCTIONS
void initGraph() {
    // Initialize with assumed distances (in km) between locations
    int distances[MAX_LOCATIONS][MAX_LOCATIONS] = {
        {0, 5, 3, 7, 10},   // From Rajpur Road
        {5, 0, 4, 6, 12},   // From ISBT
        {3, 4, 0, 5, 8},    // From Clock Tower
        {7, 6, 5, 0, 9},    // From Railway Station
        {10, 12, 8, 9, 0}   // From Sahastradhara
    };
    for (int i = 0; i < MAX_LOCATIONS; i++)
        for (int j = 0; j < MAX_LOCATIONS; j++)
            graph[i][j] = distances[i][j];
}

void dfs(int start, int visited[]) {
    visited[start] = 1;
    printf("%s\n", locations[start]);
    for (int i = 0; i < MAX_LOCATIONS; i++)
        if (graph[start][i] != 0 && !visited[i]) dfs(i, visited);  
}

void showLocations() {
    printf("All ride locations:\n");
    int visited[MAX_LOCATIONS] = {0};
    dfs(0, visited);
}

// FLOYD-WARSHALL ALGORITHM
void floydWarshall() {
    int dist[MAX_LOCATIONS][MAX_LOCATIONS];
    
    // Initialize distance matrix, using INT_MAX for unconnected nodes if needed
    for(int i = 0; i < MAX_LOCATIONS; i++)
        for(int j = 0; j < MAX_LOCATIONS; j++)
            dist[i][j] = (graph[i][j] == 0 && i != j) ? INT_MAX : graph[i][j];
    
    for(int k = 0; k < MAX_LOCATIONS; k++)
        for(int i = 0; i < MAX_LOCATIONS; i++)
            for(int j = 0; j < MAX_LOCATIONS; j++)
                if(dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
    
    printf("Shortest distances between locations:\n");
    for(int i = 0; i < MAX_LOCATIONS; i++) {
        for(int j = 0; j < MAX_LOCATIONS; j++) {
            if(i != j && dist[i][j] != INT_MAX)  
                printf("From %s to %s: %d km\n", locations[i], locations[j], dist[i][j]);
        }
    }
}

// BST FUNCTIONS
struct Ride* insertRide(struct Ride* root, struct Ride* newRide) {
    if (!root) return newRide;
    if (newRide->time < root->time)
        root->left = insertRide(root->left, newRide);
    else
        root->right = insertRide(root->right, newRide);
    return root;
}

void inorder(struct Ride* root) {
    if (root) {
        inorder(root->left);
        printf("Time: %d, From: %s, To: %s, Fare: %d\n",
               root->time, root->pickup, root->drop, root->fare);
        inorder(root->right);
    }
}

struct Ride* searchRide(struct Ride* root, int time) {
    if (!root || root->time == time) return root;
    if (time < root->time) return searchRide(root->left, time);
    return searchRide(root->right, time);
}

struct Ride* minValueNode(struct Ride* node) {
    struct Ride* current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

struct Ride* deleteNode(struct Ride* root, int time) {
    if (root == NULL) return root;
    if (time < root->time)
        root->left = deleteNode(root->left, time);
    else if (time > root->time)
        root->right = deleteNode(root->right, time);
    else {
        if (root->left == NULL) {
            struct Ride* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Ride* temp = root->left;
            free(root);
            return temp;
        }
        struct Ride* temp = minValueNode(root->right);
        root->time = temp->time;
        strcpy(root->pickup, temp->pickup);
        strcpy(root->drop, temp->drop);
        root->fare = temp->fare;
        root->right = deleteNode(root->right, temp->time);
    }
    return root;
}

void cancelRide(struct Ride **root, int time) {
    struct Ride* found = searchRide(*root, time);
    if (found) {
        *root = deleteNode(*root, time);
        printf("Ride at time %d canceled successfully.\n", time);
    } else {
        printf("Ride not found.\n");
    }
}

// PRIORITY QUEUE FUNCTIONS
void initPriorityQueue(struct PriorityQueue *pq) {
    pq->size = 0;
}

void swap(struct Ride **a, struct Ride **b) {
    struct Ride *temp = *a;
    *a = *b;
    *b = temp;
}

void insertPQ(struct PriorityQueue *pq, struct Ride *ride) {
    int i = pq->size++;
    pq->rides[i] = ride;
    while (i != 0 && pq->rides[(i - 1) / 2]->fare > pq->rides[i]->fare) {
        swap(&pq->rides[i], &pq->rides[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void printPQ(struct PriorityQueue *pq) {
    printf("\nPriority Queue (Cheapest Rides First):\n");
    for (int i = 0; i < pq->size; i++) {
        printf("Fare: %d, From: %s, To: %s\n",
               pq->rides[i]->fare, pq->rides[i]->pickup, pq->rides[i]->drop);
    }
}

// CAB FUNCTIONS
struct CabNode* createCabs() {
    struct CabNode* head = NULL;
    struct CabNode* temp;
    char* locations[7] = {"Rajpur Road", "ISBT", "Clock Tower", "Railway Station", "Sahastradhara", "Ballupur", "Premnagar"};
    int capacities[7] = {4, 6, 4, 4, 6, 4, 4};
    char* drivers[7] = {"Amit", "Ravi", "Sohan", "Mohan", "Arjun", "Karan", "Ramesh"};
    char* models[7] = {"Sedan", "SUV", "Hatchback", "Sedan", "SUV", "Hatchback", "Sedan"};
    for (int i = 0; i < 7; i++) {
        struct CabNode* newNode = (struct CabNode*)malloc(sizeof(struct CabNode));
        strcpy(newNode->location, locations[i]);
        newNode->capacity = capacities[i];
        strcpy(newNode->driver, drivers[i]);
        strcpy(newNode->model, models[i]);
        newNode->next = NULL;
        if (!head) head = newNode;
        else temp->next = newNode;
        temp = newNode;
    }
    return head;
}

void showCabs(struct CabNode* head) {
    printf("\n--- Available Cabs ---\n");
    while (head != NULL) {
        printf("Location: %s | Capacity: %d | Driver: %s | Model: %s\n",
               head->location, head->capacity, head->driver, head->model);
        head = head->next;
    }
}

// FARE SPLIT
void splitFare(int totalFare, int persons) {
    if (persons > 0)
        printf("Each person pays: %d\n", totalFare / persons);
    else
        printf("Invalid number of persons.\n");
}

// JOB SEQUENCING
typedef struct {
    int profit;
    int deadline;
    int id;
} Job;

void jobSequencing(struct Ride* rides[], int n) {
    Job jobs[n];
    for(int i = 0; i < n; i++) {
        jobs[i].profit = rides[i]->fare;
        jobs[i].deadline = rides[i]->time % 100;  
        jobs[i].id = i;
    }
    
    // Sort by profit descending
    for(int i = 0; i < n; i++) {
        for(int j = i+1; j < n; j++) {
            if(jobs[i].profit < jobs[j].profit) {
                Job temp = jobs[i];
                jobs[i] = jobs[j];
                jobs[j] = temp;
            }
        }
    }
    
    int maxDeadline = 0;
    for(int i = 0; i < n; i++) if(jobs[i].deadline > maxDeadline) maxDeadline = jobs[i].deadline;
    
    if(maxDeadline > 100) maxDeadline = 100;  // Cap to prevent large arrays
    int slot[maxDeadline+1];
    for(int i = 0; i <= maxDeadline; i++) slot[i] = -1;
    
    for(int i = 0; i < n; i++) {
        for(int j = jobs[i].deadline; j > 0; j--) {
            if(slot[j] == -1) {
                slot[j] = i;
                break;
            }
        }
    }
    
    printf("Sequenced Jobs (Rides): ");
    for(int i = 1; i <= maxDeadline; i++) {
        if(slot[i] != -1) {
            printf("Ride ID %d (Profit: %d) ", jobs[slot[i]].id, jobs[slot[i]].profit);
        }
    }
    printf("\n");
}

// KNAPSACK ALGORITHM
int maximum(int a, int b) { return (a > b) ? a : b; }

void knapsackAlgorithm(struct Ride* rides[], int n, int capacity) {
    if(capacity > 1000) capacity = 1000;  // Cap capacity to prevent issues
    int values[n], weights[n];
    for(int i = 0; i < n; i++) {
        values[i] = rides[i]->fare;  // Fare as value
        weights[i] = rides[i]->time % 100;  // Normalize weights (e.g., 930 -> 30)
    }
    
    int K[n+1][capacity+1];
    for(int i = 0; i <= n; i++) {
        for(int w = 0; w <= capacity; w++) {
            if(i == 0 || w == 0) K[i][w] = 0;
            else if(weights[i-1] <= w)
                K[i][w] = maximum(values[i-1] + K[i-1][w-weights[i-1]], K[i-1][w]);
            else K[i][w] = K[i-1][w];
        }
    }
    
    printf("Maximum value from Knapsack: %d\n", K[n][capacity]);
}

// MAIN
int main() {
    struct Ride* rideTree = NULL;
    struct PriorityQueue pq;
    initPriorityQueue(&pq);
    initGraph();
    struct CabNode* cabList = createCabs();
    insertDriver("Amit", "9999999999");
    insertDriver("Ravi", "8888888888");
    insertDriver("Sohan", "7777777777");
    
    struct Ride* rides[7];
    int times[7] = {930, 1030, 1230, 1400, 1600, 1800, 2000};
    char* pickups[7] = {"Rajpur Road", "Clock Tower", "ISBT", "Railway Station", "Sahastradhara", "Ballupur", "Premnagar"};
    char* drops[7] = {"ISBT", "Sahastradhara", "Railway Station", "Clock Tower", "Rajpur Road", "Premnagar", "Ballupur"};
    int fares[7] = {200, 150, 100, 180, 220, 130, 160};
    
    for(int i = 0; i < 7; i++) {
        rides[i] = (struct Ride*)malloc(sizeof(struct Ride));
        rides[i]->time = times[i];
        strcpy(rides[i]->pickup, pickups[i]);
        strcpy(rides[i]->drop, drops[i]);
        rides[i]->fare = fares[i];
        rides[i]->left = rides[i]->right = NULL;
        rideTree = insertRide(rideTree, rides[i]);
        insertPQ(&pq, rides[i]);
    }
    
    int choice;
    do {
        printf("\n--- Dynamic Ride Sharing ---\n");
        printf("1. Show All Rides (Time Sorted)\n");
        printf("2. Show Cheapest Rides\n");
        printf("3. Search Ride by Time\n");
        printf("4. Show Ride Locations\n");
        printf("5. Get Driver Details\n");
        printf("6. Split Fare\n");
        printf("7. Cancel Ride\n");
        printf("8. Show All Cabs\n");
        printf("9. Shortest Paths (Floyd-Warshall)\n");
        printf("10. Job Sequencing for Rides\n");
        printf("11. Knapsack for Ride Selection\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: inorder(rideTree); break;
            case 2: printPQ(&pq); break;
            case 3: {
                int time; printf("Enter time: "); scanf("%d", &time);
                struct Ride* found = searchRide(rideTree, time);
                if(found) printf("Ride: %s to %s, Fare: %d\n", found->pickup, found->drop, found->fare);
                else printf("No ride found.\n");
                break;
            }
            case 4: showLocations(); break;
            case 5: {
                char dname[MAX_NAME]; printf("Enter driver name: "); scanf("%s", dname); getDriver(dname); break;
            }
            case 6: {
                int fare, persons; printf("Enter fare and persons: "); scanf("%d %d", &fare, &persons); splitFare(fare, persons); break;
            }
            case 7: {
                int time; printf("Enter ride time: "); scanf("%d", &time); cancelRide(&rideTree, time); break;
            }
            case 8: showCabs(cabList); break;
            case 9: floydWarshall(); break;
            case 10: jobSequencing(rides, 7); break;
            case 11: {
                int capacity; printf("Enter capacity: "); scanf("%d", &capacity); knapsackAlgorithm(rides, 7, capacity); break;
            }
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while(choice != 0);
    return 0;
}
