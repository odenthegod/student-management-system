    #include <stdio.h>
    #include <string.h>

    struct stud_management
    {
        char name[50];
        int roll_no;
        int marks;
    };
    #define max_students 100
    // structure to take one student data
    struct stud_management input_student()
    {
        struct stud_management s;
        printf("name:\n");
        fgets(s.name, sizeof(s.name), stdin);
        // we are using this shitty loop to clean \n stuff as getchar is not strong enough
        // tihs size_t i didnt knew from start learnt while coding this damn code
        // this is holding string's length here
        size_t len = strlen(s.name);
        if (len > 0 && s.name[len - 1] == '\n')
        {
            s.name[len - 1] = '\0';
        }
        printf("marks:\n");
        scanf("%d", &s.marks);
        getchar();
        printf("roll_no:\n");
        scanf("%d", &s.roll_no);
        getchar();
        printf("record added!!...\n");
        return s;
    };

    void display_stud(struct stud_management s)
    {
        printf("Name: %s\n", s.name);
        printf("Roll Number: %d\n", s.roll_no);
        printf("Marks: %d\n", s.marks);
    }

    int main()
    {
        struct stud_management students[max_students];
        // everywhere to summon function we will call it from "students"
        int student_count = 0;
        printf("\tWelcome to student Management\t\n");
        printf("1.Add student details\n");
        printf("2.Display student\n");
        printf("3.search by roll number\n");
        printf("4.Update or delete a record\n");
        printf("5.store/retrieve data\n");
        printf("6.Exit\n");
        struct stud_management student;
        while (1)
        {
            int ch;
            printf("enter the choice you wanna go for\n");
            scanf("%d", &ch);
            getchar(); // clears the newline after scanf that is \n
            if (ch < 0 || ch > 6)
            {
                printf("enter the number in the given range\n");
            }
            else
            {
                if (ch == 1)
                {
                    if (student_count >= max_students)
                    {
                        printf("max student reached\n");
                    }
                    else
                    {
                        printf("now provide the detailed about the student you wanna add\n");
                        students[student_count++] = input_student();
                    }
                }
                else if (ch == 2)
                {
                    if (student_count == 0)
                    {
                        printf("Nothing to display.\n");
                    }
                    else
                    {
                        printf("display all students...(it was tough)\n");
                        for (int i = 0; i < student_count; i++)
                        {
                            display_stud(students[i]);
                        }
                    }
                }
                else if (ch == 6)
                {
                    printf("closing the program...\n");
                    break;
                }
                else if (ch == 3)
                {
                    printf("enter the roll no of the student you wanna look for\n");
                    int found = 0;
                    int roll_find;
                    scanf("%d", &roll_find);
                    for (int i = 0; i < student_count; i++)
                    {
                        if (students[i].roll_no == roll_find)
                        {
                            printf("record found!!!\n");
                            printf("name:%s\n", students[i].name);
                            printf("marks:%d\n", students[i].marks);
                            printf("roll no:%d\n", students[i].roll_no);
                            found = 1;
                            break;
                        }
                    }
                    if (!found)
                    {
                        printf(" no data found!\n");
                    }
                }
                else if (ch == 4)
                {
                    printf("if you wanna update then 'y' or 'Y' else it's delete record\n");
                    char choice;
                    scanf("%c", &choice);
                    getchar(); // consume newline after choice input

                    if (choice == 'y' || choice == 'Y')
                    {
                        int roll;
                        printf("enter the roll number of the student you want to update:\n");
                        scanf("%d", &roll);
                        getchar(); // clear newline from input buffer

                        int student_index = -1;
                        // find student by roll number
                        for (int i = 0; i < student_count; i++)
                        {
                            if (students[i].roll_no == roll)
                            {
                                student_index = i;
                                break;
                            }
                        }
                        if (student_index == -1)
                        {
                            printf("no records found for that roll number and stop doing this bruh\n");
                        }
                        else
                        {
                            printf("enter new details for the student:\n");
                            // overwrite entire student record by calling input_student()
                            students[student_index] = input_student();
                            printf("record updated successfully.\n");
                        }
                    }
                    else
                    {
                        int roll;
                        printf("enter the rollno of student whom you wanna erase\n");
                        scanf("%d", &roll);
                        getchar();

                        int student_index = -1;
                        // getting the index to delete
                        for (int i = 0; i < student_count; i++)
                        {
                            if (students[i].roll_no == roll)
                            {
                                student_index = i; // now i has the index for that bastard
                                break;
                            }
                        }
                        if (student_index == -1)
                        {
                            printf("no such student with the roll num you gave as input\n");
                        }
                        else
                        {
                            // since we cant delete anything directly we will overwrite the records by shifting previous one to the current one
                            for (int i = student_index; i < student_count - 1; i++)
                            {
                                students[i] = students[i + 1];
                            }
                            student_count--;
                            printf("record deleted\n");
                            // finally got past it
                        }
                    }
                }
                else if (ch == 5)
                {
                    printf("STILL WORKING TO ADD THIS FEATURE SOON...\n");
                }
            }
        }

        return 0;
    }
