#include "inverted.h"

int main(int argc, char *argv[])
{
    main_node *table[SIZE];
    file_node *files = NULL;
    int choice, i;
    char ch, name[NAME_LEN], word[WORD_LEN];

    // table should be empty at start
    for (i = 0; i < SIZE; i++)
        table[i] = NULL;

    if (argc < 2)
    {
        printf("Usage: %s file1.txt file2.txt ...\n", argv[0]);
        return 1;
    }

    // check the files and make the file list
    check_arguments(argc, argv, &files);

    if (files == NULL)
    {
        printf("No valid files to work on, so closing\n");
        return 1;
    }

    do
    {
	printf("Select your choice among following options:\n");
	printf("1. Create DATABASE\n");
	printf("2. Display Database\n");
	printf("3. Update DATABASE\n");
	printf("4. Search\n");
	printf("5. Save Database\n");
	printf("Enter your choice\n");

	// if user types a letter then clear it, else loop will never stop
	if (scanf("%d", &choice) != 1)
	{
	    scanf("%*s");
	    choice = 0;
	}

	switch (choice)
	{
	    case 1:
		create(files, table);
		break;

	    case 2:
		display(table);
		break;

	    case 3:
		update(&files, table);
		break;

	    case 4:
		printf("Enter the word you want to search: ");
		scanf("%99s", word);
		search(table, word);
		break;

	    case 5:
		printf("Enter the file name to save database: ");
		scanf("%99s", name);
		save_database(table, name);
		break;

	    default:
		printf("Invalid choice, please enter 1 to 5\n");
	}

	// ask to continue
	printf("Do you want to continue ? \n");
	printf("Enter y/Y to continue and n/N to discontinue\n");
	scanf(" %c", &ch);
	while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N')
	{
	    printf("Please enter only y or n\n");
	    scanf(" %c", &ch);
	}

    } while (ch == 'y' || ch == 'Y');

    delete(table);
    free_files(&files);
    return 0;
}
