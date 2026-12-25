#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// return values
#define SUCCESS		1
#define FAILURE		0

// size of the hash table, index = first letter % 97
#define SIZE		97
#define NAME_LEN	100
#define WORD_LEN	100

// list of file names given by the user
typedef struct file_node
{
    char name[NAME_LEN];
    int done;                    // 1 if database is already made for this file
    struct file_node *link;
}file_node;

// for every word we keep the files where it is present
typedef struct sub_node
{
    int word_count;              // how many times word came in this file
    char file_name[NAME_LEN];
    struct sub_node *link;
}sub_node;

// main node = one word
typedef struct main_node
{
    int file_count;              // in how many files the word is present
    char word[WORD_LEN];
    sub_node *sub_link;
    struct main_node *link;
}main_node;

// file list functions
int check_file(char *name);
int insert_file(file_node **head, char *name);
void check_arguments(int argc, char *argv[], file_node **head);
void free_files(file_node **head);

// database functions
void create(file_node *head, main_node *table[]);
void update(file_node **head, main_node *table[]);
void read_file(char *name, main_node *table[]);
void store_word(main_node *table[], char *word, char *file_name);
void display(main_node *table[]);
void save_database(main_node *table[], char *name);
void delete(main_node *table[]);

// search function
void search(main_node *table[], char *word);

#endif
