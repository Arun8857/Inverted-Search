#include "inverted.h"

/* make database for all the files which are not done yet */
void create(file_node *head, main_node *table[])
{
    int made = 0;

    while (head)
    {
        if (head->done == 0)
        {
            read_file(head->name, table);
            head->done = 1;
            made = 1;
            printf("Successful : Creation of DATABASE for file: %s\n", head->name);
        }
        head = head->link;
    }

    if (made == 0)
        printf("Database is already created for all the files\n");
}

/* ask a new file name, add it in file list and then make database for it */
void update(file_node **head, main_node *table[])
{
    char name[NAME_LEN];

    printf("Enter the file name to update data:");
    scanf("%99s", name);

    if (check_file(name) == SUCCESS && insert_file(head, name) == SUCCESS)
        create(*head, table);
}

// read the file word by word and store every word
void read_file(char *name, main_node *table[])
{
    FILE *fp = fopen(name, "r");
    char word[WORD_LEN];

    if (fp == NULL)
        return;

    // words are separated by space or new line
    while (fscanf(fp, "%99s", word) == 1)
        store_word(table, word, name);

    fclose(fp);
}

/* put the word in the hash table, if it is there already then only count++ */
void store_word(main_node *table[], char *word, char *file_name)
{
    int index = tolower((unsigned char)word[0]) % SIZE;
    main_node *temp = table[index], *last = NULL, *new;
    sub_node *sub, *sub_last = NULL, *new_sub;

    // search the word in the list
    while (temp)
    {
        if (strcmp(temp->word, word) == 0)
            break;
        last = temp;
        temp = temp->link;
    }

    if (temp == NULL)
    {
        // new word, so make new main node and sub node
        new = malloc(sizeof(main_node));
        new_sub = malloc(sizeof(sub_node));
        if (new == NULL || new_sub == NULL)
            return;

        strcpy(new->word, word);
        new->file_count = 1;
        new->link = NULL;
        new->sub_link = new_sub;

        strcpy(new_sub->file_name, file_name);
        new_sub->word_count = 1;
        new_sub->link = NULL;

        if (last == NULL)
            table[index] = new;
        else
            last->link = new;
        return;
    }

    // word is there, now check the file name in sub list
    sub = temp->sub_link;
    while (sub)
    {
        if (strcmp(sub->file_name, file_name) == 0)
        {
            sub->word_count++;
            return;
        }
        sub_last = sub;
        sub = sub->link;
    }

    // same word but new file
    new_sub = malloc(sizeof(sub_node));
    if (new_sub == NULL)
        return;
    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = 1;
    new_sub->link = NULL;
    sub_last->link = new_sub;
    temp->file_count++;
}

// print the full database
void display(main_node *table[])
{
    int i;
    main_node *temp;
    sub_node *sub;

    printf("[index] [word]   file_count file/s File: File_name word_count\n");
    printf("--------------------------------------------------------------\n");

    for (i = 0; i < SIZE; i++)
    {
	temp = table[i];
	while (temp)
	{
	    printf("[%d]\t[ %s ] %d file/s", i, temp->word, temp->file_count);
	    sub = temp->sub_link;
	    while (sub)
	    {
	        printf(": File : %s %d ", sub->file_name, sub->word_count);
	        sub = sub->link;
	    }
	    printf("\n");
	    temp = temp->link;
	}
    }
    printf("--------------------------------------------------------------\n");
}

/* save database in a file, format is  #:index  then  word:count:file:count:#  */
void save_database(main_node *table[], char *name)
{
    int i;
    main_node *temp;
    sub_node *sub;
    FILE *fp = fopen(name, "w");

    if (fp == NULL)
    {
        printf("Error: cannot open %s for writing\n", name);
        return;
    }

    for (i = 0; i < SIZE; i++)
    {
        if (table[i] == NULL)
            continue;

        fprintf(fp, "#:%d\n", i);
        for (temp = table[i]; temp; temp = temp->link)
        {
            fprintf(fp, "%s:%d:", temp->word, temp->file_count);
            for (sub = temp->sub_link; sub; sub = sub->link)
                fprintf(fp, "%s:%d:", sub->file_name, sub->word_count);
            fprintf(fp, "#\n");
        }
    }

    fclose(fp);
    printf("Database is saved\n");
}

void delete(main_node *table[])
{
    int i;
    main_node *temp;
    sub_node *sub;

    for (i = 0; i < SIZE; i++)
    {
        while (table[i])
        {
            temp = table[i];
            table[i] = temp->link;
            while (temp->sub_link)
            {
                sub = temp->sub_link;
                temp->sub_link = sub->link;
                free(sub);
            }
            free(temp);
        }
    }
}
