#include <stdio.h>
#include <string.h>

#include "include/raylib.h"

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

typedef struct{
    int x;
    int y;
}Vector;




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

void print_win(char *winner){
    printf("le joueur %s remporte la partie\n", winner);
}

void get_winner(GameStruct Game, char *winner){
    switch (Game.state)
    {
    case purple_play:
        strcpy(winner, "purple");
    case yellow_play:
        strcpy(winner, "yellow");   
    }
}

int placement_is_possible(GameStruct Game,int player_choice){
    return Game.board[player_choice][0];
}

int find_placement_row(GameStruct Game,int player_choice){
    for(int x = row-1; x >= 0; x--){
        if(Game.board[player_choice][x] == 0){
            //printf("find row : %d\n",x);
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

Vector add_vector(Vector a, Vector b){
    return (Vector){a.x+b.x , a.y+b.y};
}

int get_board_case(GameStruct Game,Vector sample){
    if(sample.x < 0 || sample.x >= col || sample.y < 0 || sample.y >= row){
        return nothing;
    }
    return Game.board[sample.y][sample.x];
}

int check(GameStruct Game,Vector dir, Vector origin){
    int content_sample = Game.board[origin.y][origin.x];
    Vector vector_sample = origin;
    for(int i = 0; i < 3;i++){
        vector_sample = add_vector(dir, vector_sample);
        if( content_sample != get_board_case(Game,vector_sample)){return 0;}
    }
    return 1;
}

int is_Win(GameStruct Game){
    for(int y = 0; y < col; y++){
        for(int x = 0; x < row; x++){
            if(Game.board[y][x] != nothing){
                Vector origin = {x , y};
                if(check(Game,(Vector){0,1},origin)
                || check(Game,(Vector){1,0},origin)
                || check(Game,(Vector){1,1},origin)
                || check(Game,(Vector){1,-1},origin))
                { return 1; };
            }

        }
    }
        return 0;
} 

void main1(){
    GameStruct Game;
    Game.state = purple_play;
    init_plateau(&Game);

    do{        
        switch_player(&Game);
        //printf("Game state : %d\n",Game.state);
        print_plateau(Game);

        int played = 0;
        do{
            printf("indiquez une colonne : ");
            int player_choice;
            scanf("%d",&player_choice);
            printf("\n");
            if(!placement_is_possible(Game,player_choice)){
                int row_found = find_placement_row(Game,player_choice);
                place_pion(&Game,player_choice,row_found);
                played = 1;
            }else{
                printf("Impossible de placer ici\n");
            }
        }while(played == 0);

        if(is_Win(Game)){
            char winner[7];
            get_winner(Game , winner);
            print_win(winner);
            Game.state = win;
        }
    } while (!Game.state == win || !Game.state == draw);

    printf("partie fini\n");
}

void main(){
    InitWindow(800,600,"Puissance 4");
    while(!WindowShouldClose()){
        ClearBackground(BLACK);
        BeginDrawing();
        DrawRectangle(100,100,600,400,GRAY);
        EndDrawing();
    }
    CloseWindow();
}