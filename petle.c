#include <stdlib.h>
#include <curses.h>
#include <unistd.h>

#include "def.h"
#include "klasa_hero.h"


char za_herosem=c_powietrze;
int h_y_start,h_x_start;
hero hero0(0,0);

//------------------------------------------------------------------------------------------
void petla_h(void)					//petla obslugi sterowania herosem
{
int guzik;
guzik=getch();

if(guzik=='q')
 if(msg_box("Czy napewno chcesz se wyjsc??? T/N",1)=='t') {stop_nc(); exit(0);}
 
if(guzik=='h') help();

if(guzik=='s') 
 {
 if(sakwa>50) {sakwa-=50;  za_herosem=c_sciana;}
  else if(skrzynia>1) {skrzynia--; za_herosem=c_sciana;}
 }
 
if(guzik==KEY_UP)	{ hero0.w_gore(za_herosem); za_herosem=c_powietrze;}
if(guzik==KEY_DOWN) 	{ hero0.w_dol(za_herosem); za_herosem=c_powietrze;}
if(guzik==KEY_LEFT)	{ hero0.w_lewo(za_herosem); za_herosem=c_powietrze;}
if(guzik==KEY_RIGHT)	{ hero0.w_prawo(za_herosem); za_herosem=c_powietrze;}

hero0.pokaz();
  
}

//------------------------------------------------------------------------------------------

int kier;
void petla_g()					//petla obslugi ghost'uf
{



if(g_delay>5)
 {
 g_delay=0;

 kier=0;

for(int i=g_number-1; i>=0; i--)
  {
  int old_g_y=g_y[i];
  int old_g_x=g_x[i]; 
 
  kier=rand()%4; 

  if(kier==1) g_y[i]--;
  if(kier==2) g_y[i]++;
  if(kier==3) g_x[i]--;
  if(kier==0) g_x[i]++;

   if(mapa[g_y[i]][g_x[i]]==c_sciana||
      mapa[g_y[i]][g_x[i]]==c_droga1|| 
      mapa[g_y[i]][g_x[i]]==c_droga2||
      mapa[g_y[i]][g_x[i]]==c_droga3||
      mapa[g_y[i]][g_x[i]]==c_droga4||
      mapa[g_y[i]][g_x[i]]==c_droga5|| 
      mapa[g_y[i]][g_x[i]]==c_kamien1||
      mapa[g_y[i]][g_x[i]]==c_kamien2||
      mapa[g_y[i]][g_x[i]]==c_woda)
    { 
    g_y[i]=old_g_y; 
    g_x[i]=old_g_x; 

    }
  if(mapa[g_y[i]][g_x[i]]==c_heros) 			//jesli wjedzie w cherosa
   { 
   zycia--; 
   msg_box("AAAAAgrrr.....!!!",0);
   sleep(2);					//czekaj 2sek z komunikatem
   flushinp();					//wyczysc wejscie ze smieci otrzymanych
   }						//podczas 2sek z kiborda

  mapa[old_g_y][old_g_x]=c_powietrze;
  mapa[g_y[i]][g_x[i]]=c_ghost;
  }
 } 
}
