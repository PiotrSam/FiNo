#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <curses.h>
#include "def.h"

int zycia, level;

//------------------------------------------------------------------------------------------
static long long czas_ms(void)
{
 struct timespec t;
 clock_gettime(CLOCK_MONOTONIC,&t);
 return 1000LL*t.tv_sec + t.tv_nsec/1000000;
}

//------------------------------------------------------------------------------------------
static int gra(void)
{
 int guzik, czekaj;
 long long ruch_g=czas_ms()+GNOM_MS;
 const char *trafienie;

 for(;;)
  {
  pokaz_mape();
  // Czekamy na klawisz najwyzej do najblizszego ruchu GNOMOW.
  czekaj=(int)(ruch_g-czas_ms());
  timeout(czekaj>0 ? czekaj : 0);        //ile czekan na znak po np.: getch()
  guzik=getch();

  switch(guzik)
   {
   case 'q':
   case 'Q':
    if(msg_box("Czy napewno chcesz se wyjsc??? T/N",1)) return 0;
    break;
   case 'h':
   case 'H':
    help();
    break;
   case 'p':
   case 'P':
    msg_box("PAUZA",0);
    break;
   default:
    trafienie=petla_h(guzik);
    if(pozostalo==0) return 1;

    if(!trafienie && czas_ms()>=ruch_g)
     {
     trafienie=petla_g();
     ruch_g=czas_ms()+GNOM_MS;
     }
    if(!trafienie) continue;

    zycia--;                             //zabiera zycie
    na_start();
    pokaz_mape();
    if(zycia==0) return koniec_gry(trafienie);
    msg_box(trafienie,0);
   }
  // Po zamknieciu okna GNOMY nie nadrabiaja straconego czasu.
  ruch_g=czas_ms()+GNOM_MS;
  }
}

//------------------------------------------------------------------------------------------
int main(void)
{
 char levstr[64];

 start_nc();                             //start_ncurs'ow
 if(COLS<XSIZE || LINES<YSIZE)           //sprawdzenie czy wystarczajaca wielkosc ekranu
  {
  stop_nc();                             //stop_ncurs'ow
  printf("Twoj terminal musi miec przynajmniej 25 linii i 80 kolumn!!!\n\n");
  return 1;
  }
 srand((unsigned)time(NULL));
 attrset(COLOR_PAIR(COLOR_MAGENTA));     //wybor podstawowej pary kolorow
 story("STORY");                         //czolowka (story duze)

 zycia=3;                                //poczatkowe parametry
 level=1;
 for(;;)
  {
  sprintf(levstr,"level-data/level%d",level);  //buduje stringa levstr ze sciezlka do levela
  if(wczytaj_mape(levstr)!=0)                  //wczytuje levela do mapa
   {
   stop_nc();
   printf("Nie moge wczytac mapy, lub bledny format pliku mapy!!! \n\n");
   return 1;
   }

  sprintf(levstr,"level-data/level%d-story",level);  //buduje stringa z story do levelu
  story(levstr);                               //f-cja z pliku story.c
  if(!gra()) break;
  if(zycia>0 && level==5)
   {
   pokaz_mape();
   if(!msg_box("RADOSCI!!!... :]    5/5    grasz dalej??? T/N",1)) break;
   }
  if(zycia==0 || level==5)
   {
   level=1;
   zycia=3;
   }
  else level++;
  }
 stop_nc();
 return 0;
}
