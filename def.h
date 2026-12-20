#define XSIZE 80
#define YSIZE 25
#define GECZ_DELAJ 1

extern int h_y_start,h_x_start;
extern int g_y[128],g_x[128],g_delay;
extern char mapa[YSIZE][XSIZE];
extern char c_heros;
extern char c_ghost;
extern char c_powietrze;
extern char c_woda;
extern char c_sciana;
extern char c_diament;
extern char c_dolar;
extern char c_droga1,c_droga2,c_droga3,c_droga4,c_droga5;
extern char c_kamien1,c_kamien2;
extern int sakwa,skrzynia,zycia,level;

extern int g_number;
extern int bonusy;

void start_nc(void);
void stop_nc(void);
int wczytaj_mape(char *filename, char map[YSIZE][XSIZE]);
void pokaz_mape(char map[YSIZE][XSIZE]);
void petla_h(void);					//petla obslugi sterowania herosem
void petla_g(void);					//petla obslugi ghost'a
char msg_box(const char *komunikat, bool pyt);
void help(void);
int story(const char *filename, int x,int y);
