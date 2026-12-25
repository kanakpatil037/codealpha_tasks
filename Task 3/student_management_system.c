
#include <stdio.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    int age;
    float marks;
};

// Save student records
void saveStudents(struct Student s[], int count)
{
    FILE *fp = fopen("students.dat", "wb");

    if(fp == NULL)
    {
        printf("Error saving records!\n");
        return;
    }

    fwrite(s, sizeof(struct Student), count, fp);
    fclose(fp);
}

// Load student records
int loadStudents(struct Student s[])
{
    FILE *fp = fopen("students.dat", "rb");

    if(fp == NULL)
        return 0;

    int count = fread(s, sizeof(struct Student), 100, fp);

    fclose(fp);
    return count;
}

// Check duplicate student ID
int checkID(struct Student s[], int count, int id)
{
    for(int i = 0; i < count; i++)
    {
        if(s[i].id == id)
            return 1;
    }

    return 0;
}

int main()
{
    struct Student s[100];
    int count = loadStudents(s);
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Delete Student\n");
        printf("3. Update Student\n");
        printf("4. Search Student\n");
        printf("5. Display Students\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            // ADD STUDENT
            case 1:
            {
                if(count >= 100)
                {
                    printf("Student limit reached!\n");
                    break;
                }

                printf("Enter Student ID: ");
                scanf("%d", &s[count].id);

                if(checkID(s, count, s[count].id))
                {
                    printf("Student ID already exists!\n");
                    break;
                }

                printf("Enter Student Name: ");
                scanf(" %[^\n]", s[count].name);

                printf("Enter Student Age: ");
                scanf("%d", &s[count].age);

                printf("Enter Student Marks: ");
                scanf("%f", &s[count].marks);

                if(s[count].age <= 0 ||
                   s[count].marks < 0 ||
                   s[count].marks > 100)
                {
                    printf("Invalid age or marks!\n");
                    break;
                }

                count++;

                saveStudents(s, count);

                printf("\nStudent added successfully!\n");
                break;
            }

            // DELETE STUDENT
            case 2:
            {
                int deleteID, found = 0;

                printf("Enter Student ID to delete: ");
                scanf("%d", &deleteID);

                for(int i = 0; i < count; i++)
                {
                    if(s[i].id == deleteID)
                    {
                        for(int j = i; j < count - 1; j++)
                        {
                            s[j] = s[j + 1];
                        }

                        count--;
                        saveStudents(s, count);

                        printf("Student deleted successfully!\n");
                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Student not found!\n");

                break;
            }

            // UPDATE STUDENT
            case 3:
            {
                int updateID, found = 0;

                printf("Enter Student ID to update: ");
                scanf("%d", &updateID);

                for(int i = 0; i < count; i++)
                {
                    if(s[i].id == updateID)
                    {
                        printf("Enter New Name: ");
                        scanf(" %[^\n]", s[i].name);

                        printf("Enter New Age: ");
                        scanf("%d", &s[i].age);

                        printf("Enter New Marks: ");
                        scanf("%f", &s[i].marks);

                        if(s[i].age <= 0 ||
                           s[i].marks < 0 ||
                           s[i].marks > 100)
                        {
                            printf("Invalid age or marks!\n");
                            break;
                        }

                        saveStudents(s, count);

                        printf("Student updated successfully!\n");
                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Student not found or invalid details!\n");

                break;
            }

            // SEARCH STUDENT
            case 4:
            {
                int searchID, found = 0;

                printf("Enter Student ID to search: ");
                scanf("%d", &searchID);

                for(int i = 0; i < count; i++)
                {
                    if(s[i].id == searchID)
                    {
                        printf("\nStudent Found!\n");
                        printf("ID: %d\n", s[i].id);
                        printf("Name: %s\n", s[i].name);
                        printf("Age: %d\n", s[i].age);
                        printf("Marks: %.2f\n", s[i].marks);

                        found = 1;
                        break;
                    }
                }

                if(!found)
                    printf("Student not found!\n");

                break;
            }

            // DISPLAY STUDENTS
            case 5:
            {
                if(count == 0)
                {
                    printf("No student records found!\n");
                }
                else
                {
                    printf("\n===== STUDENT RECORDS =====\n");

                    for(int i = 0; i < count; i++)
                    {
                        printf("\nStudent ID: %d", s[i].id);
                        printf("\nName: %s", s[i].name);
                        printf("\nAge: %d", s[i].age);
                        printf("\nMarks: %.2f\n", s[i].marks);
                    }
                }

                break;
            }

            // EXIT
            case 6:
                printf("Thank you for using Student Management System!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 6);

    return 0;
}
