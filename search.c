#include "inverted.h"

// search one word in the database and print the files
void search(main_node *table[], char *word)
{
    int index = tolower((unsigned char)word[0]) % SIZE;
    main_node *temp = table[index];
    sub_node *sub;

    while (temp)
    {
	if (strcmp(temp->word, word) == 0)
	{
	    printf("Word %s is present in %d file/s\n", word, temp->file_count);
	    for (sub = temp->sub_link; sub; sub = sub->link)
		printf("In file: %s %d time/s\n", sub->file_name, sub->word_count);
	    return;
	}
	temp = temp->link;
    }

    printf("Word %s is not present in the database\n", word);
}
