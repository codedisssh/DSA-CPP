#include <stdio.h>
#include <stdlib.h>

struct person
{
    int id;
    char name[30];
    int age;
    int height;
    int weight;
};
struct person *p = NULL;
int n = 0;
void swap(struct person *a, struct person *b)
{
    struct person temp = *a;
    *a = *b;
    *b = temp;
}
void minHeap()
{
    for(int i=n/2-1; i>=0; i--)
    {
        int j=i;

        while(2*j+1<n)
        {
            int child=2*j+1;

            if(child+1<n && p[child+1].age<p[child].age)
                child++;

            if(p[j].age<=p[child].age)
                break;

            swap(&p[j],&p[child]);
            j=child;
        }
    }
    printf("\nMin Heap created based on age.\n");
}
void maxHeap()
{
    for(int i=n/2-1; i>=0; i--)
    {
        int j=i;

        while(2*j+1<n)
        {
            int child=2*j+1;

            if(child+1<n && p[child+1].weight>p[child].weight)
                child++;

            if(p[j].weight>=p[child].weight)
                break;

            swap(&p[j],&p[child]);
            j=child;
        }
    }

    printf("\nMax Heap created based on weight.\n");
}

void display()
{
    printf("\nID\tName\t\tAge\tHeight\tWeight\n");

    for(int i=0;i<n;i++)
        printf("%d\t%-12s\t%d\t%d\t%d\n",
    p[i].id,p[i].name,p[i].age, p[i].height,p[i].weight);
}

void insertPerson()
{
    struct person x;

    printf("\nEnter ID: ");
    scanf("%d",&x.id);

    printf("Enter Name: ");
    scanf("%s",x.name);

    printf("Enter Age: ");
    scanf("%d",&x.age);

    printf("Enter Height: ");
    scanf("%d",&x.height);

    printf("Enter Weight: ");
    scanf("%d",&x.weight);

    p=realloc(p,(n+1)*sizeof(struct person));

    p[n]=x;

    int i=n;
    n++;

    while(i>0)
    {
        int parent=(i-1)/2;

        if(p[parent].age<=p[i].age)
            break;

        swap(&p[parent],&p[i]);
        i=parent;
    }

    printf("\nPerson inserted successfully.\n");
}

void deleteOldest()
{
    if(n==0)
    {
        printf("\nNo data available.\n");
        return;
    }

    int pos=0;

    for(int i=1;i<n;i++)
    {
        if(p[i].age>p[pos].age)
            pos=i;
    }

    printf("\nDeleted oldest person: %s\n",p[pos].name);

    p[pos]=p[n-1];
    n--;

    if(n==0)
    {
        free(p);
        p=NULL;
    }
    else
        p=realloc(p,n*sizeof(struct person));
}

int main()
{
    int choice;
    FILE *fp;

    while(1)
    {
        printf("\n\nMAIN MENU (HEAP)\n");
        printf("1. Read Data\n");
        printf("2. Create a Min-heap based on age\n");
        printf("3. Create a Max-heap based on weight\n");
        printf("4. Display weight of youngest person\n");
        printf("5. Insert a new person into Min-heap\n");
        printf("6. Delete the oldest person\n");
        printf("7. Exit\n");

        printf("\nEnter option: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
            {
                struct person x;

                fp=fopen("input.txt","r");

                if(fp==NULL)
                {
                    printf("\nFile not found!\n");
                    break;
                }

                free(p);
                p=NULL;
                n=0;

                while(fscanf(fp,"%d %s %d %d %d",
                             &x.id,x.name,&x.age,
                             &x.height,&x.weight)==5)
                {
                    p=realloc(p,(n+1)*sizeof(struct person));
                    p[n]=x;
                    n++;
                }

                fclose(fp);

                printf("\nData read successfully.\n");
                display();

                break;
            }

            case 2:
                if(n==0)
                    printf("\nPlease read data first.\n");
                else
                {
                    minHeap();
                    display();
                }
                break;

            case 3:
                if(n==0)
                    printf("\nPlease read data first.\n");
                else
                {
                    maxHeap();
                    display();
                }
                break;

            case 4:
            {
                if(n==0)
                {
                    printf("\nPlease read data first.\n");
                    break;
                }

                int pos=0;

                for(int i=1;i<n;i++)
                {
                    if(p[i].age<p[pos].age)
                        pos=i;
                }

                printf("\nWeight of youngest student: %.2f kg\n",
                       p[pos].weight*0.453592);

                break;
            }

            case 5:
                if(n==0)
                    printf("\nPlease read data first.\n");
                else
                    insertPerson();
                break;

            case 6:
                deleteOldest();
                break;

            case 7:
                free(p);
                return 0;

            default:
                printf("\nInvalid option!\n");
        }
    }

    return 0;
}
