#include<stdio.h>
#include<stdlib.h>
#include <SDL3/SDL.h>

int tableau(int nb){
    if(nb<4){
        for(int i = 0 ; i < 16 ; i++){
            printf("|");
            for(int j = 0 ; j < 16 ; j++ ){
                printf("|%d|",j);
            }
            printf("| \n");
        }
    }
    else if (nb<6){
        for(int i = 0 ; i < 24 ; i++){
            printf("|");
            for(int j = 0 ; j < 24 ; j++ ){
                printf("|-|");
            }
            printf("| \n");
        }
    }
    else{
        printf("ERRER");
    }
}

int main (){
    int nb;
    printf("veuillez entrez votre nombre de jouer:");
    scanf("%d", &nb);
    tableau(nb);
}