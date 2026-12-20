#include <stdio.h>
#include "def.h"

char mapa[YSIZE][XSIZE];
int h_y, h_x, h_y_start, h_x_start;
int g_y[MAX_GNOMY], g_x[MAX_GNOMY], g_number;
char pod_g[MAX_GNOMY];
int sakwa, skrzynia, pozostalo, scianka;

//------------------------------------------------------------------------------------------
int wczytaj_mape(const char *filename)
{
 int x, y, c, bonusy=0;
 FILE *fp=fopen(filename,"r");

 if(fp==NULL) return 1;
 g_number=0;
 h_y_start=0;
 for(y=1; y<YSIZE-1; y++)
  for(x=0; x<XSIZE; x++)
   {
   c=fgetc(fp);
   if(c==EOF || (c==GNOM && g_number==MAX_GNOMY))
    {
    fclose(fp);
    return 1;
    }
   mapa[y][x]=c;
   if(c==HEROS)                          //pozycja startowa hero
    {
    h_y_start=h_y=y;
    h_x_start=h_x=x;
    }
   if(c==GNOM)                           //liczy ile ghostuf na mapie
    {
    g_y[g_number]=y;                     //i ich pozycje
    g_x[g_number]=x;
    pod_g[g_number]=' ';
    g_number++;
    }
   if(c==DIAMENT || c==DOLAR) bonusy++;
   }
 fclose(fp);
 if(h_y_start==0 || bonusy==0) return 1;

 sakwa=skrzynia=scianka=0;
 pozostalo=(bonusy+1)/2;
 return 0;
}
