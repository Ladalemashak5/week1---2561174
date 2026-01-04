#include<stdio.h>
#include<conio.h>
#include<stdlib.h>
#include<string.h>
struct product
{
    int id;
    char name[30];
    int qty;
    double price;
    double total;
};
void addproduct();
void displayproduct();
void searchproduct();

int main()
{
    int choice;
    do
    {
        printf("\n------Product menu-------");
        printf("1.Add product\n");
        printf("2.display products\n");
        printf("3.search Product by ID\n");
        printf("4.Exit \n");
        printf("Enter your choice:");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            addproduct();
            break;
        case 2:
            displayproduct();
            break;
        case 3:
            searchproduct();
            break;
        case 4:
            printf("Existing program");
            break;
        default:
            printf("invalid choice\n");
        }
    } while(choice!=4);
}

/*function to add product*/
void addproduct()

{
    struct product p;
    FILE *fp;
    int n,i;

    /* STEP 1: Write product details into file */
    fp = fopen("product.dat", "ab");
    if (fp == NULL)
    {
        printf("File cannot be opened!");
        return;
    }

    printf("Enter details of number products\n");
    scanf("%d",&n);

    for (i =0; i < n; i++)
    {
        printf("\nProduct %d\n", i + 1);

        printf("Enter Product ID: ");
        scanf("%d", &p.id);

        printf("Enter Product Name: ");
        scanf("%s", p.name);

        printf("Enter Quantity: ");
        scanf("%d", &p.qty);

        printf("Enter Price: ");
        scanf("%lf", &p.price);

        p.total = p.qty * p.price;

        fwrite(&p, sizeof(p), 1, fp);
    }
    fclose(fp);
}

/* STEP 2: Read and display product details */
void displayproduct()
{
    struct product p;
    FILE *fp;
    double grandTotal=0;

    fp=fopen("product.dat","rb");
    if(fp==NULL)
    {
        printf("No records found\n");
        return;
    }
    printf("\n\nProduct Details\n");
    printf("ID\tName\tQty\tPrice\tTotal\n");
    printf("--------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp)==1)
    {
        printf("%d\t%s\t%d\t%lf\t%lf\n",
               p.id, p.name, p.qty, p.price, p.total);
        grandTotal += p.total;
    }

    printf("--------------------------------------------\n");
    printf("Grand Total = %lf\n", grandTotal);
    fclose(fp);
    
    }
    /* STEP 3: Search product */
    void searchproduct()
    {
        struct product p;
        int searchId, found = 0;
        FILE *fp; 
        printf("\nEnter Product ID to search: ");
        scanf("%d", &searchId);

        fp = fopen("product.dat", "w");
        if (fp == NULL)
        {
            printf("File cannot be opened\n");
            return;
        }

        while (fread(&p, sizeof(p), 1, fp)==1)
        {
            if (p.id == searchId)
            {
                printf("\nProduct Found!\n");
                printf("ID: %d\n", p.id);
                printf("Name: %s\n", p.name);
                printf("Quantity: %d\n", p.qty);
                printf("Price: %lf\n", p.price);
                printf("Total: %lf\n", p.total);
                found = 1;
                break;
            }
        }
        if (!found)
        {
            printf("\nProduct Not Found!");
        }
        fclose(fp);
        getch();
    }