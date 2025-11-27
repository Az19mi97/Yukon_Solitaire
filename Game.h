//All the tools and structs for cards and a CARD deck
#include<stdio.h>
#include<stdlib.h>

enum suit{C __attribute__((unused)),D,H,S};

typedef struct card Card;

struct card
{
    char SUIT;
    char RANK;
    int REVEALED;
};

