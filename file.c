#include <stdio.h>
#include <curses.h>
#include <unistd.h>				/* potrzebny sleep() */
#include "def.h"
#include "klasa_hero.h"

int g_number, bonusy;
//------------------------------------------------------------------------------------------
int wczytaj_mape(char *filename, char map[YSIZE][XSIZE])
{
int x=0,y=0;
char c;
FILE *fp;

extern hero hero0;
g_number=0;
bonusy=0;

if ((fp=fopen(filename,"r"))==NULL) return(1);
 else
 {
 for(y=1;y<YSIZE-1;y++)
  for(x=0;x<XSIZE;x++)
   {
   if((c=fgetc(fp))!=EOF) 
   {
   if(c==c_heros) {h_y_start=y; h_x_start=x; hero0.przesun(h_y_start,h_x_start);} //pozycja startowa hero
   if(c==c_ghost) {g_y[g_number]=y; g_x[g_number]=x; g_number++;}		  //liczy ile ghostuf na mapie
   if(c==c_diament||c==c_dolar) bonusy++;							//i ich pozycje
   map[y][x]=c;
   }
   else {fclose(fp); return(1); }
   }
 }
 fclose(fp);
 return(0);
}


