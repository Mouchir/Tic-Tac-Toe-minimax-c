//#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct{                                                     // struct to keep track of scores
    
    int aiwins;
    int playerwins;
    int draws;
    
}gamestats;

void set_to_space(char t[3][3]){                                        // array indexes set to space (" ")
    int i,j;
    for(i=0;i<3;i++)
        for(j=0;j<3;j++)
            t[i][j]=' ';
}

void afficher_menu_tic_tac_toe(char t[3][3]){                           // Board Layout

    printf("\n [%c] | [%c] | [%c] ", t[0][0], t[0][1], t[0][2]);
    printf("\n [%c] | [%c] | [%c] ", t[1][0], t[1][1], t[1][2]);
    printf("\n [%c] | [%c] | [%c] ", t[2][0], t[2][1], t[2][2]);
}


void controle_de_saisie_x_y(int* y,int* x,int i){               // verify if x && y are between 0 and 2
    printf("\n[Round %d]\n",i);
    do{
        printf("Enter a row between 0 et 2 : ");
        scanf("%d",y);
    }while((*y<0 || *y>2));                                     

    do{
        printf("Enter a column between 0 et 2 : ");
        scanf("%d",x);
    }while(*x<0 || *x>2);
}


void verif_case(char t[3][3],int i){        // checks for illegal moves (putting 'X' on top of another 'X' or 'O') to not override previous board placement
    int x,y;
    printf("\n[Human Turn]\n");
    controle_de_saisie_x_y(&y,&x,i);
    if(t[y][x]!=' '){
        printf("\n-----------------------------------------------------");
        printf("\n[Invalid Move !] \n");
        printf("-----------------------------------------------------\n");
        verif_case(t,i);                                            
    }
    else
        t[y][x]='X';
}

int count_number_of_space(char t[3][3]){                            // count number of spaces (' ') left
    int nb=0,i,j;
    for (i=0;i<3;i++)
        for(j=0;j<3;j++)
            if(t[i][j]==' ')
                nb++;
    return nb;
}


int winning_condition(char t[3][3],char player){                            // 1---->winning move |||| 0 ----> non winning move
    int i,j;
    for(i=0;i<3;i++)
        if(player==t[i][0] && player==t[i][1] && player==t[i][2])
            return 1;
    for(j=0;j<3;j++)
        if(player==t[0][j] && player==t[1][j] && player==t[2][j])
            return 1;
    if (player==t[0][0] && player==t[1][1] && player==t[2][2])
        return 1;
    else if (player==t[2][0] && player==t[1][1] && player==t[0][2])
        return 1;
    else
        return 0;                                                 // winning condition (X--X--X) or (O--O--O) 
}

void AI_Model_Easy(char t[3][3]){                                 // Computer AI Model (Easy difficulty "random behavior")
    int x,y;                                                      // srand function + time.h
    printf("\n[AI Turn]\n");
    do{
        x=rand() % 3;
        y=rand() % 3;
    }while(t[y][x]!=' ' && count_number_of_space(t)!=0);
    if (count_number_of_space(t)!=0)
        t[y][x]='O';
}

void copy_board (char t[3][3],char copy[3][3]){                         // Copies the board for later uses with AI 
    int i,j;                                            //realized later on there was no need to copy the board as you can just put a move and then "undo" it after
    
    for (i=0;i<3;i++){
        for(j=0;j<3;j++){
            copy[i][j]=t[i][j];
        }
    }
     
}

int AI_test_to_prevent_human_victory(int i,int j,char t[3][3]){
    t[i][j]='X';
    int test =winning_condition(t,'X');
    t[i][j]=' ';
    return test;
}

void AI_Model_Medium(char t[3][3]){                // Computer AI Model (Medium difficulty "prevents human from winning" + "random behavior")
    int i=0,j=0,test=0;
    char copy[3][3];
    copy_board(t,copy);
    
    while(i<3 && test == 0){
        j=0;
        while(j<3 && test == 0){
            if (t[i][j]==' '){
                test=AI_test_to_prevent_human_victory(i,j,copy);
                if (test==1){
                    t[i][j]='O';
                }
            }
            j++;
        }
        
        i++;
    }
    if (test==0)
        AI_Model_Easy(t);
}

int AI_tests_for_win(int i,int j,char t[3][3]){               // 1---->winning move |||| 0 ----> non winning move
    t[i][j]='O';
    int test =winning_condition(t,'O');
    t[i][j]=' ';
    return test;
}

void AI_Model_Hard(char t[3][3]){                       // Computer AI Model (Hard difficulty "wins if it can" + "prevents human from winning" + "random behavior" )
    int i=0,j=0,test=0;
    
    while(i<3 && test == 0){
        j=0;
        while(j<3 && test == 0){
            if (t[i][j]==' '){
                test=AI_tests_for_win(i,j,t);
                if (test==1){
                    t[i][j]='O';
                }
            }
            j++;
        }
        
        i++;
    }
    if (test==0)
        AI_Model_Medium(t);
}

int min_max(char board[3][3],int Is_ai_turn){           // bubbles the worst case scenario for AI (assuming the Human play perfectly)
    
    if (winning_condition(board,'O'))
        return 1;
    else if (winning_condition(board,'X'))
        return -1;
    else if (!winning_condition(board,'O') && !winning_condition(board,'X') && count_number_of_space(board)==0)
        return 0;
     
    if (Is_ai_turn){
        int max_score=-1000;
        for (int row=0;row<3;row++){
            for (int column=0;column<3;column++){
                if (board[row][column]==' '){
                    board[row][column]='O';
                    int score = min_max(board,0);
                    board[row][column]=' ';
                    if (score>max_score)
                        max_score=score;
                }
            }
        }
        return max_score;
    }
    else {
        int min_score=1000;
        for (int row=0;row<3;row++){
            for (int column=0;column<3;column++){
                if (board[row][column]==' '){
                board[row][column]='X';
                int score = min_max(board,1);
                board[row][column]=' ';
                if (score<min_score)
                    min_score=score;
                }
            }
        }
        return min_score;
    }
}


void best_move (char board[3][3],int* i,int* j){            // returns the index of the best move 
    int best_score=-1000,score=0;
    for (int row=0;row<3;row++){
        for (int column=0;column<3;column++){
            if (board[row][column]==' '){
                board[row][column]='O';
                score=min_max(board,0);
                board[row][column]=' ';
                if (score>best_score){
                    best_score=score;
                    *i=row;
                    *j=column;
                }
            }
        }
    }

}


void AI_Model_Insane (char board [3][3]){
    int i;
    int j;
    if (count_number_of_space(board)){         // if it is 0 then don't play and let the match end
        best_move(board,&i,&j);             
        board[i][j]='O';
    }
}


void AI_difficulty(char t[3][3],char difficulty[10]){           // Executes the desired difficulty
    if (strcmp(difficulty,"easy")==0)
        AI_Model_Easy(t);
    else if (strcmp(difficulty,"medium")==0)
        AI_Model_Medium(t);
    else if (strcmp(difficulty,"hard")==0)
        AI_Model_Hard(t);
    else if (strcmp(difficulty,"insane")==0)
        AI_Model_Insane(t);
}

void choose_difficulty(char difficulty[10]){               // player chooses AI difficulty
    
    do{
        printf("Choose the AI difficulty (input lower case) : \n");
        printf("----> Easy\n");
        printf("----> Medium\n");
        printf("----> Hard\n");
        printf("----> Insane\n");
        scanf(" %9s",difficulty);
    }while(strcmp(difficulty,"easy")!=0 && strcmp(difficulty,"medium")!=0 && strcmp(difficulty,"hard")!=0 && strcmp(difficulty,"insane")!=0);
    
}


void board_x_o(char t[3][3], gamestats* scoreboard){                    // Executes the board
    int nb=9,iteration=1,win=0;
    char difficulty[10];
    choose_difficulty(difficulty);
    afficher_menu_tic_tac_toe(t);
    do{

        verif_case(t,iteration);
        iteration++;
        win=winning_condition(t,'X');
        afficher_menu_tic_tac_toe(t);
        nb=count_number_of_space(t);
        if (winning_condition(t,'X')==1)
            break;
        printf("\n------------\n");
        AI_difficulty(t,difficulty);
        afficher_menu_tic_tac_toe(t);
        win=winning_condition(t,'O');
        nb=count_number_of_space(t);
    }while(nb!=0 && win==0);

    if (winning_condition(t,'X')){
        printf("\n----------------------[Human Wins !]----------------------\n");
        scoreboard->playerwins++;
    }
    else if(winning_condition(t,'O')){
        printf("\n-----------------------[AI Wins !]-----------------------\n");
        scoreboard->aiwins++;
    }
    else{
        printf("\n------------------------[Draw !]------------------------\n");
        scoreboard->draws++;
    }
}

void display_score(gamestats scoreboard){
    printf("\n -> Games won by the player [%d]\n",scoreboard.playerwins);
    printf("\n -> Games won by the AI [%d]\n",scoreboard.aiwins);
    printf("\n -> Games that are draws [%d]\n",scoreboard.draws);
}

int main()
{
    
    srand(time(NULL));
    gamestats scoreboard;               //sets scores to 0
    scoreboard.aiwins=0;
    scoreboard.playerwins=0;
    scoreboard.draws=0;

    char t[3][3];
    int i=1;
    char replay;
    char check_scoreboard;
    do{
        printf("\n##############################[Match Number (%d)]##############################\n",i);
        i++;
        set_to_space(t);
        board_x_o(t,&scoreboard);                                           // executes the program
        printf("\nDo you want to display the scoreboard ? [y/n] : ");
        scanf(" %c",&check_scoreboard);
        if (check_scoreboard=='y')                        // y refers to yes
            display_score(scoreboard);
        printf("\nDo you want to play again? [y/n] : ");
        scanf(" %c",&replay);
    }while(replay!='n');                                  // n refers to no  
    
    return 0;
}

/*  Board Layout
    printf("\n [%c]| [%c] | [%c] ");
    printf("\n [%c]| [%c] | [%c] ");
    printf("\n [%c]| [%c] | [%c] ");
    ---------
    printf("\n[X]|[O]|[O]");
    printf("\n[O]|[X]|[O]");
    printf("\n[X]|[O]|[X]");
*/