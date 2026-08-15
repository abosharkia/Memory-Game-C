#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define BOARD_SIZE 30
#define USERS_AMOUNT 10
#define USER_NAME_SIZE 21
#define OBJECT_NAME_SIZE 8
#define ZER0_NUM 0
#define ONE_NUM 1
#define TWO_NUM 2
#define THREE_NUM 3
#define FOUR_NUM 4
#define SIX_NUM 6
#define FIFTEEN 15
#define SIXTEEN 16


//this is function that print lines by printing(-)
void printfLines(int n) {
    for (int i = ZER0_NUM; i < n; ++i) {
        printf("-");
    }
    printf("\n");
}

//this is function that print spaces
void printfSpaces(int n) {
    for (int i = ZER0_NUM; i < n; ++i) {
        printf(" ");
    }
}

// this is function that print how the index of the board would be
void hintBoard(int n) {
    //width is the width of the line
    int width = (SIX_NUM * n) + THREE_NUM;
    for (int i = ZER0_NUM; i < n; ++i) {
        printf("| ");
        printf("%d", i);
        printf(" ");
    }
    printf("|\n");
    printfLines(width);
    for (int i = ZER0_NUM; i < n; ++i) {
        printf("%d", i);
        printf(" |");
        for (int j = ZER0_NUM; j < n; ++j) {
            printf("(%d,%d)", i, j);
            printf("|");
        }
        printf("\n");
        printfLines(width);
    }
}

//this is function that split the players names and check its amount
int splitPlayersNames(char playerNames[USERS_AMOUNT][USER_NAME_SIZE],char *playersStr, int m ){
    //playerIndex is the index of the player
    int playerIndex = ZER0_NUM;
    //p is pointer that point on the players names
    char *p = strtok(playersStr, "#");
    //we inter this loop if we didn't reach the end of the players names
    while (p != NULL){
        //we save the players names in playerNames array
        strcpy(playerNames[playerIndex],p);
        playerIndex++;
        //strtok help us to split the players names
        p = strtok(NULL,"#");
    }
    if (playerIndex == m){
        return ONE_NUM;
    } else{
        return ZER0_NUM;
    }
}

//this function save opjects names in array and check its amount
int objectNameStr (char objectNames[(BOARD_SIZE * BOARD_SIZE)/TWO_NUM][OBJECT_NAME_SIZE], int firstPosition,
                   char *argv[], int n){
    //amount is the opject amount
    int amount = ZER0_NUM;
    //in for loop we go over the opjects index
    for (int i = FOUR_NUM; i < firstPosition ; i++) {
        //we save the objects names in objectNames array
        strcpy(objectNames[i - FOUR_NUM],argv[i]);
        amount++;
    }
    //here we check if the amount of opject is legal
    if (amount == ZER0_NUM || amount != ( (n * n) / TWO_NUM)){
        return ONE_NUM;
    }
    return ZER0_NUM;
}

//this is function that initial the indexes of the board by the objects names
void valueBoard (char objectBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE], int n, char *argv[],
                 char objectNames[(BOARD_SIZE * BOARD_SIZE)/TWO_NUM][OBJECT_NAME_SIZE]){
    //this is the index of the first position
    int firstPosition = FOUR_NUM + ((n * n) / TWO_NUM);
    //this is the amount of opjects
    int objectsNum = ((n * n) / TWO_NUM);
    /*in this loop we go over the objects and the positions
     * and check which position each opject has*/
    for (int i = ZER0_NUM; i <= objectsNum - ONE_NUM; ++i) {
        int pos1 = atoi(argv[firstPosition + ((TWO_NUM) * i)]);
        int pos2 = atoi(argv[firstPosition + ((TWO_NUM) * i) + ONE_NUM]);
        int row1 = pos1 / n, column1 = pos1 % n;
        int row2 = pos2 / n, column2 = pos2 % n;
        //in this two lines we update the value board by the opject names
        strcpy(objectBoard[row1][column1],objectNames[i]);
        strcpy(objectBoard[row2][column2],objectNames[i]);
    }
}


//this is function that initial the firstBoard by "X" in each index
void initialboard(char firstBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE], int n){
    for (int i = ZER0_NUM; i < n; ++i) {
        for (int j = ZER0_NUM; j < n; ++j) {
            strcpy(firstBoard[i][j],"X");
        }
    }
}

//this function print board with the values of firstBoard
void currentBoard( int n, char firstBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE]){
    printf("Current board state:\n");
    //width is the width of the lines
    int width = (SIXTEEN * n) + ONE_NUM;
    //distance1 and distance2 are the distance of spaces
    int distance1;
    int distance2;
    //length is the length of the string
    int length;
    printfLines(width);
    for (int i = ZER0_NUM; i < n; ++i) {
        for (int j = ZER0_NUM; j < n; ++j) {
            printf("|");
            length = strlen(firstBoard[i][j]);
            //if the string length is odd
            if (length % TWO_NUM != ZER0_NUM){
                distance1 = (FIFTEEN - length) / TWO_NUM;
                printfSpaces(distance1);
                //print the object name in this index
                printf("%s", firstBoard[i][j]);
                printfSpaces(distance1);
            }
            //if the string length is odd
            if (length % TWO_NUM == ZER0_NUM){
                //this is the distance on the right of the string
                distance1 = (FIFTEEN - length) / TWO_NUM;
                printfSpaces(distance1);
                //print the object name in this index
                printf("%s", firstBoard[i][j]);
                //this is the distance on the left of the string
                distance2 = ((FIFTEEN - length) / TWO_NUM) + ONE_NUM;
                printfSpaces(distance2);
            }
        }
        printf("|\n");
        printfLines(width);
    }
    printf("\n");
}

int main(int argc, char *argv[]){

    //if there is no information about the: players number,objects,players names,positions.
    if (argc < THREE_NUM){
        printf("INVALID INPUT\n");
        return ZER0_NUM;
    }

    //n is the board dim
    int n = atoi(argv[ONE_NUM]);
    //m is the players amount
    int m = atoi(argv[TWO_NUM]);
    //correctArgc is the correct argc that the user should inter
    int correctArgc = FOUR_NUM + ((n * n) / TWO_NUM) + (n * n);

    //if the amount of argc is not correct
    if (argc != correctArgc){
        printf("INVALID INPUT\n");
        return ZER0_NUM;
    }

    //this is pointer that point on the string of the players names
    char *playersStr = argv[THREE_NUM];
    //this is the array of the players names
    char playerNames[USERS_AMOUNT][USER_NAME_SIZE];
    /*by this parameter and this loop:
     * we check the players amount and update the playerNames array*/
    int playersAmount = splitPlayersNames(playerNames, playersStr,m);
    if (playersAmount == ZER0_NUM){
        printf("INVALID INPUT\n");
        return ZER0_NUM;
    }
    //this is the first opject index
    int firstObject = FOUR_NUM;
    //this is the last opject index
    int lastObject = FOUR_NUM + ((n * n) / TWO_NUM) - ONE_NUM;
    //this is the first position index
    int firstPosition = FOUR_NUM + ((n * n) / TWO_NUM);
    //this is the last position index
    int lastPosition = FOUR_NUM + ((n * n) / TWO_NUM) + (n * n - ONE_NUM);
    //this is array of the object names
    char objectNames[(BOARD_SIZE * BOARD_SIZE)/TWO_NUM][OBJECT_NAME_SIZE];

    /*by this parameter and this loop:
     * update the objectNames array and check if there is correct amount of opjects*/
    int objectAmount = objectNameStr (objectNames, firstPosition, argv, n);
    if (objectAmount == ONE_NUM){
        printf("INVALID INPUT\n");
        return ZER0_NUM;
    }
    //check if all the positions are different
    for (int i = firstPosition; i <= lastPosition; i++) {
        for (int j = firstPosition; j <= lastPosition ; j++) {
            //if there is two position that equal in different index
            if (i != j && strcmp(argv[i], argv[j]) == ZER0_NUM) {
                printf("INVALID INPUT\n");
                return ZER0_NUM;
            }
        }
    }

    //check if all the positions values are legal
    for (int i = firstPosition; i <= lastPosition; i++) {
        if (atoi(argv[i]) >= (n * n) ||atoi(argv[i]) < ZER0_NUM) {
            printf("INVALID INPUT\n");
            return ZER0_NUM;
        }
    }

    //object board array help us know which object in each index
    char objectBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE];
    //update the object board with the objects in each index
    valueBoard (objectBoard, n, argv,objectNames);
    //first board help us represent the objects of the index that the player guess
    char firstBoard[BOARD_SIZE][BOARD_SIZE][OBJECT_NAME_SIZE];
    //check board helps us to know if we repeat choosing correct index
    char checkBoard[BOARD_SIZE][BOARD_SIZE];
    //initial the checkBoard by zeros
    for (int i = ZER0_NUM; i < n; ++i) {
        for (int j = ZER0_NUM; j < n; ++j) {
            checkBoard[i][j] = ZER0_NUM;
        }
    }
    //update the first board values
    initialboard(firstBoard, n);

    //the start of the game
    printf("Welcome to the Memory Card Game!\n"
           "The game will be played on the following board:\n\n");
    //here we represent to the user the indexes of the board
    hintBoard(n);
    printf("\nAnd the following objects:\n\n");
    //represent the opjects in order
    for (int j = firstObject; j <= lastObject; ++j) {
        printf("%d. ", j - THREE_NUM);
        printf("%s\n", argv[j]);
    }
    printf("\nLet the game begin!\n\n");
    //represent the current board
    currentBoard( n, firstBoard);
    //match is the number of the matches that has winner
    int match = ZER0_NUM;
    //this is index of each pose
    int row1, column1, row2, column2;
    //turn help us to know the players turn and update it
    int turn = ZER0_NUM;
    //this is the array of the players scores
    int score[USERS_AMOUNT];
    //initial the score of each player by zeros
    for (int i = ZER0_NUM; i < m; ++i){
        score[i] = ZER0_NUM;
    }
    //illegal help us to print the player name in case he enters illegal indexes
    int illegal = ZER0_NUM;
    //while we didn't guess all the opjects of the board
    while (match != ((n*n)/ TWO_NUM)){
        //if it is not the turn of the last player and the user enter correct index
        if (turn != m && illegal != ONE_NUM){
            //print which player turn we are
            printf("It is %s's turn.\n",playerNames[turn]);
        }
            //if it is the turn of the last player and the user enter correct index
        else if (turn <= m && illegal != ONE_NUM){
            //the turn return to the first player
            turn = ZER0_NUM;
            printf("It is %s's turn.\n",playerNames[turn]);
        }
        //here we initial illegal to be zero
        illegal = ZER0_NUM;
        printf("Enter the coordinates of the first card (row col): ");
        //scan the first index of the opject
        scanf("%d %d", &row1, &column1);
        printf("Enter the coordinates of the second card (row col): ");
        //scan the second index of the opject
        scanf("%d %d", &row2, &column2);
        //if the user choose the same index
        if (row1 == row2 && column1 == column2){
            printf("Invalid move. Try again.\n");
            //here we change illegal to 1 to not print the player  name turn  again
            illegal = ONE_NUM;
            continue;
            //if the values of the indexes are over the board limits
        } if (row1 >= n || row2 >= n || column1 >= n || column2 >= n) {
            printf("Invalid move. Try again.\n");
            //here we change illegal to 1 to not print the player  name turn  again
            illegal = ONE_NUM;
            continue;
            //if the values of the indexes are over the board limits
        } if (row1 < ZER0_NUM || row2 < ZER0_NUM || column1 < ZER0_NUM || column2 < ZER0_NUM) {
            printf("Invalid move. Try again.\n");
            //here we change illegal to 1 to not print the player  name turn  again
            illegal = ONE_NUM;
            continue;
            //if the user repeat choosing correct indexes that has guessed in the game
        } if (checkBoard[row1][column1] == ONE_NUM || checkBoard[row2][column2] == ONE_NUM) {
            printf("Invalid move. Try again.\n");
            illegal = ONE_NUM;
            continue;
        }
        //if the player guess correct index
        if (strcmp(objectBoard[row1][column1], objectBoard[row2][column2]) == ZER0_NUM) {
            printf("Match!\n\n");
            //update the score of the winner
            score[turn]++;
            //update the firstBoard(current board) value of the correct indexes the player guess
            strcpy(firstBoard[row1][column1],objectBoard[row1][column1]);
            strcpy(firstBoard[row2][column2],objectBoard[row2][column2]);
            //here we update which index the user already guess
            checkBoard[row1][column1] = ONE_NUM;
            checkBoard[row2][column2] = ONE_NUM;
            //if we are not in the last match
            if (match != ((n*n)/ TWO_NUM) - ONE_NUM){
                printf("The scores are:\n");
                printf("%s: %d",playerNames[ZER0_NUM], score[ZER0_NUM]);
                for (int i = ONE_NUM; i < m ; ++i) {
                    printf(", ");
                    printf("%s: %d",playerNames[i], score[i]);
                }
                printf("\n");
                currentBoard( n, firstBoard);
            }
            //update the amount of matches that have winner
            match++;
            //if the user did not guess correctly
        } else{
            //here we print the players score and the current board
            printf("No match. Try again.\n\n");
            printf("The scores are:\n");
            printf("%s: %d",playerNames[ZER0_NUM], score[ZER0_NUM]);
            for (int i = ONE_NUM; i < m ; ++i) {
                printf(", ");
                printf("%s: %d",playerNames[i], score[i]);
            }
            printf("\n");
            //print the current board
            currentBoard( n, firstBoard);
            //the turn go to the next player in order
            turn ++;
        }
    }
    //max is the max score in the scores array
    int max = score[ZER0_NUM];
    //max index is the index of the winner
    int maxIndex = ZER0_NUM;
    //flag help us know if there is tie
    int flag = ZER0_NUM;
    //check the scores of the player if it has max
    for (int i = ONE_NUM; i < m; ++i) {
        if (score[i] == max){
            //flag change from 0 to 1 (there is tie)
            flag = ONE_NUM;
        }
        if (score[i] > max){
            maxIndex = i;
            max = score[i];
        }
    }
    //if there is tie print the score of the players
    if (flag == ONE_NUM){
        printf("The scores are:\n");
        printf("%s: %d",playerNames[ZER0_NUM], score[ZER0_NUM]);
        for (int i = ONE_NUM; i < m ; ++i) {
            printf(", ");
            printf("%s: %d",playerNames[i], score[i]);
        }
        printf("\n");
        printf("It's a tie!");
        //if there is winner print the score of the players
    } else {
        printf("The scores are:\n");
        printf("%s: %d",playerNames[ZER0_NUM], score[ZER0_NUM]);
        for (int i = ONE_NUM; i < m ; ++i) {
            printf(", ");
            printf("%s: %d",playerNames[i], score[i]);
        }
        printf("\n");
        printf("Congratulations %s! You won!",playerNames[maxIndex]);
    }
    return ZER0_NUM;
}
