#include <stdlib.h>
#include <stdio.h>
#include <curses.h>
#include <unistd.h>				/* potrzebny sleep() */
#include <ctype.h>				/* potrzebny tolower() */
#include "def.h"


int g_delay=0;
char mapa[YSIZE][XSIZE];
int sakwa,skrzynia,zycia,level;
int g_y[128],g_x[128];

int main()
{

start_nc();					//start_ncurs'ow


if(COLS<80 || LINES<25)				//sprawdzenie czy wystarczajaca wielkosc ekranu
 {
 stop_nc();					//stop_ncurs'ow
 printf("Twoj terminal musi miec przynajmniej 25 linii i 80 kolumn!!!\n\n");
 exit(1);
 }
attrset(COLOR_PAIR(COLOR_MAGENTA));		//wybor podstawowej pary kolorow

 zycia=3;					//poczatkowe parametry
 level=5;					//

 story("STORY",3,3); refresh();			//czolowka (story duze)
 while(getch()==ERR);				//czeka na guzik
 erase();					//czysci ekran


for(;;)
 {
 char levstr[64];
 sprintf(levstr, "level-data/level%d",level);	//buduje stringa levstr ze sciezlka do levela
 if(wczytaj_mape(levstr,mapa)!=0)		//wczytuje levela do mapa
  {
  stop_nc();
  printf("Nie moge wczytac mapy, lub bledny format pliku mapy!!! \n\n");
  exit(1);
  }
 else 
  {
  sprintf(levstr, "level-data/level%d-story",level);   //buduje stringa z story do levelu
  for(int a=-79;a<0;a++)    
   {
   erase();
   story(levstr,a,0);  refresh();			//f-cja z pliku story.c
   usleep(10);
   }
  sleep(2); 
  while(getch()==ERR);					//czeka na keya
  erase();
  }
 



 for(;;)
  {
  petla_h();
  g_delay++;						//opuznienie ghosta w stosunku do hero
  petla_g();
  pokaz_mape(mapa);
  if (zycia==0)
   {
   msg_box("Hmmm... jak by ci to powiedziec...",0);
   int odp=(msg_box("NIE ZYJESZ!!!    grasz dalej??? T/N",1));
   if(tolower(odp)=='n') {stop_nc(); exit(0);}
   if(tolower(odp)=='t') {level=1; zycia=3; sakwa=0; skrzynia=0; bonusy=0;}
   break;
   }
  if ((skrzynia+(sakwa/50))>=bonusy/2) 
   {
   skrzynia=0;sakwa=0;
   level++;
   if(level==6) level=1;
   break;
   }
  }
 }
}
