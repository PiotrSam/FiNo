#include <stdlib.h>
#include <curses.h>
#include "def.h"

//------------------------------------------------------------------------------------------
void na_start(void)                      //wraca na start
{
 mapa[h_y][h_x]=' ';
 h_y=h_y_start;
 h_x=h_x_start;
 mapa[h_y][h_x]=HEROS;
 scianka=0;
}

//------------------------------------------------------------------------------------------
const char *petla_h(int guzik)            //petla obslugi sterowania herosem
{
 int x=h_x, y=h_y;
 char pole;

 switch(guzik)
  {
  case KEY_UP:    y--; break;
  case KEY_DOWN:  y++; break;
  case KEY_LEFT:  x--; break;
  case KEY_RIGHT: x++; break;
  case 's':
  case 'S':
   if(sakwa>=50 || skrzynia>=1) scianka=!scianka;
   return NULL;
  default: return NULL;
  }

 if(x<0 || x>=XSIZE || y<1 || y>=YSIZE-1) return NULL;
 pole=mapa[y][x];
 if(pole==WODA) return "Bulbulbul... -1 live ;)";  //jak w wode
 if(pole==GNOM) return "kunfu";                   //jak w ghosta
 if(pole!=' ' && pole!=DIAMENT && pole!=DOLAR) return NULL;

 // Za scianke placimy dopiero gdy HERO rzeczywiscie ruszy z miejsca.
 if(scianka)
  {
  if(sakwa>=50) sakwa-=50;
  else skrzynia--;
  mapa[h_y][h_x]=SCIANA;
  scianka=0;
  }
 else mapa[h_y][h_x]=' ';

 if(pole==DIAMENT) { skrzynia++; pozostalo--; }
 if(pole==DOLAR)   { sakwa+=25;  pozostalo--; }
 h_y=y;
 h_x=x;
 mapa[y][x]=HEROS;
 return NULL;
}

//------------------------------------------------------------------------------------------
const char *petla_g(void)                //petla obslugi ghost'uf
{
 int i, x, y;
 char pole;

 for(i=g_number-1; i>=0; i--)
  {
  x=g_x[i];
  y=g_y[i];
  switch(rand()%4)
   {
   case 0: x++; break;
   case 1: y--; break;
   case 2: y++; break;
   case 3: x--; break;
   }

  if(x<0 || x>=XSIZE || y<1 || y>=YSIZE-1) continue;
  if(x==h_x_start && y==h_y_start) continue;  // zostaw wolne miejsce na powrot
  pole=mapa[y][x];
  if(pole==HEROS) return "AAAAAgrrr.....!!!"; //jesli wjedzie w cherosa
  if(pole!=' ' && pole!=DRZEWO && pole!=DIAMENT && pole!=DOLAR) continue;

  // GNOM zjada drzewo, ale tylko zaslania bonus.
  mapa[g_y[i]][g_x[i]]=pod_g[i];
  pod_g[i]=(pole==DRZEWO) ? ' ' : pole;
  g_y[i]=y;
  g_x[i]=x;
  mapa[y][x]=GNOM;
  }
 return NULL;
}
