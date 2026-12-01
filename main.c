#include <stdio.h>
#include <string.h>

struct Book
{
    int id;
    char name[50];
    int copies;
};

struct Member
{
    int id;
    char name[50];
};

struct Issue
{
    int bookId;
    int memberId;
    char dueDate[15];
    int returned;
};

int checkBook(int id)
{
    struct Book b;
    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL) return 0;

    while (fread(&b, sizeof(b), 1, fp))
    {
        if (b.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int checkMember(int id)
{
    struct Member m;
    FILE *fp = fopen("members.dat", "rb");

    if (fp == NULL) return 0;

    while (fread(&m, sizeof(m), 1, fp))
    {
        if (m.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void addBook()
{
    struct Book b;
    FILE *fp = fopen("books.dat", "ab");

    if (fp == NULL) return;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    if (checkBook(b.id))
    {
        printf("Book ID already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Book Name: ");
    scanf(" %49[^\n]", b.name);

    printf("Enter Copies: ");
    scanf("%d", &b.copies);

    if (b.copies <= 0)
    {
        printf("Invalid number of copies!\n");
        fclose(fp);
        return;
    }

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book Added Successfully!\n");
}

void addMember()
{
    struct Member m;
    FILE *fp = fopen("members.dat", "ab");

    if (fp == NULL) return;

    printf("Enter Member ID: ");
    scanf("%d", &m.id);

    if (checkMember(m.id))
    {
        printf("Member ID already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Member Name: ");
    scanf(" %49[^\n]", m.name);

    fwrite(&m, sizeof(m), 1, fp);
    fclose(fp);

    printf("Member Added Successfully!\n");
}

void issueBook()
{
    struct Book b;
    struct Issue i;
    FILE *fp, *f;

    printf("Enter Book ID: ");
    scanf("%d", &i.bookId);

    printf("Enter Member ID: ");
    scanf("%d", &i.memberId);

    if (!checkBook(i.bookId) || !checkMember(i.memberId))
    {
        printf("Invalid Book or Member ID!\n");
        return;
    }

    fp = fopen("books.dat", "rb+");
    if (fp == NULL) return;

    while (fread(&b, sizeof(b), 1, fp))
    {
        if (b.id == i.bookId)
        {
            if (b.copies <= 0)
            {
                printf("Book Not Available!\n");
                fclose(fp);
                return;
            }

            b.copies--;
            fseek(fp, -(long)sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
            break;
        }
    }
    fclose(fp);

    printf("Enter Due Date (DD-MM-YYYY): ");
    scanf("%14s", i.dueDate);

    i.returned = 0;

    f = fopen("issues.dat", "ab");
    if (f == NULL) return;

    fwrite(&i, sizeof(i), 1, f);
    fclose(f);

    printf("Book Issued Successfully!\n");
}

void returnBook()
{
    struct Issue i;
    struct Book b;
    int bookId, memberId, found = 0;

    FILE *fp = fopen("issues.dat", "rb+");

    if (fp == NULL)
    {
        printf("No issue records found!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &bookId);

    printf("Enter Member ID: ");
    scanf("%d", &memberId);

    while (fread(&i, sizeof(i), 1, fp))
    {
        if (i.bookId == bookId &&
            i.memberId == memberId &&
            i.returned == 0)
        {
            i.returned = 1;

            fseek(fp, -(long)sizeof(i), SEEK_CUR);
            fwrite(&i, sizeof(i), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
    {
        FILE *f = fopen("books.dat", "rb+");

        if (f != NULL)
        {
            while (fread(&b, sizeof(b), 1, f))
            {
                if (b.id == bookId)
                {
                    b.copies++;

                    fseek(f, -(long)sizeof(b), SEEK_CUR);
                    fwrite(&b, sizeof(b), 1, f);
                    break;
                }
            }
            fclose(f);
        }

        printf("Book Returned Successfully!\n");
    }
    else
    {
        printf("Issue Record Not Found!\n");
    }
}

void displayIssues()
{
    struct Issue i;
    FILE *fp = fopen("issues.dat", "rb");

    if (fp == NULL)
    {
        printf("No Records Found!\n");
        return;
    }

    printf("\nBook ID\\tMember ID\\tDue Date\\tStatus\n");

    while (fread(&i, sizeof(i), 1, fp))
    {
        printf("%d\\t%d\\t\\t%s\\t%s\n",
               i.bookId, i.memberId, i.dueDate,
               i.returned ? "Returned" : "Issued");
    }

    fclose(fp);
}

int main()
{
    int choice;

    do
    {
        printf("\n--- LIBRARY MANAGEMENT SYSTEM ---\n");
        printf("1. Add Book\n");
        printf("2. Add Member\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Display Issue Records\n");
        printf("6. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: addBook(); break;
            case 2: addMember(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: displayIssues(); break;
            case 6: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}
