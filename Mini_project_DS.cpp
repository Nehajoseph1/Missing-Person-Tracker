#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 100

// --------- ADMIN LOGIN  ------------

#define USERNAME "admin"
#define PASSWORD "1234"

int login() {
    char username[50], password[50];
    int attempts = 3;

    while(attempts > 0) {
        printf("===== ADMIN USER LOGIN =====\n");
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        if((strcmp(username, "admin") == 0 || strcmp(username, "Admin") == 0) && strcmp(password, PASSWORD) == 0) {
            printf("Login Successful, Welcome!\n");
            return 1;
        }
        else {
            attempts--;
            if(attempts > 0)
                printf("Invalid Credentials! Attempts Left: %d\n\n", attempts);
            else
                printf("Invalid Credentials! Access Denied. No Attempts Left.\n");
        }
    }

    return 0;
}

// -------------- Structure -------------------
typedef struct {
    int Complaint_No;
    char name[100];
    int age;
    char area[100];
    char date[15];   
    char status[20];
} Person;

Person persons[MAX];
int count = 0;

// ------ setting up complaint id default generation -----
int nextComplaintID = 104;   // starts after predefined 101, 102, 103

// ----- stack operation ------
int stack[MAX];
int top = -1;

void push(int Complaint_No) {
    if(top < MAX-1)
        stack[++top] = Complaint_No;
}

int pop() {
    if(top == -1)
        return -1;
    return stack[top--];
}

// ------ queue for complaint to be passed -----
int queue[MAX];
int front = -1, rear = -1;

void enqueue(int Complaint_No) {
    if(rear < MAX-1) {
        if(front == -1) front = 0;
        queue[++rear] = Complaint_No;
    }
}

int dequeue() {
    if(front == -1 || front > rear)
        return -1;
    return queue[front++];
}

// ---- use of binary tree and its three method ----
typedef struct Node {
    int Complaint_No;
    struct Node *left, *right;
} Node;

Node* root = NULL;

Node* createNode(int Complaint_No) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->Complaint_No = Complaint_No;
    newNode->left = newNode->right = NULL;
    return newNode;
}

Node* insertNode(Node* root, int Complaint_No) {
    if(root == NULL)
        return createNode(Complaint_No);

    if(Complaint_No < root->Complaint_No)
        root->left = insertNode(root->left, Complaint_No);
    else if(Complaint_No > root->Complaint_No)
        root->right = insertNode(root->right, Complaint_No);

    return root;
}

void inorder(Node* root) {
    if(root != NULL) {
        inorder(root->left);
        printf("%d ", root->Complaint_No);
        inorder(root->right);
    }
}

void preorder(Node* root) {
    if(root != NULL) {
        printf("%d ", root->Complaint_No);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root) {
    if(root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->Complaint_No);
    }
}

// ------------- validation part ------------
// --- here the correct format of the date is checked ---
int Valid_Date(char date[]) {
    if(strlen(date) != 8)
        return 0;

    for(int i = 0; i < 8; i++)
        if(!isdigit(date[i]))
            return 0;

    return 1;
}

// no empty or white space for the name
int Valid_Name(char name[]) {
    for(int i = 0; name[i] != '\0'; i++) {
        if(!isspace((unsigned char)name[i]))
            return 1;
    }
    return 0;
}

// ---- searching using both binary and linear method -----
int linearSearch(int Complaint_No) {
    for(int i = 0; i < count; i++)
        if(persons[i].Complaint_No == Complaint_No)
            return i;
    return -1;
}

int binarySearch(int Complaint_No) {
    int low = 0, high = count - 1;
    while(low <= high) {
        int mid = (low + high) / 2;
        if(persons[mid].Complaint_No == Complaint_No)
            return mid;
        else if(persons[mid].Complaint_No < Complaint_No)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// ------- sort of complaint by id,age,area,date --------
void sortByComplaint_No() {
    for(int i = 0; i < count-1; i++)
        for(int j = i+1; j < count; j++)
            if(persons[i].Complaint_No > persons[j].Complaint_No) {
                Person temp = persons[i];
                persons[i] = persons[j];
                persons[j] = temp;
            }
}

void sortByAge() {
    for(int i = 0; i < count-1; i++)
        for(int j = i+1; j < count; j++)
            if(persons[i].age > persons[j].age) {
                Person temp = persons[i];
                persons[i] = persons[j];
                persons[j] = temp;
            }

    printf("\n===== Sorted by Age (Youngest First) =====\n");
    for(int i = 0; i < count; i++) {
        printf("\n-----------------------------------\n");
        printf("Complaint No: %d\nName: %s\nAge: %d\nArea: %s\nDate: %s\nStatus: %s\n",
               persons[i].Complaint_No,
               persons[i].name,
               persons[i].age,
               persons[i].area,
               persons[i].date,
               persons[i].status);
    }
}

void SortByArea() {
    if(count == 0) {
        printf("No Records Found\n");
        return;
    }

    for(int i = 0; i < count-1; i++)
        for(int j = i+1; j < count; j++)
            if(strcmp(persons[i].area, persons[j].area) > 0) {
                Person temp = persons[i];
                persons[i] = persons[j];
                persons[j] = temp;
            }

    printf("\n===== Records Grouped By Area =====\n");

    char currentArea[100] = "";

    for(int i = 0; i < count; i++) {
        if(strcmp(currentArea, persons[i].area) != 0) {
            strcpy(currentArea, persons[i].area);
            printf("\nArea: %s\n--------------------------\n", currentArea);
        }

        printf("Complaint No: %d\nName: %s\nAge: %d\nDate: %s\nStatus: %s\n\n",
               persons[i].Complaint_No,
               persons[i].name,
               persons[i].age,
               persons[i].date,
               persons[i].status);
    }
}

void sortByDate() {
    for(int i = 0; i < count-1; i++)
        for(int j = i+1; j < count; j++)
            if(strcmp(persons[i].date, persons[j].date) < 0) {
                Person temp = persons[i];
                persons[i] = persons[j];
                persons[j] = temp;
            }

    printf("\n===== Sorted by Date (Latest First) =====\n");
    for(int i = 0; i < count; i++) {
        printf("\n-----------------------------------\n");
        printf("Complaint No: %d\nName: %s\nAge: %d\nArea: %s\nDate: %s\nStatus: %s\n",
               persons[i].Complaint_No,
               persons[i].name,
               persons[i].age,
               persons[i].area,
               persons[i].date,
               persons[i].status);
    }
}

// -------------- menu of the sorting  ----------------
void sortMenu() {
    int sortChoice;

    printf("\n===== Sort Records =====\n");
    printf("1. Sort by Age (Youngest First)\n");
    printf("2. Sort by Area (Grouped)\n");
    printf("3. Sort by Date (Latest First)\n");
    printf("4. Back to Main Menu\n");
    printf("Enter choice: ");
    scanf("%d", &sortChoice);

    switch(sortChoice) {
        case 1: sortByAge();         break;
        case 2: SortByArea(); break;
        case 3: sortByDate();        break;
        case 4: printf("Returning to Main Menu...\n"); break;
        default: printf("Invalid Choice!\n");
    }
}

// ------------display of the records ----------------
void Display_All() {
    if(count == 0) {
        printf("No Records Found\n");
        return;
    }

    for(int i = 0; i < count; i++) {
        printf("\n-----------------------------------\n");
        printf("Complaint No: %d\nName: %s\nAge: %d\nArea: %s\nDate: %s\nStatus: %s\n",
               persons[i].Complaint_No,
               persons[i].name,
               persons[i].age,
               persons[i].area,
               persons[i].date,
               persons[i].status);
    }
}

// ---------------- updating the case status ------------------
void updateStatus() {
    int compNo;
    printf("Enter Complaint Number: ");
    scanf("%d", &compNo);

    int pos = linearSearch(compNo);

    if(pos != -1) {
        getchar();
        printf("Enter New Status (UnderSearch/Found/Closed/Dropped): ");
        fgets(persons[pos].status, sizeof(persons[pos].status), stdin);
        persons[pos].status[strcspn(persons[pos].status, "\n")] = 0;
        printf("Status Updated Successfully!\n");
    } else {
        printf("Complaint Not Found!\n");
    }
}

// ---------- adding a person detail --------------
void addPerson() {

    if(count >= MAX) {
        printf("Database Full!\n");
        return;
    }

    Person p;

    
    int reservedID = nextComplaintID;
    printf("Auto Generated Complaint ID: %d\n", reservedID);

    getchar();

    printf("Enter Name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0;

    // name is not empty or whitespace-only
    if(!Valid_Name(p.name)) {
        printf("Invalid Name! Name cannot be empty or blank.\n");
        return;
    }

    printf("Enter Age: ");
    scanf("%d", &p.age);
    getchar();

    // no negative or 150 above age
    if(p.age <= 0 || p.age > 150) {
        printf("Invalid Age! Age must be between 1 and 150.\n");
        return;
    }

    printf("Enter Area: ");
    fgets(p.area, sizeof(p.area), stdin);
    p.area[strcspn(p.area, "\n")] = 0;

    printf("Enter Date (YYYYMMDD): ");
    fgets(p.date, sizeof(p.date), stdin);
    p.date[strcspn(p.date, "\n")] = 0;

    if(!Valid_Date(p.date)) {
        printf("Invalid Date Format!\n");
        return;
    }

    // customer id generation 
    p.Complaint_No = reservedID;
    nextComplaintID++;

    strcpy(p.status, "UnderSearch");

    persons[count++] = p;
    root = insertNode(root, p.Complaint_No);
    push(p.Complaint_No);
    enqueue(p.Complaint_No);

    printf("Record Added Successfully!\n");
}

// ----------- default cases -------------
void default_cases() {

    Person p1 = {101, "Rahul Sharma", 14, "Delhi",  "20240110", "UnderSearch"};
    Person p2 = {102, "Anita Verma",  17, "Mumbai", "20240115", "UnderSearch"};
    Person p3 = {103, "Karan Mehta",  12, "Delhi",  "20240120", "UnderSearch"};

    persons[count++] = p1;
    persons[count++] = p2;
    persons[count++] = p3;

    root = insertNode(root, 101);
    root = insertNode(root, 102);
    root = insertNode(root, 103);

    push(101); push(102); push(103);
    enqueue(101); enqueue(102); enqueue(103);
}

// ---------------- Main menu ------------------
int main() {

    // give login credentials
    if(!login())
        return 0;

    int choice, compNo, subChoice;

    default_cases();

    while(1) {
        printf("\n===== Missing Person Track Management System =====\n");
        printf("1.  Add Missing Person\n");
        printf("2.  Search by Complaint No (Linear)\n");
        printf("3.  Search by Complaint No (Binary)\n");
        printf("4.  Sort Records\n");
        printf("5.  Update Case Status\n");
        printf("6.  Process Investigation (Queue)\n");
        printf("7.  Undo Last Entry (Stack)\n");
        printf("8.  Display All Records\n");
        printf("9.  Display Complaint Tree\n");
        printf("10. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch(choice) {

        case 1: addPerson(); break;

        case 2:
            printf("Enter Complaint No: ");
            scanf("%d", &compNo);
            {
                int pos = linearSearch(compNo);
                if(pos != -1)
                    printf("Complaint No: %d\nName: %s\nAge: %d\nArea: %s\nDate: %s\nStatus: %s\n",
                           persons[pos].Complaint_No,
                           persons[pos].name,
                           persons[pos].age,
                           persons[pos].area,
                           persons[pos].date,
                           persons[pos].status);
                else
                    printf("Not Found!\n");
            }
            break;

        case 3:
            sortByComplaint_No();
            printf("Enter Complaint No: ");
            scanf("%d", &compNo);
            {
                int pos = binarySearch(compNo);
                // FIX: Binary search now shows full details, consistent with linear search and display all
                if(pos != -1)
                    printf("Complaint No: %d\nName: %s\nAge: %d\nArea: %s\nDate: %s\nStatus: %s\n",
                           persons[pos].Complaint_No,
                           persons[pos].name,
                           persons[pos].age,
                           persons[pos].area,
                           persons[pos].date,
                           persons[pos].status);
                else
                    printf("Not Found!\n");
            }
            break;

        case 4: sortMenu(); break;

        case 5: updateStatus(); break;

        case 6: {
            int id = dequeue();
            if(id != -1)
                printf("Processing Complaint No: %d\n", id);
            else
                printf("No Cases in Queue\n");
            break;
        }

        case 7: {
            int id = pop();
            if(id != -1) {
                int pos = linearSearch(id);
                if(pos != -1) {
                    // shifting position to fill spaces after removal
                    for(int i = pos; i < count - 1; i++) {
                        persons[i] = persons[i + 1];
                    }
                    count--;
                    printf("Last Entry Removed: Complaint No %d\n", id);
                } else {
                    printf("Record for Complaint No %d not found in database.\n", id);
                }
            } else {
                printf("Nothing to Undo\n");
            }
            break;
        }

        case 8: Display_All(); break;

        case 9:
            printf("\n1. Inorder\n2. Preorder\n3. Postorder\nEnter choice: ");
            scanf("%d", &subChoice);

            if(root == NULL) {
                printf("No Tree Data\n");
                break;
            }

            if(subChoice == 1)      inorder(root);
            else if(subChoice == 2) preorder(root);
            else if(subChoice == 3) postorder(root);
            else printf("Invalid Choice");

            printf("\n");
            break;

        case 10: exit(0);

        default: printf("Invalid Choice\n");
        }
    }
}
