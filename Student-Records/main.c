
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for student details
struct Student
{
    int id;
    char name[50];
    float marks;
};

// Function to add a student
void addStudent()
{
    struct Student s, temp;

    FILE *fp = fopen("students.dat", "ab+");

    if (fp == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    printf("Enter student ID: ");
    if (scanf("%d", &s.id) != 1)
    {
        printf("Invalid ID!\n");
        fclose(fp);
        return;
    }

    // Check for duplicate ID
    rewind(fp);

    while (fread(&temp, sizeof(temp), 1, fp) == 1)
    {
        if (temp.id == s.id)
        {
            printf("Student ID already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter student name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter student marks: ");
    if (scanf("%f", &s.marks) != 1 || s.marks < 0 || s.marks > 100)
    {
        printf("Enter valid marks between 0 and 100!\n");
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_END);

    if (fwrite(&s, sizeof(s), 1, fp) == 1)
        printf("Student added successfully!\n");
    else
        printf("Error saving student!\n");

    fclose(fp);
}

// Function to list all students
void listStudents()
{
    struct Student s;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    int found = 0;

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("\nID: %d\n", s.id);
        printf("Name: %s\n", s.name);
        printf("Marks: %.2f\n", s.marks);
        found = 1;
    }

    if (!found)
        printf("No records available!\n");

    fclose(fp);
}

// Function to search for a student
void searchStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("Enter student ID to search: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

// Function to delete a student
void deleteStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter student ID to delete: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        fclose(fp);
        fclose(temp);
        remove("temp.dat");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.id == id)
        {
            found = 1;
        }
        else
        {
            if (fwrite(&s, sizeof(s), 1, temp) != 1)
            {
                printf("Error writing temporary file!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.dat");
                return;
            }
        }
    }

    fclose(fp);

    if (fclose(temp) != 0)
    {
        printf("Error closing temporary file!\n");
        remove("temp.dat");
        return;
    }

    if (found)
    {
        if (remove("students.dat") != 0 ||
            rename("temp.dat", "students.dat") != 0)
        {
            printf("Error updating student records!\n");
            return;
        }

        printf("Student deleted successfully!\n");
    }
    else
    {
        remove("temp.dat");
        printf("Student not found!\n");
    }
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT RECORD SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. List Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Exiting program.\n");
            break;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                listStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 0:
                printf("Thank you for using Student Record System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
