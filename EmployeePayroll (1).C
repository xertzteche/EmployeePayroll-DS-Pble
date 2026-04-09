#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    int ID , salary;
    char name[20] , designation[10];
    struct node *next;
} node;

typedef struct LL
{
    node *start;
} LL;

// Helper function to safely read integers and handle buffer clearing
int get_int(int *var) {
    if (scanf("%d", var) != 1) {
        printf("invalid error\n");
        // Clear the standard input buffer to prevent infinite loops
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0; // Return 0 on failure
    }
    return 1; // Return 1 on success
}

void display(LL *l)
{
    node *p;
    if(l -> start == NULL)
        printf("List is empty!");
    else
    {
        p = l -> start;
        while (p != NULL)
        {
            printf("\n\nEmployee name = %s \n Employee ID = %d \n Employee designation : %s \n Employee salary = %d",
             p -> name, p -> ID, p -> designation, p -> salary);
            p = p -> next;
        }
    }
}

int count(LL *l)
{
    node *p;
    int c = 0;
    p = l -> start;
    while (p != NULL)
    {
        c = c + 1;
        p = p -> next;
    }
    return c;
}

void insertbegin(LL *l, int ID, int salary, char name[20], char designation[20])
{
    node *newrec = (node*) malloc(sizeof(node));
    strcpy(newrec->name, name);
    newrec -> ID = ID;
    strcpy(newrec->designation, designation);
    newrec -> salary = salary;

    newrec -> next = l -> start; 
    l -> start = newrec;
}

void insertend(LL *l, int ID, int salary, char name[20], char designation[20])
{
    node *newrec, *p;
    newrec = (node*) malloc(sizeof(node));
    strcpy(newrec -> name, name);
    newrec -> ID = ID;
    strcpy(newrec -> designation, designation);
    newrec -> salary = salary;
    newrec -> next = NULL;
    if(l -> start == NULL)
        l -> start = newrec;
    else 
    {
        p = l -> start;
        while (p -> next != NULL)
            p = p -> next;
        p -> next = newrec;
    }
}   

void insertatpos(LL *l, int pos, int ID, int salary, char name[20], char designation[20])
{
    int i;
    node *newrec, *p;
    newrec = (node*) malloc(sizeof(node));
    strcpy(newrec -> name, name);
    newrec -> ID = ID;
    strcpy(newrec -> designation, designation);
    newrec -> salary = salary;
    newrec -> next = NULL;
    if(pos > count(l) + 1)
        printf("Invalid position!");
    else if(pos == 1) 
    {
        newrec -> next = l -> start;
        l -> start = newrec;
    } 
    else 
    {
        p = l -> start;
        for(i = 1; i < pos-1; i++)
            p = p -> next;
        newrec -> next = p -> next;
        p -> next = newrec;
    }
}

void deletebegin(LL *l)
{
    node *p;
    if ( l -> start == NULL)
        printf("\nDeletion not possible");
    else
    {
        p = l -> start;
        l -> start = l -> start -> next;
        free(p);
    }
}

void deleteend(LL *l)
{
    node *p, *q;
    if( l -> start == NULL)
        printf("\nDeletion not possible!");
    else if(l -> start -> next == NULL)
    {
        p = l -> start;
        l -> start = NULL;
        free(p);
    }
    else
    {
        q = l -> start;
        while(q -> next -> next != NULL)
            q = q -> next;
        p = q -> next;
        q -> next = NULL;
        free(p);
    }
}

void deleteatpos(LL *l, int pos)
{
    int i;
    node *p,  *q;
    if(pos > count(l))
        printf("\nInvalid deletion");
    else if(pos == 1)
    {
        p = l -> start;
        l -> start = l -> start -> next;
        free(p);
    }
    else
    {
        q = l -> start;
        for(i = 1; i < pos -1; i++)
            q = q -> next;
        p = q -> next;
        q -> next = p -> next;
        free(p);
    }
}

void sort(LL *l)
{
    if (l->start == NULL) {
        printf("List is empty.\n");
        return;
    }

    node *i, *j, temp;
    int choice;

    printf("\n1.Ascending\n2.Descending\nEnter choice: ");
    if (!get_int(&choice)) return;

    for(i = l -> start; i != NULL; i = i -> next)
    {
        for(j = i -> next; j != NULL; j = j -> next)
        {
            if((choice == 1 && i -> salary > j -> salary) ||
               (choice == 2 && i -> salary < j -> salary))
            {
                temp = *i;

                i -> ID = j -> ID;
                strcpy(i -> name, j -> name);
                strcpy(i -> designation, j -> designation);
                i -> salary = j -> salary;

                j -> ID = temp.ID;
                strcpy(j -> name, temp.name);
                strcpy(j -> designation, temp.designation);
                j -> salary = temp.salary;
            }
        }
    }

    printf("Sorting done.");
}

void search(LL *l)
{
    node *p = l -> start;
    int choice, id, found = 0;
    char name[20], des[20];

    printf("\n1.Search by ID\n2.Search by Name\n3.Search by Designation\nEnter choice: ");
    if (!get_int(&choice)) return;

    if(choice == 1)
    {
        printf("Enter ID: ");
        if (!get_int(&id)) return;

        while(p != NULL)
        {
            if(p -> ID == id)
            {
                printf("\nFound: %s \n%d \n%s \n%d", p -> name, p -> ID, p -> designation, p -> salary);
                found = 1;
            }
            p = p -> next;
        }
    }
    else if(choice == 2)
    {
        printf("Enter Name: ");
        scanf(" %19[^\n]", name);

        while(p != NULL)
        {
            if(strcmp(p -> name, name) == 0) //String compare
            {
                printf("\nFound: %s \n%d \n%s \n%d", p->name, p->ID, p->designation, p->salary);
                found = 1;
            }
            p = p -> next;
        }
    }
    else if(choice == 3)
    {
        printf("Enter Designation: ");
        scanf(" %19[^\n]", des);

        while(p != NULL)
        {
            if(strcmp(p->designation, des) == 0)
            {
                printf("\nFound: %s \n%d \n%s \n%d", p->name, p->ID, p->designation, p->salary);
                found = 1;
            }
            p = p -> next;
        }
    }

    if(!found)
        printf("\nEmployee not found!");
}

void avgsalary(LL *l)
{
    if (l->start == NULL) {
        printf("\nList is empty.");
        return;
    }

    node *p = l -> start;
    long total_salary = 0; //long because salary can be large
    int employeecount = 0;

    while (p != NULL)
    {
        total_salary += p -> salary; //add salary to total
        employeecount++;
        p = p -> next;
    }

    float avg = (float)total_salary / employeecount; //typecast to float for decimal
    printf("\nAverage Salary of %d employees: %.2f", employeecount, avg);
}

int main()
{
    int ch;
    LL l;
    int ID, salary;
    char name[20], designation[10];
    l.start = NULL;
    
    while (1)
    {
        printf("\n Menu: \n 1 - Insert at beginning \n 2 - Insert at end \n 3 - Insert at position \n 4 - Delete at beginning \n 5 - Delete at end \n 6 - Delete at position \n 7 - Sort \n 8 - Search \n 9 - Average Salary \n 10 - Display \n 11 - Exit \n Enter choice:  ");
        
        if (!get_int(&ch)) continue;

        if(ch == 11) break;
        
        switch(ch)
        {
            case 1:
                {
                    printf("Enter employee name: \n");
                    scanf(" %19[^\n]", name);
                    printf("Enter employee ID : \n");
                    if (!get_int(&ID)) break;
                    printf("Enter employee designation: \n");
                    scanf(" %9[^\n]", designation);
                    printf("Enter employee salary: \n");
                    if (!get_int(&salary)) break;
                    insertbegin(&l, ID, salary, name, designation);
                } break;
            case 2:
                {
                    printf("Enter employee name: \n");
                    scanf(" %19[^\n]", name);
                    printf("Enter employee ID : \n");
                    if (!get_int(&ID)) break;
                    printf("Enter employee designation: \n");
                    scanf(" %9[^\n]", designation);
                    printf("Enter employee salary: \n");
                    if (!get_int(&salary)) break;
                    insertend(&l, ID, salary, name, designation);
                } break;
            case 3:
                {
                    int pos;
                    printf("Enter position: \n");
                    if (!get_int(&pos)) break;
                    printf("Enter employee name: \n");
                    scanf(" %19[^\n]", name);
                    printf("Enter employee ID : \n");
                    if (!get_int(&ID)) break;
                    printf("Enter employee designation: \n");
                    scanf(" %9[^\n]", designation);
                    printf("Enter employee salary: \n");
                    if (!get_int(&salary)) break;
                    insertatpos(&l, pos, ID, salary, name, designation);
                } break;
            case 4:
                {
                    deletebegin(&l);
                } break;
            case 5:
                {
                    deleteend(&l);
                } break;
            case 6:
                {
                    int pos;
                    printf("Enter position: \n");
                    if (!get_int(&pos)) break;
                    deleteatpos(&l, pos);
                } break;
            case 7:
                {
                    sort(&l);
                } break;
            case 8:
                {
                    search(&l);
                } break;
            case 9:
                {
                    avgsalary(&l);
                } break;
            case 10:
                {
                    display(&l);
                } break;
            default:
                printf("invalid error\n");
                break;
        }
    }
    return 0;
}