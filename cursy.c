#include <stdio.h>
#include <curses.h>
#include <string.h>
#include <unistd.h>				/* potrzebny sleep() */
#include "def.h"

char c_heros='H';
char c_ghost='G';
char c_powietrze=' ';
char c_woda='~';
char c_sciana='+';
char c_diament='#';
char c_dolar='$';
char c_drzewo='*';
char c_droga1='/';
char c_droga2='_';
char c_droga3='|';
char c_droga4='\\';
char c_droga5='-';
char c_kamien1='o';
char c_kamien2='O';


//------------------------------------------------------------------------------------------
void start_nc(void) 
{
 initscr();
 cbreak();		//bez buforow zwyklego tty
 noecho();		//getch nie pokazuje znakow
 keypad(stdscr, TRUE);	//wlaczenie klawiszy specjalnych np.: strzalek
 curs_set(0);		//ustawienia kursora 0=niewidzialny 1=widzilany 2=widzialniejszy;)
 start_color();		//wlacza obsluge kolorow
 timeout(GECZ_DELAJ);   //ile czekan na znak po np.: getch()
 
 init_pair(COLOR_BLACK,   COLOR_BLACK,   COLOR_BLACK); 
 init_pair(COLOR_RED,     COLOR_RED,     COLOR_BLACK); 
 init_pair(COLOR_GREEN,   COLOR_GREEN,   COLOR_BLACK); 
 init_pair(COLOR_YELLOW,  COLOR_YELLOW,  COLOR_BLACK);   //ustalenie par kolorow
 init_pair(COLOR_BLUE,    COLOR_BLUE,    COLOR_BLACK);   //init_pair(nr_pary,kolor,kolor_tla)
 init_pair(COLOR_MAGENTA, COLOR_MAGENTA, COLOR_BLACK);
 init_pair(COLOR_CYAN,    COLOR_CYAN,    COLOR_BLACK);
 init_pair(COLOR_WHITE,   COLOR_WHITE,   COLOR_BLACK);
 
 refresh();		//odswierzenie ekranu, kursor do lewej gory....
 flushinp();		//wychysc bufory wejsciowe kiborda
}

//------------------------------------------------------------------------------------------
void stop_nc(void)
{
 erase(); 		//czysci ekran
 refresh();
 echo();		//przywrocenie echa
 nocbreak();
 endwin();		//przywrocenie ustawien tty po zakonczeniu ncurs'ow
}

//------------------------------------------------------------------------------------------
void pokaz_mape(char map[YSIZE][XSIZE])  //wyswietla tablice na ekranie
{
int y,x;
for(y=1;y<YSIZE-1;y++) for(x=0;x<XSIZE;x++) 
 {
 if(map[y][x]==c_powietrze) mvaddch(y,x,c_powietrze);
 if(map[y][x]==c_heros)     mvaddch(y,x,c_heros | COLOR_PAIR(COLOR_CYAN) | A_BOLD);      
 if(map[y][x]==c_diament)   mvaddch(y,x,c_diament | COLOR_PAIR(COLOR_YELLOW) | A_BOLD); 
 if(map[y][x]==c_dolar)     mvaddch(y,x,c_dolar | COLOR_PAIR(COLOR_GREEN) | A_BOLD);
 if(map[y][x]==c_sciana)    mvaddch(y,x,c_sciana | A_BOLD);
 if(map[y][x]==c_ghost)	    mvaddch(y,x,c_ghost | COLOR_PAIR(COLOR_RED) | A_BOLD);
 if(map[y][x]==c_woda)	    mvaddch(y,x,c_woda | COLOR_PAIR(COLOR_BLUE) | A_BOLD);
 if(map[y][x]==c_droga1)    mvaddch(y,x,c_droga1 | COLOR_PAIR(COLOR_WHITE));			//wybory kolorow poszczegolnych
 if(map[y][x]==c_droga2)    mvaddch(y,x,c_droga2 | COLOR_PAIR(COLOR_WHITE));			//elementow na mapi
 if(map[y][x]==c_droga3)    mvaddch(y,x,c_droga3 | COLOR_PAIR(COLOR_WHITE));
 if(map[y][x]==c_droga4)    mvaddch(y,x,c_droga4 | COLOR_PAIR(COLOR_WHITE));
 if(map[y][x]==c_droga5)    mvaddch(y,x,c_droga5 | COLOR_PAIR(COLOR_WHITE));
 if(map[y][x]==c_kamien1)    mvaddch(y,x,c_kamien1 | COLOR_PAIR(COLOR_WHITE) | A_BOLD);
 if(map[y][x]==c_kamien2)    mvaddch(y,x,c_kamien2 | COLOR_PAIR(COLOR_WHITE) | A_BOLD);
 if(map[y][x]==c_drzewo)    mvaddch(y,x,c_drzewo | COLOR_PAIR(COLOR_GREEN) | A_BOLD);
 }

attrset(COLOR_PAIR(COLOR_RED) | A_BOLD);	 
 mvaddstr(0,0,"ZYCIA=");
 mvaddstr(0,72,"LEVEL=");
 mvaddstr(24,0,"DIAMENTY=");
 mvaddstr(24,68,"DOLARY=");
 mvaddstr(24,25,"POZOSTALO=");
 
attrset(COLOR_PAIR(COLOR_YELLOW) | A_BOLD);	 
 mvprintw(0,6,"%2d",zycia);
 mvprintw(0,78,"%2d",level);
 mvprintw(24,9,"%3d",skrzynia);
 mvprintw(24,75,"%5d",sakwa);
 mvprintw(24,35,"%2d",(bonusy-((sakwa/50)+skrzynia)));

attrset(COLOR_PAIR(COLOR_MAGENTA));	
 refresh();
}
//------------------------------------------------------------------------------------------
char msg_box(const char *komunikat, bool pyt)   		//tworzenie tabelki
{
int i,dl;
dl=strlen(komunikat);

attrset(COLOR_PAIR(COLOR_YELLOW)|A_BOLD);

for(i=-3; i<=dl+3;i++)			//scianki poziome
 {
 mvaddch((YSIZE/2)-2,(XSIZE-dl)/2+i,'-'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);   
 mvaddch((YSIZE/2)-1,(XSIZE-dl)/2+i,' ');
 mvaddch((YSIZE/2),(XSIZE-dl)/2+i,' ');
 mvaddstr((YSIZE/2),(XSIZE-dl)/2,komunikat);		//napis na srodku ramki
 mvaddch((YSIZE/2)+1,(XSIZE-dl)/2+i,' ');
 mvaddch((YSIZE/2)+2,(XSIZE-dl)/2+i,'-'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);
 }
 
for(i=-1;i<=1;i++)			//scianki pionowe
 {
 mvaddch((YSIZE/2)+i,(XSIZE-dl)/2-3,'|'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);
 mvaddch((YSIZE/2)+i,XSIZE-(XSIZE-dl)/2+3,'|'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);
 }
 
mvaddch((YSIZE/2)-2,(XSIZE-dl)/2-3,'.'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);		//
mvaddch((YSIZE/2)+2,(XSIZE-dl)/2-3,'`'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);	//
mvaddch((YSIZE/2)-2,XSIZE-(XSIZE-dl)/2+3,'.'|COLOR_PAIR(COLOR_WHITE)|A_BOLD);	//narozniki	
mvaddch((YSIZE/2)+2,XSIZE-(XSIZE-dl)/2+3,'\''|COLOR_PAIR(COLOR_WHITE)|A_BOLD);  //

refresh();
attrset(COLOR_PAIR(COLOR_MAGENTA));


if(pyt)
 {
 timeout(30000);			//czekaj 30sek w getch()
 i=getch();				//wez zank z kiborda
 timeout(GECZ_DELAJ); 			//przywroc timeout dla getch()
 return i;				//oddaj zwrucony znak
 }
 else 
  {
  while(getch()==ERR);		//czekaj dopuki nie nacisnie klawisz "pres zny key" ;)
  return ERR; 
  }
}

//------------------------------------------------------------------------------------------
void help(void)
{
msg_box("Need help???    R_T_F_M !!!",0);
}


