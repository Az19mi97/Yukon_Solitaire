#include "LinkedLists.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

//Deklarationer
void controller();
void functionDistStart(Node * mainOfCardDeck, Node ** c1, Node ** c2, Node ** c3 , Node ** c4 , Node ** c5 , Node ** c6 , Node ** c7);
void functionHiddenCardsMatching(Node ** c2, Node ** c3, Node ** c4, Node ** c5, Node ** c6, Node ** c7);
void hiddenCardFunction(Node ** HEAD, int amountOfHiddenCards);
Node* functionMixCardDeck(Node* HEAD);
Node ** stackPicker(char stack1, char stack2, Node ** c1, Node ** c2, Node ** c3, Node ** c4, Node ** c5, Node ** c6, Node ** c7, Node ** sC, Node ** sD, Node ** sH, Node ** sS);
int moveToSuitStack(Node ** placingTheMainCardNode, Node ** suitStack);
int placingToSubStack(Node ** subHead, Node ** moveStack);
int getColorOfCard(Card card);
int getIndexOfRank(char rank);
int functionForCheckingSuits(char suit);
int functionForCheckingRanks(char rank);
int functionCommandValidater(char * command);
void setUpOfGameBoard(Node * cardMainDeck, Node ** c1, Node ** c2, Node ** c3, Node ** c4, Node ** c5, Node ** c6, Node ** c7, Node ** sC, Node ** sD, Node ** sH, Node ** sS);
void currentBoardPrint(Node * c1, Node * c2, Node * c3, Node * c4, Node * c5, Node * c6, Node * c7, Node * sC, Node * sD, Node * sH, Node * sS);
struct node* createCardBoardDeck();

//Hovedfunktion
int main() {
    controller();
    return 0;
}

//Spillet kontroller.
void controller(){
    int mixing = 0;
    int notImplementedComand = 0;
    int wrongCommandAction = 0;
    char command[2];
    char gameCommand[9];

    while (1) {
        printf("Enter a Command: \n");
        scanf("%s", &command);
        int i = 0;
        while (command[i] != '\0') {
            char ch;
            ch = command[i];
            command[i] = (char) toupper(ch);
            i++;
        }
        Node * cardsHeadOfDeck;
        cardsHeadOfDeck = mixing == 0 ? createCardBoardDeck() : functionMixCardDeck(createCardBoardDeck());
        if (strcmp(command, "SW") != 0) {
            if (!strcmp(command, "SR")) {
                mixing = 1;
            } else if (!strcmp(command, "QQ")) break;
            else {
                if (strcmp(command, "P") != 0) continue;

                static Node *c1;
                static Node *c2;
                static Node *c3;
                static Node *c4;
                static Node *c5;
                static Node *c6;
                static Node *c7;
                static Node *sC;
                static Node *sD;
                static Node *sH;
                static Node *sS;

                setUpOfGameBoard(cardsHeadOfDeck, &c1, &c2, &c3, &c4, &c5, &c6, &c7, &sC, &sD, &sH, &sS);
                while (1) {
                    currentBoardPrint(c1, c2, c3, c4, c5, c6, c7, sC, sD, sH, sS);
                    if (notImplementedComand != 1) {}
                    else {
                        printf("ERROR: game command is invalid\n");
                        notImplementedComand = 0;
                    }
                    if (wrongCommandAction != 1) {}
                    else {
                        printf("ERROR: the move is not correctly done.");
                        wrongCommandAction = 0;
                    }
                    printf("Use Format: [stack]:[card]>[location]\n");
                    scanf("%s",&gameCommand);
                    i = 0;
                    while (gameCommand[i] != '\0') {
                        char ch1;
                        ch1 = gameCommand[i];
                        gameCommand[i] = (char) toupper(ch1);
                        i++;
                    }
                    char stackName[2];
                    Node **fromStackPointer;
                    Node *subStackPointer;
                    Node **destinationStackPointer;

                    if (functionCommandValidater(gameCommand) != 0) {
                        if (functionCommandValidater(gameCommand) != 2) {
                            notImplementedComand = 1;
                        } else {         //move to suitStack
                            fromStackPointer = stackPicker(gameCommand[0], gameCommand[1], &c1, &c2, &c3, &c4, &c5, &c6,
                                                           &c7, &sC, &sD, &sH, &sS);
                            subStackPointer = nodeBySuitRank(*fromStackPointer, gameCommand[3], gameCommand[4]);
                            destinationStackPointer = stackPicker(gameCommand[7], gameCommand[8], &c1, &c2, &c3, &c4,
                                                                  &c5,
                                                                  &c6, &c7, &sC, &sD, &sH, &sS);

                            int failInCode = moveToSuitStack(&subStackPointer, destinationStackPointer);
                            if (failInCode != 0) wrongCommandAction = 1;
                            //Vinde tilstand er når alle CARD er rykket til SUIT stakkene.
                            if (getLastRow(*destinationStackPointer)->CARD.RANK ==
                                'K') {         // Kun behov for at tjekke hvis spillet er vundet hvis det rykkede Card er en konge.
                                if (getLastRow(sC)->CARD.RANK == 'K' && getLastRow(sD)->CARD.RANK == 'K' &&
                                    getLastRow(sH)->CARD.RANK == 'K' &&
                                    getLastRow(sS)->CARD.RANK == 'K') {
                                    printf("YOU WIN!");
                                    break;
                                }
                            }
                        }
                    } else {
                        fromStackPointer = stackPicker(gameCommand[0], gameCommand[1], &c1, &c2, &c3, &c4, &c5, &c6,
                                                       &c7, &sC, &sD, &sH, &sS);
                        subStackPointer = nodeBySuitRank(*fromStackPointer, gameCommand[3], gameCommand[4]);
                        destinationStackPointer = stackPicker(gameCommand[7], gameCommand[8], &c1, &c2, &c3, &c4, &c5,
                                                              &c6, &c7, &sC, &sD, &sH, &sS);
                        //Fejl fremstår hvis funktionen returnere andet end 0. Bruger vil blive medelt med en ugyldig besked.
                        int errorCode = placingToSubStack(&subStackPointer, destinationStackPointer);
                        if (errorCode != 0) {
                            wrongCommandAction = 1;
                        }
                    }
                    if (!strcmp(gameCommand, "Q")) {
                        break;
                    }
                }
            }
        } else {
            printf("\n");
        }
    }
}

// Opretter en ny 52-CARD dæk i en stigende rækkefølge (ikke blandede).
struct node* createCardBoardDeck(){
    Node* HEAD = makeNode();
    Card onlyForNowTempCard;
    Node* OnlyForNow_Temp;
    onlyForNowTempCard.REVEALED=1;
    // En setup af for-løkker der opretter 13 CARDs fra hver af de 4 SUITs.
    for(int index=1; index<=4; index++){
        if(index==1) onlyForNowTempCard.SUIT = 'C';
        if(index==2) onlyForNowTempCard.SUIT = 'D';
        if(index==3) onlyForNowTempCard.SUIT = 'H';
        if(index==4) onlyForNowTempCard.SUIT = 'S';

        for(int i=0; i<=13; i++){
            // Tildeling af esser CARD i deres respektive SUIT.
            if(i==0 && index==1){
                onlyForNowTempCard.RANK ='A';
                HEAD->CARD = onlyForNowTempCard;
            } else if(index>=1&&i==0){
                onlyForNowTempCard.RANK = 'A';
                OnlyForNow_Temp = makeNode();
                OnlyForNow_Temp->CARD = onlyForNowTempCard;
                setNew(HEAD, OnlyForNow_Temp);
            }
            // CARDs 2 til K i deres specifikke SUIT.
            if (i <= 0)continue;
            switch(i) {
                case 1:
                    break;
                case 2:
                    onlyForNowTempCard.RANK = '2';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 3:
                    onlyForNowTempCard.RANK = '3';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 4:
                    onlyForNowTempCard.RANK = '4';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 5:
                    onlyForNowTempCard.RANK = '5';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 6:
                    onlyForNowTempCard.RANK = '6';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 7:
                    onlyForNowTempCard.RANK = '7';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 8:
                    onlyForNowTempCard.RANK = '8';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 9:
                    onlyForNowTempCard.RANK = '9';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 10:
                    onlyForNowTempCard.RANK = 'T';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 11:
                    onlyForNowTempCard.RANK = 'J';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 12:
                    onlyForNowTempCard.RANK = 'Q';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                case 13:
                    onlyForNowTempCard.RANK = 'K';
                    OnlyForNow_Temp = makeNode();
                    OnlyForNow_Temp->CARD = onlyForNowTempCard;
                    setNew(HEAD, OnlyForNow_Temp);
                    break;
                default:
                    printf("Switch case ran default option - something went wrong \n");
            }
        }
    } return HEAD;
}

/*Det første CARD i bunken er for at blive skjult. Antallet af CARDs der
 * skal være skjulte, tæller fra HEAD.*/
void hiddenCardFunction(Node ** HEAD, int amountOfHiddenCards){
    for(int i = 0; i < amountOfHiddenCards; i++){
        setCard(&getHead(*HEAD, i)->CARD, getHead(*HEAD, i)->CARD.RANK, getHead(*HEAD, i)->CARD.SUIT, 0);
    }
}

// Funktion for deling af cardDeck til 7 bunker skal matche med startposition.
// mainOfCardDeck skal være en fuld sæt af 52 kort, der kan være blandede eller ikke blandede.
// Bunkerne fra c1 til c7 are gkobale statisk variabler, der bliver opdatere med CARDs.
void functionDistStart(Node * mainOfCardDeck, Node ** c1, Node ** c2, Node ** c3 , Node ** c4 , Node ** c5 , Node ** c6 , Node ** c7) {
    //c1
    *c1 = getLastRow(mainOfCardDeck);
    getLastRow(mainOfCardDeck)->PREV->NEXT = NULL;
    Node * temporary = *c1;
    temporary->PREV = NULL;
    *c2 = getLastOne(mainOfCardDeck, 6 - 1);
    getLastOne(mainOfCardDeck, 6 - 1)->PREV->NEXT = NULL;
    temporary = *c2;
    temporary->PREV = NULL;
    *c3 = getLastOne(mainOfCardDeck, 7 - 1);
    getLastOne(mainOfCardDeck, 7 - 1)->PREV->NEXT = NULL;
    temporary = *c3;
    temporary->PREV = NULL;
    *c4 = getLastOne(mainOfCardDeck, 8 - 1);
    getLastOne(mainOfCardDeck, 8 - 1)->PREV->NEXT = NULL;
    temporary = *c4;
    temporary->PREV = NULL;
    *c5 = getLastOne(mainOfCardDeck, 9 - 1);
    getLastOne(mainOfCardDeck, 9 - 1)->PREV->NEXT = NULL;
    temporary = *c5;
    temporary->PREV = NULL;
    *c6 = getLastOne(mainOfCardDeck, 10 - 1);
    getLastOne(mainOfCardDeck, 10 - 1)->PREV->NEXT = NULL;
    temporary = *c6;
    temporary->PREV = NULL;
    *c7 = getLastOne(mainOfCardDeck, 11 - 1);
    temporary = *c7;
    temporary->PREV = NULL;
}

// Opsætning af skjulte kort til at matche spillets start position.
// Referencen af pointer'en til pointer er håndteret i hiddenCardFunction funktionen.
void functionHiddenCardsMatching(Node ** c2, Node ** c3, Node ** c4, Node ** c5, Node ** c6, Node ** c7){
    hiddenCardFunction(c2, 1);
    hiddenCardFunction(c3, 2);
    hiddenCardFunction(c4, 3);
    hiddenCardFunction(c5, 4);
    hiddenCardFunction(c6, 5);
    hiddenCardFunction(c7, 6);

}

// Opsætning af spillet for begyndelsen.
void setUpOfGameBoard(Node * cardMainDeck, Node ** c1, Node ** c2, Node ** c3, Node ** c4, Node ** c5, Node ** c6, Node ** c7, Node ** sC, Node ** sD, Node ** sH, Node ** sS) {
    functionDistStart(cardMainDeck, c1, c2, c3, c4, c5, c6, c7);
    functionHiddenCardsMatching(c2, c3, c4, c5, c6, c7);
}
// Opretter en ny blandede dæk og frigiver den originale dæk.
Node* functionMixCardDeck(Node* HEAD) {
    int sizeBoardDeck = elementAmountCounter(HEAD);
    int randNum[sizeBoardDeck];
    int gottenNums = 0;
    int happened;

    for(int i = 0; i < sizeBoardDeck; i++){
        randNum[i]=-1;
    }
    while (gottenNums < sizeBoardDeck) {
        int random = rand() % sizeBoardDeck;
        happened = 0;
        for (int i=0; i < sizeBoardDeck; i++) {
            if (random != randNum[i]) continue;
            happened = 1;
        }
        if (happened != 0) continue;
        randNum[gottenNums] = random;
        gottenNums++;
    }
    // Tager en tilfældig int fra randomNumber[i] og tilføjer til den tilhørende Node til anotherCardDeckGotten.
    Node* anotherCardDeckGotten = makeNode();
    Node* OnlyForNow_Temp;
    for (int i = 0; i < sizeBoardDeck; ++i) {
        if (i != 0) {}
        else {
            setCard(&anotherCardDeckGotten->CARD, getHead(HEAD, randNum[i])->CARD.RANK, getHead(HEAD, randNum[i])->CARD.SUIT,
                    getHead(HEAD, randNum[i])->CARD.REVEALED);
        }
        if (i <= 0 || i > sizeBoardDeck)continue;
        OnlyForNow_Temp = makeNode();
        setCard(&OnlyForNow_Temp->CARD, getHead(HEAD, randNum[i])->CARD.RANK, getHead(HEAD, randNum[i])->CARD.SUIT,
                getHead(HEAD, randNum[i])->CARD.REVEALED);
        setNew(anotherCardDeckGotten, OnlyForNow_Temp);
    }

    while(HEAD!=NULL){
        OnlyForNow_Temp = HEAD;
        HEAD = HEAD->NEXT;
        removeNode(HEAD, OnlyForNow_Temp);
    }
    return anotherCardDeckGotten;
}

void currentBoardPrint(Node * c1, Node * c2, Node * c3, Node * c4, Node * c5, Node * c6, Node * c7, Node * sC, Node * sD, Node * sH, Node * sS) {
    printf("\tC1\tC2\tC3\tC4\tC5\tC6\tC7\n\n");
    // behov for højde for Board til at blive printet.
    int heightOfBoard = elementAmountCounter(c1);
    if(elementAmountCounter(c2) > heightOfBoard) {
        heightOfBoard = elementAmountCounter(c2);
    }
    if(elementAmountCounter(c3) > heightOfBoard) {
        heightOfBoard = elementAmountCounter(c3);
    }
    if(elementAmountCounter(c4) > heightOfBoard) {
        heightOfBoard = elementAmountCounter(c4);
    }
    if(elementAmountCounter(c5) > heightOfBoard) {
        heightOfBoard = elementAmountCounter(c5);
    }
    if(elementAmountCounter(c6) > heightOfBoard) {
        heightOfBoard = elementAmountCounter(c6);
    }
    if(elementAmountCounter(c7) > heightOfBoard) {
        heightOfBoard = elementAmountCounter(c7);
    }

    //Printer for hvert række.
    for (int i = 0; i < heightOfBoard; i++) {
        printf("\t");

        char charString[2];

        //c1
        if (elementAmountCounter(c1) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c1, i)->CARD.REVEALED !=
                1) {                                                     // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            } else {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c1, i)->CARD.RANK;
                charString[1] = getHead(c1, i)->CARD.SUIT;
            }
            printf("%c%c", charString[0], charString[1]);
        }
        charString[0] = '\0';
        charString[1] = '\0';
        printf("\t");

        //c2
        if (elementAmountCounter(c2) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c2, i)->CARD.REVEALED ==
                1) {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c2, i)->CARD.RANK;
                charString[1] = getHead(c2, i)->CARD.SUIT;
            } else {                                                     // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            }
            printf("%c%c", charString[0], charString[1]);
        }
        printf("\t");

        //c3
        if (elementAmountCounter(c3) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c3, i)->CARD.REVEALED !=
                1) {                                                     // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            } else {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c3, i)->CARD.RANK;
                charString[1] = getHead(c3, i)->CARD.SUIT;
            }
            printf("%c%c", charString[0], charString[1]);
        }
        printf("\t");

        //c4
        if (elementAmountCounter(c4) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c4, i)->CARD.REVEALED !=
                1) {                                                      // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            } else {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c4, i)->CARD.RANK;
                charString[1] = getHead(c4, i)->CARD.SUIT;
            }
            printf("%c%c", charString[0], charString[1]);
        }
        printf("\t");

        //c5
        if (elementAmountCounter(c5) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c5, i)->CARD.REVEALED !=
                1) {                                                     // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            } else {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c5, i)->CARD.RANK;
                charString[1] = getHead(c5, i)->CARD.SUIT;
            }
            printf("%c%c", charString[0], charString[1]);
        }
        printf("\t");

        //c6
        if (elementAmountCounter(c6) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c6, i)->CARD.REVEALED !=
                1) {                                                      // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            } else {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c6, i)->CARD.RANK;
                charString[1] = getHead(c6, i)->CARD.SUIT;
            }
            printf("%c%c", charString[0], charString[1]);
        }
        printf("\t");

        //c7
        if (elementAmountCounter(c7) < i + 1) {
            printf("  ");
        } else {
            if (getHead(c7, i)->CARD.REVEALED !=
                1) {                                                  // Hvis CARD er skjult så vises der '[]' i GUI.
                charString[0] = '[';
                charString[1] = ']';
            } else {          // Tjekker hvis CARD er synlig (1 er synlig, 0 er skjult).
                charString[0] = getHead(c7, i)->CARD.RANK;
                charString[1] = getHead(c7, i)->CARD.SUIT;
            }
            printf("%c%c", charString[0], charString[1]);
        }

        //suitStacks
        if (i != 0) {
            if (i == 2) {
                if (elementAmountCounter(sD) <=
                    0) {                                                // Hvis ingen CARDs o suitStack '[]' er vist i GUI.
                    charString[0] = '[';
                    charString[1] = ']';
                } else {
                    charString[0] = getLastRow(sD)->CARD.RANK;
                    charString[1] = getLastRow(sD)->CARD.SUIT;
                }
                printf("\t\t%c%c\tF2", charString[0], charString[1]);
            } else if (i != 4) {
                if (i != 6) {}
                else {
                    if (elementAmountCounter(sS) > 0) {
                        charString[0] = getLastRow(sS)->CARD.RANK;
                        charString[1] = getLastRow(sS)->CARD.SUIT;
                    } else {                                                // Hvis ingen CARDs o suitStack '[]' er vist i GUI.
                        charString[0] = '[';
                        charString[1] = ']';
                    }
                    printf("\t\t%c%c\tF4", charString[0], charString[1]);
                }
            } else {
                if (elementAmountCounter(sH) > 0) {
                    charString[0] = getLastRow(sH)->CARD.RANK;
                    charString[1] = getLastRow(sH)->CARD.SUIT;
                } else {                                                // Hvis ingen CARDs o suitStack '[]' er vist i GUI.
                    charString[0] = '[';
                    charString[1] = ']';
                }
                printf("\t\t%c%c\tF3", charString[0], charString[1]);
            }
        } else {
            if (elementAmountCounter(sC) > 0) {
                charString[0] = getLastRow(sC)->CARD.RANK;
                charString[1] = getLastRow(sC)->CARD.SUIT;
            } else {                                                // Hvis ingen CARDs o suitStack '[]' er vist i GUI.
                charString[0] = '[';
                charString[1] = ']';
            }
            printf("\t\t%c%c\tF1", charString[0], charString[1]);
        }
        printf("\n");
    }
    printf("Last command: \n");
    printf("Message: \n");
    printf("INPUT > \n");

}
int getColorOfCard(Card card) {
    if (card.SUIT == 'H' || card.SUIT == 'D') {
        return 'r';                                       // Character ASCII værdi 114 for 'r'.
    } else {
        if (card.SUIT == 'C' || card.SUIT == 'S') {
            return 'b';                                       // Character ASCII værdi 98 for 'b'.
        } else {
            return -1;
        }
    }
}
int getIndexOfRank(char rank) {
    char ranks[] = {'A','2','3','4','5','6','7','8','9','T','J','Q','K'};
    for (int i = 0; i < strlen(ranks); ++i) {
        if (rank != ranks[i]) continue;
        return i;
    }
    return -1;              // Fejl RANK er ikke fundet.
}

int moveToSuitStack(Node ** placingTheMainCardNode, Node ** suitStack) {
    int isStackEmpty = 0;
    Node * placeHoldMoving = *placingTheMainCardNode;
    if (placeHoldMoving->NEXT == NULL) {
        Node *placeHoldSuitStack = *suitStack;

        if (placeHoldSuitStack == NULL) {
            if (placeHoldMoving->CARD.RANK ==
                'A') {        // Rykning af esser af hvilket som helst SUIT til en tom placeHoldSuitStack.
                if (placeHoldMoving->PREV != NULL) {}
                else {
                    isStackEmpty = 1;
                }

                placeHoldMoving->PREV = NULL;
                *suitStack = placeHoldMoving;

                if (isStackEmpty != 1) return 0;
                *placingTheMainCardNode = NULL;

                return 0;   //Success
            }
        } else if (placeHoldMoving->CARD.SUIT ==
                   getLastRow(placeHoldSuitStack)->CARD.SUIT && getIndexOfRank(placeHoldMoving->CARD.RANK) ==
                                                                getIndexOfRank(
                                                                        getLastRow(placeHoldSuitStack)->CARD.RANK) +
                                                                1) {       // Tjekker hvis RANK af CARD i placeHoldSuitStack er en RANK lavere.
                        if (placeHoldMoving->PREV != NULL) {
                            if (placeHoldMoving->PREV->CARD.REVEALED == 0) {
                                placeHoldMoving->PREV->CARD.REVEALED = 1;           // afslører NEXT CARD er skjult.
                            }
                            placeHoldMoving->PREV->NEXT = NULL;                     // Laver CARD'et venstre efter det rykkes placingTheMainCardNode new TAIL.
                            isStackEmpty = 1;
                        }

                        getLastRow(
                                placeHoldSuitStack)->CARD.REVEALED = 0;        // Skjuler den gamle TAIL i suitStack til ikke at tillade paranormal flytter sig fra suitStack efterfølgende.
                        placeHoldMoving->PREV = getLastRow(
                                placeHoldSuitStack);   // Laver placeHoldSuitStack bliver til den forrige CARDs for at blive rykket placeHoldMoving.
                        getLastRow(
                                placeHoldSuitStack)->NEXT = placeHoldMoving;   // Laver placeHoldSuitStack gamle TAIL pointer til HEAD i den nuværende rykkede placeHoldMoving.

            if (isStackEmpty != 1) return 0;
            *placingTheMainCardNode = NULL;

            return 0;
                    }
        return -1;
    } else {
        // Kun TAIL CARD kan blive rykket til suitStack.
        return -1;
    }
}

int placingToSubStack(Node ** subHead, Node ** moveStack) {
    int isStackEmpty = 0;
    Node * placeHoldAtSubStack = *subHead;
    Node * placeHoldStack = *moveStack;

    if (!(placeHoldStack == NULL && placeHoldAtSubStack->CARD.REVEALED == 1) &&
        !(placeHoldAtSubStack->CARD.REVEALED == 1 &&
          getLastRow(placeHoldStack)->CARD.REVEALED == 1)) {
        return -1;              // Fejl bevægelse mellem ikke synlige CARDs.
    } else if (placeHoldStack == NULL || getColorOfCard(placeHoldAtSubStack->CARD) != getColorOfCard(
            getLastRow(placeHoldStack)->CARD)) {                    // Tjekker om farverne er anderledes.
        if (placeHoldStack == NULL || getIndexOfRank(placeHoldAtSubStack->CARD.RANK) == getIndexOfRank(
                getLastRow(placeHoldStack)->CARD.RANK) -1) {      // Tjekker hvis det første CARD i den rykkede stak er en RANK lavere end det CARD der blevet rykket til.
            // Hvis CARD'en er tilbage over det rykkede subStack er skjult, så afsløres det.
            if (placeHoldAtSubStack->PREV == NULL) {
                isStackEmpty = 1;
            } else {
                if (placeHoldAtSubStack->PREV->CARD.REVEALED != 0) {}
                else {
                    placeHoldAtSubStack->PREV->CARD.REVEALED = 1;
                }
                placeHoldAtSubStack->PREV->NEXT = NULL;             // Laver CARD'en tilbage efter subStack er rykket til ny TAIL.
            }

            if (placeHoldStack == NULL) {
                placeHoldAtSubStack->PREV = NULL;
                *moveStack = placeHoldAtSubStack;                 // Laver en ny subStack på den forrige tomme bunke's ny stak.
            } else {
                placeHoldAtSubStack->PREV = getLastRow(
                        placeHoldStack);   // Laver moveStack'en til det forrige CARDs for det rykkede subStack.
                getLastRow(
                        placeHoldStack)->NEXT = placeHoldAtSubStack;   // Laver movedToStacks gamle TAIL pointer til HEAD i en ny rykkede subStack.
            }

            if (isStackEmpty != 1) return 0;
            *subHead = NULL;

            // Klaret.
            return 0;

        } else {
            // Fejl CARD RANKs er ikke kompatible.
            return -3;
        }
    } else {
        // Fejl CARDs er samme farve.
        return -2;
    }
}

// Returnere 0 hvis gyldig, ellers -1.
int functionForCheckingSuits(char suit) {
    char suits[] = {'C','D','H','S'};
    for (int i = 0; i < (sizeof(suits)/sizeof(suits[0])) ; ++i) {
        if (suit == suits[i]) {
            return 0;
        }
    }
    return -1;
}

// Returnere 0 hvis gyldig, ellers -1.
int functionForCheckingRanks(char rank) {
    char ranks[] = {'A','2','3','4','5','6','7','8','9','T','J','Q','K'};
    for (int i = 0; i < (sizeof(ranks)/sizeof(ranks[0])) ; ++i) {
        if (rank == ranks[i]) {
            return 0;
        }
    }
    return -1;
}

// Returnere 0 hvis kommando input er gyldig syntaks.
int functionCommandValidater(char * command) {
    if (command[0] == 'C' || command[0] == 'F') {
        int secondP = 0, ninthP = 0;
        for (int i = 1; i <= 7; ++i) {
            if (atoi(&command[1]) == i) secondP = 1;
            if (atoi(&command[8]) != i) continue;
            ninthP = 1;
        }
        // Tjekker anden og tredje character input.
        if (secondP != 1 || command[2] != ':') return -1;
        // Tjekker fjedre og femte character.
        if (functionForCheckingRanks(command[3]) != 0 || functionForCheckingSuits(command[4]) != 0) return -1;
        if (command[5] != '-' || command[6] != '>') return -1;
        if (!(command[7] == 'C' || command[7] == 'F')) return -1;
        if (ninthP != 1) return -1;
        if (command[7] == 'F') {
            return 2;               // Returnere 2 hvis det er en bevægelse til en SUIT stak.
        } else if (command[7] == 'C') {
            return 0;               // Returnere 0 hvis det er en bevægelse til bunke.
        }
        return -3;                  // En uforventet fejl fremkom.
    } else {        // Tjekker første character i input.
        return -1;
    }
}

// Oversætter userInput til valgte stak i program. Returnere NULL hvis det ikke er fundet.
Node ** stackPicker(char stack1, char stack2, Node ** c1, Node ** c2, Node ** c3, Node ** c4, Node ** c5, Node ** c6, Node ** c7, Node ** sC, Node ** sD, Node ** sH, Node ** sS) {
    if (stack1 == 'C' && stack2 == '1') return c1;
    else if (stack1 == 'C' && stack2 == '3') return c3;
    else if (stack1 == 'C' && stack2 == '4') return c4;
    else if (stack1 == 'C' && stack2 == '2') return c2;
    else if (stack1 == 'C' && stack2 == '6') return c6;
    else if (stack1 == 'C' && stack2 == '7') return c7;
    else if (stack1 == 'F' && stack2 == '1') return sC;
    else if (stack1 == 'F' && stack2 == '2') return sD;
    else if (stack1 == 'C' && stack2 == '5') return c5;
    else if (stack1 != 'F' || stack2 != '3') {
        if (stack1 == 'F' && stack2 == '4') return sS;
    } else {
        return sH;
    }
    return NULL;
}