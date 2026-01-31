#include <stdio.h>

#define col 7
#define row 6

typedef enum{
    win,
    yellow_play,
    purple_play,
    draw
}StateEnum;

typedef enum{
    nothing,
    yellow,
    purple
}PionsEnum;

typedef struct{ 
    PionsEnum board[col][row];
    StateEnum state;
}GameStruct;





void init_plateau(GameStruct *Game){
    for(int y = 0; y < col; y++){
        for(int x = 0; x < row; x++){
            Game->board[y][x] = nothing;
        }
    }
}

void print_plateau(GameStruct Game){
    for(int y = 0; y < row; y++){
        printf("[");
        for(int x = 0; x < col; x++){
            printf("[ %d ]",Game.board[x][y]);
        }
        printf("]\n");
    }
}

int placement_is_possible(GameStruct *Game,int player_choice){
    return Game->board[player_choice][0];
}

int find_placement_row(GameStruct *Game,int player_choice){
    for(int x = row-1; x >= 0; x--){
        if(Game->board[player_choice][x] == 0){
            printf("find row : %d\n",x);
            return x;
        }
    }
}

void place_pion(GameStruct *Game,int player_choice , int row_found){
    Game->board[player_choice][row_found] = Game->state;
}

void switch_player(GameStruct *Game){
    switch (Game->state)
    {
    case yellow_play:
        Game->state = purple_play;
        break;
    case purple_play:
        Game->state = yellow_play;
        break;
    
    default:
        break;
    }
}

int isWin(){
     
}

void main(){
    GameStruct Game;

    Game.state = purple_play;
    init_plateau(&Game);

    do{
        switch_player(&Game);
        printf("Game state : %d\n",Game.state);
        print_plateau(Game);
        int played = 0;
        do{
            printf("indiquez une colonne : ");
            int player_choice;
            scanf("%d",&player_choice);
            printf("\n");
            if(!placement_is_possible(&Game,player_choice)){
                int row_found = find_placement_row(&Game,player_choice);
                place_pion(&Game,player_choice,row_found);
                played = 1;
            }else{
                printf("Impossible de placer ici\n");
            }
        }while(played == 0);
    } while (!Game.state == win || !Game.state == draw);

    printf("partie fini\n");
}

