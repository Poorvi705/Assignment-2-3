
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define W 40
#define H 16
#define MAXB 200
//CP ASSIGNMENT
char pname[60] = "player";
char bname[60] = "none";
int bscore = 0, score = 0;

typedef struct{ int x, y; } P;

typedef struct{
    P b[MAXB];
    int ln;
    int dx, dy;
} SNAKE;

typedef struct{ P p; } FOOD;

SNAKE sn;
FOOD fd;

void sc(int c){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),(WORD)c);
}

void go(int x,int y){
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hc(){
    CONSOLE_CURSOR_INFO k;
    k.dwSize = 1;
    k.bVisible = 0;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &k);
}

void loadB(){
    FILE *f = fopen("snake_best.txt","r");
    if(!f) return;
    fscanf(f,"%d\n",&bscore);
    fgets(bname,sizeof(bname),f);
    int l = strlen(bname);
    if(l && bname[l-1] == '\n') bname[l-1] = 0;
    fclose(f);
}

void saveB(){
    FILE *f = fopen("snake_best.txt","w");
    if(!f) return;
    fprintf(f,"%d\n%s\n",bscore,bname);
    fclose(f);
}

int isin(int x,int y){
    int i;
    for(i=0;i<sn.ln;i++){
        if(sn.b[i].x == x && sn.b[i].y == y) return 1;
    }
    return 0;
}

void newfood(){
    int a,b;
    do{
        a = rand() % W;
        b = rand() % H;
    }while(isin(a,b));
    fd.p.x = a;
    fd.p.y = b;
}

void init(){
    score = 0;
    sn.ln = 5;
    int cx = W/2, cy = H/2;
    int i;
    for(i=0;i<sn.ln;i++){
        sn.b[i].x = cx - i;
        sn.b[i].y = cy;
    }
    sn.dx = 1;
    sn.dy = 0;
    newfood();
}

void draw(int lev,int spd){
    int x,y,i,k;
    go(0,0);
    sc(7);
    printf("Player:%s   Score:%d   Best:%d (%s)\n",pname,score,bscore,bname);
    sc(11);
    printf("+"); for(i=0;i<W;i++) printf("-"); printf("+\n");

    for(y=0;y<H;y++){
        sc(11); printf("|");
        for(x=0;x<W;x++){
            int done = 0;
            if(sn.b[0].x == x && sn.b[0].y == y){
                sc(9); printf("@"); sc(11);
                done = 1;
            } else {
                for(k=1;k<sn.ln;k++){
                    if(sn.b[k].x == x && sn.b[k].y == y){
                        sc(10); printf("o"); sc(11);
                        done = 1;
                        break;
                    }
                }
            }
            if(!done){
                if(fd.p.x == x && fd.p.y == y){
                    sc(12); printf("*"); sc(11);
                } else printf(" ");
            }
        }
        sc(11); printf("|\n");
    }

    printf("+"); for(i=0;i<W;i++) printf("-"); printf("+\n");
    sc(7);
    printf("Arrows=Move   P=Pause   Q=Menu\n");
    printf("Level:%d Speed:%d\n", lev, spd);
}

int mainloop(){
    int paused = 0, lvl = 1, gspd = 120;
    init();
    int running = 1;

    while(running){
        if(_kbhit()){
            int c = getch();
            if(c == 0 || c == 224){
                c = getch();
                if(c == 72 && sn.dy != 1){ sn.dx = 0; sn.dy = -1; }
                else if(c == 80 && sn.dy != -1){ sn.dx = 0; sn.dy = 1; }
                else if(c == 75 && sn.dx != 1){ sn.dx = -1; sn.dy = 0; }
                else if(c == 77 && sn.dx != -1){ sn.dx = 1; sn.dy = 0; }
            } else {
                if(c == 'p' || c == 'P'){
                    paused = !paused;
                } else if(c == 'q' || c == 'Q' || c == 27){
                    return 0;
                }
            }
        }

        if(!paused){
            int i;

            int px = sn.b[0].x;
            int py = sn.b[0].y;

            sn.b[0].x += sn.dx;
            sn.b[0].y += sn.dy;

            for(i = 1; i < sn.ln; i++){
                int tx = sn.b[i].x;
                int ty = sn.b[i].y;
                sn.b[i].x = px;
                sn.b[i].y = py;
                px = tx;
                py = ty;
            }

            if(sn.b[0].x < 0 || sn.b[0].x >= W || sn.b[0].y < 0 || sn.b[0].y >= H)
                running = 0;

            for(i=1;i<sn.ln;i++){
                if(sn.b[0].x == sn.b[i].x && sn.b[0].y == sn.b[i].y)
                    running = 0;
            }

            if(!running) break;

            if(sn.b[0].x == fd.p.x && sn.b[0].y == fd.p.y){
                if(sn.ln < MAXB) sn.ln++;
                score += 10;

                int nl = 1 + score / 50;
                if(nl > lvl){
                    lvl = nl;
                    if(gspd > 30) gspd -= 10;
                    Beep(1200,60);
                }

                newfood();

                if(score > bscore){
                    bscore = score;
                    strcpy(bname, pname);
                    saveB();
                }
            }
        }

        draw(lvl, gspd);
        Sleep(gspd);
    }

    sc(13);
    printf("\n\n=== GAME OVER ===\n");
    sc(7);
    printf("Score: %d\n", score);
    printf("Best: %d (%s)\n", bscore, bname);
    printf("Press any key...\n");
    getch();
    return 1;
}

void menu(){
    while(1){
        system("cls");
        sc(14);
        printf("=== SNAKE ===\n\n");
        sc(7);
        printf("Player: %s\nBest: %d (%s)\n\n",pname,bscore,bname);
        printf("1 Play\n2 Instructions\n3 Change Name\n4 Reset Best\n5 Exit\n\n");
        printf("Choice: ");

        int c = getch();
        if(c == '1'){
            system("cls");
            hc();
            int r = mainloop();
            if(!r) return;
        }
        else if(c == '2'){
            system("cls");
            printf("Use arrows to move.\nEat *.\nAvoid walls/body.\nPause=P.\nMenu=Q.\n\nPress key...");
            getch();
        }
        else if(c == '3'){
            system("cls");
            printf("New name: ");
            scanf("%59s", pname);
            int t; while((t = getchar()) != '\n' && t != EOF);
        }
        else if(c == '4'){
            bscore = 0;
            strcpy(bname,"none");
            saveB();
            printf("Best reset.\nPress key...");
            getch();
        }
        else if(c == '5') return;
    }
}

int main(){
    srand((unsigned)time(NULL));
    loadB();
    system("cls");
    printf("Enter name: ");
    scanf("%59s", pname);
    int t; while((t = getchar()) != '\n' && t != EOF);
    menu();
    return 0;
}

