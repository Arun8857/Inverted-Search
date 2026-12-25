#include "inverted.h"

// check the file is .txt, it is there and it is not empty
int check_file(char *name)
{
    FILE *fp;
    char *dot = strrchr(name, '.');

    if (dot == NULL || strcmp(dot, ".txt") != 0)
    {
        printf("Error: %s is not a .txt file\n", name);
        return FAILURE;
    }

    fp = fopen(name, "r");
    if (fp == NULL)
    {
        printf("Error: %s is not available\n", name);
        return FAILURE;
    }

    // go to end and see the size
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
    {
        printf("Error: %s is empty\n", name);
        fclose(fp);
        return FAILURE;
    }
    fclose(fp);
    return SUCCESS;
}

// add the file name at the end of the file list
int insert_file(file_node **head, char *name)
{
    file_node *temp = *head, *new;

    // same name should not come two times
    while (temp)
    {
        if (strcmp(temp->name, name) == 0)
        {
            printf("Error: %s is repeated, not adding it\n", name);
            return FAILURE;
        }
        temp = temp->link;
    }

    new = malloc(sizeof(file_node));
    if (new == NULL)
        return FAILURE;

    strncpy(new->name, name, NAME_LEN - 1);
    new->name[NAME_LEN - 1] = '\0';
    new->done = 0;
    new->link = NULL;

    if (*head == NULL)
        *head = new;
    else
    {
        temp = *head;
        while (temp->link)
            temp = temp->link;
        temp->link = new;
    }

    printf("Successful: inserting file name : %s into file linked list\n", name);
    return SUCCESS;
}

// go through all the file names from command line
void check_arguments(int argc, char *argv[], file_node **head)
{
    int i;
    for (i = 1; i < argc; i++)
    {
        if (check_file(argv[i]) == SUCCESS)
            insert_file(head, argv[i]);
    }
}

void free_files(file_node **head)
{
    file_node *temp;
    while (*head)
    {
        temp = *head;
        *head = (*head)->link;
        free(temp);
    }
}
