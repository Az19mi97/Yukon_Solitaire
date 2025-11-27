#include<stdio.h>
#include<stdlib.h>

/**
 * Author:
 * Type: Linked Lists.
 * Refernces: https://www.geeksforgeeks.org/doubly-linked-list/
 **/

typedef struct card Card;
typedef struct node Node;

//Start på deklarering af funktioner.
void setCard(Card* CHARD, char RANK, char SUIT, int REVEALED);
struct node* makeNode();
void setNew(Node* HEAD, Node* HEAD1);
struct node* getLastRow(Node* HEAD);
struct node* nodeBySuitRank(Node* HEAD, char rank, char suit);
struct node* removeNode(Node* STATIC_H, Node* HEAD_DESTROY);
int elementAmountCounter(Node* HEAD);
struct node * getLastOne(Node * HEAD, int amountCounter);
struct node * getHead(Node * HEAD, int cnt);

struct card {
    char SUIT;          //kort symbolerne.
    char RANK;          //hele kort elementerne fra A-K.
    int REVEALED;       //0 betyder ikke afsløret. 1 betyder afsløret.
};
struct node  {
    Card CARD;
    Node* NEXT;
    Node* PREV;
    int i;
};

void setCard(Card *CHARD, char RANK, char SUIT, int REVEALED) {
    CHARD->SUIT = SUIT;
    CHARD->RANK = RANK;
    CHARD->REVEALED = REVEALED;
}

struct node *makeNode() {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->NEXT=NULL;
    newNode->PREV=NULL;
    newNode->i=0;
    return newNode;
}

void setNew(Node *HEAD, Node *HEAD1) {

    //Finde TAIL.
    while (HEAD->NEXT != NULL)HEAD = HEAD->NEXT;
    //Indsæt HEAD1 node på TAIL.
    if (HEAD->NEXT != NULL) return;
    HEAD->NEXT = HEAD1;
    HEAD1->PREV = HEAD;
    HEAD1->NEXT = NULL;
    HEAD1->i = HEAD->i + 1;
}

struct node *getLastRow(Node *HEAD) {
    Node* LAST;
    while (HEAD != NULL) {
        LAST = HEAD;
        HEAD = HEAD->NEXT;
    } return LAST;
}

struct node *nodeBySuitRank(Node *HEAD, char rank, char suit) {
    while (HEAD != NULL) {
        // Er Card fundet i list pointer til node'en der indeholder RANK og SUIT er retuneret.
        if (!(HEAD->CARD.RANK == rank & HEAD->CARD.SUIT == suit)) {
            HEAD = HEAD->NEXT;
        } else {
            return HEAD;
        }
    }   printf("Node is not found in the list - return 0\n");
    return 0;
}

struct node *getLastOne(Node *HEAD, int amountCounter) {
    Node * OnlyForNow_Temp = getLastRow(HEAD);
    for (int i = 0; i < amountCounter; ++i) OnlyForNow_Temp = OnlyForNow_Temp->PREV;
    return OnlyForNow_Temp;
}

struct node *getHead(Node *HEAD, int cnt) {
    Node * OnlyForNow_Temp = HEAD;
    for (int i = 0; i < cnt; ++i) OnlyForNow_Temp = OnlyForNow_Temp->NEXT;
    return OnlyForNow_Temp;
}

struct node *removeNode(Node *STATIC_H, Node *HEAD_DESTROY) {
    struct node *STATIC;
    STATIC = STATIC_H;
    while (STATIC_H != NULL) {
        // Tjekker listen om HEAD_DESTROY er der inde.
        if (STATIC_H != HEAD_DESTROY) {}
        else {
            if (HEAD_DESTROY->NEXT != NULL) {
                if (HEAD_DESTROY->PREV == NULL) {
                    HEAD_DESTROY->NEXT->PREV = NULL;
                    STATIC_H = HEAD_DESTROY->NEXT;
                    free(HEAD_DESTROY);
                    return STATIC_H;
                }

                if (HEAD_DESTROY->NEXT == NULL || HEAD_DESTROY->PREV == NULL) {
                } else {
                    HEAD_DESTROY->PREV->NEXT = HEAD_DESTROY->NEXT;
                    HEAD_DESTROY->NEXT->PREV = HEAD_DESTROY->PREV;
                    free(HEAD_DESTROY);
                    return STATIC;
                }
            } else {
                HEAD_DESTROY->PREV->NEXT = NULL;
                free(HEAD_DESTROY);
                return STATIC;
            }
        }
        STATIC_H = STATIC_H->NEXT;
    }
}

int elementAmountCounter(Node *HEAD) {
    int amount = 0;
    while(HEAD != NULL)
    {
        HEAD=HEAD->NEXT;
        amount++;
    }
    return amount;
}