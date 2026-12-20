#include <curses.h>
#include <string.h>
#include "def.h"

//------------------------------------------------------------------------------------------
void start_nc(void)
{
 initscr();
 cbreak();		//bez buforow zwyklego tty
 noecho();		//getch nie pokazuje znakow
 keypad(stdscr, TRUE);	//wlaczenie klawiszy specjalnych np.: strzalek
 curs_set(0);		//ustawienia kursora 0=niewidzialny 1=widzilany 2=widzialniejszy;)
 start_color();		//wlacza obsluge kolorow

 // Strzalki takze w terminalach wysylajacych ESC [ zamiast ESC O.
 define_key("\033[A",KEY_UP);
 define_key("\033[B",KEY_DOWN);
 define_key("\033[C",KEY_RIGHT);
 define_key("\033[D",KEY_LEFT);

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
void pokaz_mape(void)                   //wyswietla tablice na ekranie
{
 int x, y;
 chtype kolor;
 int lewo=(COLS-XSIZE)/2;
 int gora=(LINES-YSIZE)/2;

 erase();
 attrset(A_NORMAL);
 for(y=1; y<YSIZE-1; y++)
  for(x=0; x<XSIZE; x++)
   {
   switch(mapa[y][x])                    //wybory kolorow poszczegolnych
    {                                    //elementow na mapi
    case ' ': continue;
    case HEROS:   kolor=COLOR_PAIR(COLOR_CYAN) | A_BOLD | A_REVERSE; break;
    case GNOM:    kolor=COLOR_PAIR(COLOR_RED) | A_BOLD; break;
    case DIAMENT: kolor=COLOR_PAIR(COLOR_YELLOW) | A_BOLD; break;
    case DOLAR:
    case DRZEWO:  kolor=COLOR_PAIR(COLOR_GREEN) | A_BOLD; break;
    case SCIANA:  kolor=COLOR_PAIR(COLOR_MAGENTA) | A_BOLD; break;
    case WODA:    kolor=COLOR_PAIR(COLOR_BLUE) | A_BOLD; break;
    case 'o':
    case 'O':     kolor=COLOR_PAIR(COLOR_WHITE) | A_BOLD; break;
    default:      kolor=COLOR_PAIR(COLOR_WHITE);
    }
   mvaddch(gora+y,lewo+x,mapa[y][x] | kolor);
   }

 attrset(COLOR_PAIR(COLOR_CYAN) | A_BOLD);
 mvaddstr(gora,lewo+11,"Strzalki ruch   S scianka   P pauza   H pomoc   Q wyjscie");
 attrset(COLOR_PAIR(COLOR_RED) | A_BOLD);
 mvaddstr(gora,lewo,"ZYCIA=");
 mvaddstr(gora,lewo+72,"LEVEL=");
 mvaddstr(gora+24,lewo,"DIAMENTY=");
 mvaddstr(gora+24,lewo+68,"DOLARY=");
 mvaddstr(gora+24,lewo+25,"POZOSTALO=");

 attrset(COLOR_PAIR(COLOR_YELLOW) | A_BOLD);
 mvprintw(gora,lewo+6,"%2d",zycia);
 mvprintw(gora,lewo+78,"%2d",level);
 mvprintw(gora+24,lewo+9,"%3d",skrzynia);
 mvprintw(gora+24,lewo+75,"%5d",sakwa);
 mvprintw(gora+24,lewo+35,"%2d",pozostalo);
 if(scianka) mvaddstr(gora+24,lewo+46,"[ SCIANKA ]");
 else
  {
  attrset(COLOR_PAIR(sakwa>=50 || skrzynia>=1 ? COLOR_CYAN : COLOR_WHITE));
  mvaddstr(gora+24,lewo+45,"S  50$ lub 1#");
  }
 attrset(COLOR_PAIR(COLOR_MAGENTA));
 refresh();
}

//------------------------------------------------------------------------------------------
static void ramka(int wysokosc)          //tworzenie tabelki
{
 int y, x=(COLS-58)/2, gora=(LINES-wysokosc)/2;
 int dol=gora+wysokosc-1;

 attrset(COLOR_PAIR(COLOR_WHITE) | A_BOLD);
 mvhline(gora,x,'-',58);                 //scianki poziome
 mvhline(dol,x,'-',58);
 for(y=gora+1; y<dol; y++)
  {
  mvhline(y,x+1,' ',56);
  mvaddch(y,x,'|');                       //scianki pionowe
  mvaddch(y,x+57,'|');
  }
 mvaddch(gora,x,'.');                     //narozniki
 mvaddch(gora,x+57,'.');
 mvaddch(dol,x,'`');
 mvaddch(dol,x+57,'\'');
}

static void napis(int wiersz, const char *tekst, int kolor)
{
 attrset(COLOR_PAIR(kolor) | A_BOLD);
 mvaddstr((LINES-1)/2+wiersz,(COLS-(int)strlen(tekst))/2,tekst);
}

static int odpowiedz(int pyt)
{
 int guzik;
 attrset(COLOR_PAIR(COLOR_MAGENTA));
 timeout(-1);
 flushinp();                              //wyczysc wejscie ze smieci otrzymanych
 refresh();
 for(;;)                                  //czekaj dopuki nie nacisnie klawisz "pres zny key" ;)
  {
  guzik=getch();                          //wez zank z kiborda
  if(pyt)
   {
   if(guzik=='t' || guzik=='T') return 1;
   if(guzik=='n' || guzik=='N') return 0;
   }
  else if(guzik==' ' || guzik=='\n' || guzik==KEY_ENTER) return 1;
  }
}

//------------------------------------------------------------------------------------------
int msg_box(const char *komunikat, int pyt)
{
 ramka(7);
 napis(pyt ? 0 : -1,komunikat,COLOR_YELLOW); //napis na srodku ramki
 if(!pyt) napis(1,"ENTER / SPACJA",COLOR_CYAN);
 return odpowiedz(pyt);
}

int koniec_gry(const char *komunikat)
{
 ramka(9);
 napis(-2,komunikat,COLOR_RED);
 napis(0,"Hmmm... jak by ci to powiedziec...",COLOR_YELLOW);
 napis(2,"NIE ZYJESZ!!!    grasz dalej??? T/N",COLOR_CYAN);
 return odpowiedz(1);
}

//------------------------------------------------------------------------------------------
void help(void)
{
 ramka(17);
 napis(-6,"Need help???    R_T_F_M !!!",COLOR_YELLOW);
 napis(-4,"Strzalki   ruch HEROSEM",COLOR_WHITE);
 napis(-3,"S   scianka za HEROSEM po nastepnym kroku",COLOR_WHITE);
 napis(-2,"S ponownie   anuluj   |   Koszt   50$ lub 1#",COLOR_WHITE);
 napis(-1,"P   pauza       H   pomoc       Q   wyjscie",COLOR_WHITE);
 napis(1,"Zbierz polowe bonusow. Kazdy $ i # liczy sie raz.",COLOR_YELLOW);
 napis(2,"$   25 dolarow       #   1 diament",COLOR_GREEN);
 napis(3,"G   GNOM             ~   woda",COLOR_RED);
 napis(4,"GNOMY zjadaja drzewa (*) i zaslaniaja bonusy.",COLOR_WHITE);
 napis(6,"ENTER / SPACJA",COLOR_CYAN);
 odpowiedz(0);
}
