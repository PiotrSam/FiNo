#include <stdio.h>
#include <string.h>
#include <curses.h>
#include "def.h"

static int dalej(int kolejna_strona)
{
 int guzik;
 const char *tekst="ENTER / SPACJA   dalej";
 if(kolejna_strona) tekst="ENTER   dalej       SPACJA   pomin wstep";
 attrset(COLOR_PAIR(COLOR_CYAN) | A_BOLD);
 mvaddstr(LINES-1,(COLS-(int)strlen(tekst))/2,tekst);
 refresh();
 timeout(-1);
 do guzik=getch();                       //czeka na keya
 while(guzik!=' ' && guzik!='\n' && guzik!=KEY_ENTER);
 erase();
 return guzik!=' ';
}

//------------------------------------------------------------------------------------------
void story(const char *filename)
{
 FILE *fp=fopen(filename,"r");
 char linia[256], *p;
 int y=0, x=(COLS-XSIZE)/2, dl;
 int naglowek=(strcmp(filename,"STORY")==0) ? 3 : 1;

 if(fp==NULL) return;
 erase();
 while(fgets(linia,sizeof(linia),fp))
  {
  linia[strcspn(linia,"\r\n")]=0;
  p=linia;
  do
   {
   if(y==LINES-1)
    {
    if(!dalej(1)) { fclose(fp); return; }
    y=0;
    }
   dl=strlen(p);
   if(dl>XSIZE)                         // przenies cale slowo do nastepnej linii
    {
    dl=XSIZE;
    while(dl>0 && p[dl]!=' ') dl--;
    if(dl==0) dl=XSIZE;
    }
   if(naglowek>0)
    {
    attrset(COLOR_PAIR(COLOR_MAGENTA) | A_BOLD);
    naglowek--;
    }
   else attrset(COLOR_PAIR(COLOR_WHITE));
   mvaddnstr(y,x,p,dl);
   y++;
   p+=dl;
   if(*p==' ') p++;
   }
  while(*p);
  }
 fclose(fp);
 dalej(0);
}
