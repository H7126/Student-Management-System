#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define student_name 100

typedef struct Node
{
    int id;
    char name[student_name];
    float gpa;

    int height;

    struct Node *left;
    struct Node *right;


}Node;

int readID(int *id)
{
    char input[50];
    scanf("%s", input);

    int i = 0;
    while (input[i])
    {
        if (!isdigit(input[i]))
        {
            printf("Invalid input! ID must be numbers only\n");
            return 0;
        }
        i++;
    }
    *id = atoi(input);
    return 1;
}

int readName(char name[], int size)
{
    fgets(name, size, stdin);

    int i = 0;
    while (name[i] && name[i] != '\n')
    {
        if (!isalpha(name[i]) && name[i] != ' ')
        {
            printf("Invalid input! Name must be letters only\n");
            return 0;
        }
        i++;
    }
    return 1;
}

int readGPA(float *gpa)
{
    char input[50];
    scanf("%s", input);

    int i = 0;
    int dots = 0;
    while (input[i])
    {
        if (input[i] == '.')
            dots++;
        else if (!isdigit(input[i]))
        {
            printf("Invalid input! GPA must be a number only\n");
            return 0;
        }
        if (dots > 1)
        {
            printf("Invalid input! GPA must be a number only\n");
            return 0;
        }
        i++;
    }
    *gpa = atof(input);
    return 1;
}

int max(int a,int b)
{
    if(a > b)
        return a;

    else
        return b;
}

int getheight(Node *root)
{
    if(root == NULL)
        return 0;

    else
        return root->height;
}

int getbalance(Node *root)
{
    if(root == NULL)
        return 0;

    else
        return getheight(root->left)-getheight(root->right);
}

Node *CreateNode( int id,char name[],float gpa)
{
    Node *n = malloc(sizeof(Node));
    n->id = id;
    n->gpa = gpa;
    strcpy(n->name,name);

    n->height = 1;

    n->left = NULL;
    n->right = NULL;

    return n;
}

Node *rightrotate(Node *y)
{
    Node *x = y->left;
    Node *z = x->right;

    x->right = y;
    y->left = z;

    y->height = max(getheight(y->left), getheight(y->right)) + 1;
    x->height = max(getheight(x->left), getheight(x->right)) + 1;

    return x;
}

Node *leftrotate(Node *x)
{
    Node *y = x->right;
    Node *z = y->left;

    y->left = x;
    x->right = z;

    x->height = max(getheight(x->left), getheight(x->right)) + 1;
    y->height = max(getheight(y->left), getheight(y->right)) + 1;

    return y;
}

Node *insert(Node *root,int id,char name[],float gpa)
{
    if(gpa < 0 || gpa > 4)
    {
        printf("Invalid GPA");
        return root;
    }
    if(root == NULL)
    {
        printf("Student inserted successfully\n");
        return CreateNode(id,name,gpa);
    }
    if(id < root->id)
    {
        root->left = insert(root->left,id,name,gpa);
    }
    else if(id > root->id)
    {
      root->right = insert(root->right,id,name,gpa);
    }
    else
    {
        printf("Duplicate ID is not allowed");
    }

      root->height = max(getheight(root->left),getheight(root->right)) + 1;

    int balance = getbalance(root);

    if (balance > 1 && id < root->left->id)
        return rightrotate(root);

    if (balance < -1 && id > root->right->id)
        return leftrotate(root);

    if (balance > 1 && id > root->left->id)
    {
        root->left = leftrotate(root->left);
        return rightrotate(root);
    }
    if (balance < -1 && id < root->right->id)
    {
        root->right = rightrotate(root->right);
        return leftrotate(root);
    }
    return root;
}

Node *searchID(Node *root,int id)
{
    if(root == NULL)
        return NULL;

    else if(id == root->id)
        return root;

    else if(id < root->id)
        return searchID(root->left,id);

    else
        return searchID(root->right,id);
}

int compareIgnoreCase(char a[], char b[])
{
    int i = 0;

    while (a[i] && b[i])
    {
        if (tolower(a[i]) != tolower(b[i]))
        {
            return 0;
        }
        i++;
    }

    return a[i] == b[i];
}

void searchName(Node *root,char name[],int *found)
{
    if(root == NULL)
        return;

    searchName(root->left,name,found);

    if (compareIgnoreCase(root->name, name))
    {
        printf("\nStudent Found:\n");
        printf("ID   : %d\n", root->id);
        printf("Name : %s", root->name);
        printf("GPA  : %.2f\n", root->gpa);

        *found = 1;
    }
    searchName(root->right,name,found);
}

Node *min(Node *root)
{
    while(root && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

Node *deletestudent(Node *root,int id)
{
    if(root == NULL)
        return NULL;

    if(id < root->id)
        root->left = deletestudent(root->left,id);

    else if(id > root->id)
        root->right = deletestudent(root->right,id);

    else
    {
        if(root->left == NULL || root->right == NULL)
        {
             Node *temp;

            if (root->left != NULL)
                temp = root->left;

            else
                temp = root->right;

            if (temp == NULL)
            {
                temp = root;
                root = NULL;
            }
            else
                *root = *temp;

            free(temp);
        }
        else
        {
        Node *temp = min(root->right);

        root->id = temp->id;
        strcpy(root->name,temp->name);
        root->gpa = temp->gpa;

        root->right = deletestudent(root->right,temp->id);
        }
    }

     if (root == NULL)
        return root;

    root->height = max(getheight(root->left),getheight(root->right)) + 1;

    int balance = getbalance(root);

    if (balance > 1 && getbalance(root->left) >= 0)
        return rightrotate(root);

    if (balance > 1 && getbalance(root->left) < 0)
    {
        root->left = leftrotate(root->left);
        return rightrotate(root);
    }

    if (balance < -1 && getbalance(root->right) <= 0)
        return leftrotate(root);

    if (balance < -1 && getbalance(root->right) > 0)
    {
        root->right = rightrotate(root->right);
        return leftrotate(root);
    }

    return root;
}

Node *updatestudent(Node *root)
{
    int id;

    printf("Enter student ID: ");
    if (!readID(&id))
        return root;

    Node *s=searchID(root,id);

    if(s == NULL)
    {
        printf("student not found\n");
        return root;
    }
    int choice;

    printf("\n1. update ID: \n");
    printf("2. update name: \n");
    printf("3. update GPA : \n");

    printf("Enter choice: ");
    scanf("%d",&choice);

    if(choice == 1)
    {
        int newId;

        printf("Enter new Id: ");
        if (!readID(&newId))
            return root;

        if(searchID(root,newId) != NULL)
        {
            printf("Duplicate ID not allowed\n");
            return root;
        }
        char tempname[student_name];
        float tempgpa;

        strcpy(tempname,s->name);
        tempgpa=s->gpa;

        root = deletestudent(root,id);
        root = insert(root,newId,tempname,tempgpa);
    }
    else if(choice == 2)
    {
        getchar();

        printf("Enter new Name: ");
        if (!readName(s->name, student_name))
            return root;

        printf("Name updated successfully\n");
    }
    else if(choice == 3)
    {
        float newgpa;

        printf("Enter new GPA: ");
        if (!readGPA(&newgpa))
            return root;

        if(newgpa < 0 || newgpa > 4)
        {
            printf("Invalid GPA\n");
            return root;
        }
        s->gpa = newgpa;
        printf("GPA updated successfully\n");
    }
        else
        {
            printf("Invalid choice");
        }
    return root;
}

void displaystudent(Node *root)
{
    if(root == NULL)
    {
        return ;
    }
    displaystudent(root->left);

    printf("ID  : %d\n",root->id);
    printf("Name: %s",root->name);
    printf("GPA : %.2f\n",root->gpa);
    printf("============================\n");

    displaystudent(root->right);
}

int countstudents(Node *root)
{
    if(root == NULL)
    {
        return 0;
    }

    return 1 + countstudents(root->left)+countstudents(root->right);
}

void calculategpa(Node *root, float *sum, float *min, float *max, int *count)
{
    if(root == NULL)
    {
        return ;
    }
    calculategpa(root->left,sum,min,max,count);

    *sum = *sum + root->gpa;

    if(root->gpa < *min)
        *min = root->gpa;

    if(root->gpa > *max)
        *max = root->gpa;

    (*count)++;

    calculategpa(root->right,sum,min,max,count);
}

Node *deleteall(Node *root)
{
    if (root == NULL)
        return NULL;

    root->left = deleteall(root->left);
    root->right = deleteall(root->right);

    free(root);

    return NULL;
}


int main()
{
     Node *root = NULL;

    int choice;

    while (1)
    {
        printf("\nAVL Student Management\n");
        printf("\n1. Insert Student");
        printf("\n2. Search by ID");
        printf("\n3. Search by Name");
        printf("\n4. Delete by ID");
        printf("\n5. Update Student Data");
        printf("\n6. Display All Students");
        printf("\n7. Tree Statistics");
        printf("\n8. GPA Statistics");
        printf("\n9. Delete All Students");
        printf("\n10. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        if(choice == 1)
        {
            int id;
            char name[student_name];
            float gpa;

            printf("Enter ID: ");
            if (!readID(&id))
                continue;

            getchar();

            printf("Enter Name: ");
            if (!readName(name, student_name))
                continue;

            printf("Enter GPA: ");
            if (!readGPA(&gpa))
                continue;

            root = insert(root,id,name,gpa);
        }

         else if (choice == 2)
        {
            int id;

            printf("Enter ID: ");
            if (!readID(&id))
                continue;

            Node *student = searchID(root,id);

            if (student == NULL)
            {
                printf("Student not found\n");
            }
            else
            {
                printf("ID  : %d\n",student->id);
                printf("Name: %s",student->name);
                printf("GPA : %.2f\n",student->gpa);
            }
        }

         else if (choice == 3)
        {
            char name[student_name];
            int found = 0;

            getchar();

            printf("Enter Name: ");
            fgets(name,student_name,stdin);

            searchName(root,name,&found);

            if (!found)
            {
                printf("Student not found\n");
            }
        }

        else if (choice == 4)
        {
            int id;

            printf("Enter ID to delete: ");
            if (!readID(&id))
                continue;

            if (searchID(root, id) == NULL)
            {
                printf("Student not found\n");
            }
            else
            {
                root = deletestudent(root,id);
                printf("Student deleted successfully\n");
            }
        }

         else if (choice == 5)
        {
            root = updatestudent(root);
        }

        else if (choice == 6)
        {
            displaystudent(root);
        }

         else if (choice == 7)
        {
            printf("Tree Height: %d\n",getheight(root));
            printf("Total Students: %d\n",countstudents(root));
        }

        else if (choice == 8)
        {
            float sum = 0;
            float min = 4.0;
            float max = 0.0;
            int count = 0;

            calculategpa(root, &sum, &min, &max, &count);

            if (count == 0)
            {
                printf("No students found\n");
            }
            else
            {
                printf("Minimum GPA: %.2f\n", min);
                printf("Maximum GPA: %.2f\n", max);
                printf("Average GPA: %.2f\n", sum / count);
            }
        }

        else if (choice == 9)
        {
            root = deleteall(root);
            printf("All students deleted successfully\n");
        }

         else if (choice == 10)
        {
            root = deleteall(root);
            printf("Program terminated\n");
            break;
        }

        else
        {
            printf("Invalid choice\n");
        }
    }


    return 0;
}
