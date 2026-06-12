#include <stdio.h>
#include <string.h>

static char lines[100][1024];
int i = 0;

void User_input() {
    while (i < 100)
    {
        printf(":> ");
        fgets(lines[i], sizeof(lines[i]), stdin);

        if (strcmp(lines[i], "q\n") == 0)
        {
            break;
        }

        i++;
    }
}

void save_notes() {

    if (i == 0)
    {
        printf("No notes to save\n");
        return;
    }

    FILE *file;
    file = fopen("notes.txt", "r");

    if (file == NULL)
    {
        file = fopen("notes.txt", "w");

        if (file == NULL)
        {
            printf("Error opening file\n");
            return;
        }

        for (int j = 0; j < i; j++)
        {
            fputs(lines[j], file);
        }

        fclose(file);
    }
    else
    {
        fclose(file);

        printf("File already exists appending it :))\n");

        file = fopen("notes.txt", "a");

        if (file == NULL)
        {
            printf("Error opening file\n");
            return;
        }

        for (int j = 0; j < i; j++)
        {
            fputs(lines[j], file);
        }

        fclose(file);
    }

    i = 0; // important: after saving, clear current notes
}

int main() {
    int answer;

    do
    {
        printf("\n---------- Welcome to the terminal Notepad ----------\n");
        printf("1 To start Writing\n");
        printf("2 To save the notes\n");
        printf("3 To delete the notes\n");
        printf("4 To Exit\n");
        printf("Enter your no: ");
        scanf("%d", &answer);
        getchar();

        if (answer == 1)
        {
            User_input();
        }
        else if (answer == 2)
        {
            save_notes();
        }
        else if (answer == 3)
        {
            if (remove("notes.txt") == 0)
            {
                printf("Notes deleted successfully\n");
            }
            else
            {
                printf("No notes file found\n");
            }
        }
        else if (answer == 4)
        {
            break;
        }

    } while (answer != 4);

    return 0;
}