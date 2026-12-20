#include <stdio.h>
#include <curses.h>
#include "def.h"



int story(const char *filename, int x_off, int y_off)
{
  FILE *fp;
  int x, y;
  int c;
  
  x = x_off;
  y = y_off;

  fp = fopen(filename, "r");
  if(fp == NULL) 
   {
   return 1;
   }
  while((c = fgetc(fp)) != EOF) 
   {
    if(c == '\n') 
     {
     y++; 
     x = x_off;
     }
    else 
     {
     mvaddch(y, x, c);			//na poz. x, y wyswietla char'a
     }
    x++;
   }
  fclose(fp);
  return 0;
}
