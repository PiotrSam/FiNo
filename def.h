#define XSIZE 80
#define YSIZE 25
#define MAX_GNOMY 128
#define GNOM_MS 600             // co ile milisekund ruszaja sie GNOMY

#define HEROS   'H'
#define GNOM    'G'
#define WODA    '~'
#define SCIANA  '+'
#define DRZEWO  '*'
#define DIAMENT '#'
#define DOLAR   '$'

extern char mapa[YSIZE][XSIZE];
extern int h_y, h_x, h_y_start, h_x_start;
extern int g_y[MAX_GNOMY], g_x[MAX_GNOMY], g_number;
extern char pod_g[MAX_GNOMY];
extern int sakwa, skrzynia, zycia, level, pozostalo, scianka;

void start_nc(void);
void stop_nc(void);
int wczytaj_mape(const char *filename);
void pokaz_mape(void);
const char *petla_h(int guzik);         //petla obslugi sterowania herosem
const char *petla_g(void);              //petla obslugi ghost'a
void na_start(void);
int msg_box(const char *komunikat, int pyt);
int koniec_gry(const char *komunikat);
void help(void);
void story(const char *filename);
