class hero
 { 
 int y,x;
 public:
 hero(int b, int a) {y=b;x=a;};
 
void w_dol(char old)
 {
 if(mapa[y+1][x]!=c_powietrze)
  {
  if(mapa[y+1][x]==c_woda)						//jak w wode
   {
   zycia--;								//zabiera zycie	
   mapa[y][x]=c_powietrze;
   msg_box("Bulbulbul... -1 live ;)",0);
   x=h_x_start;								//wraca na start
   y=h_y_start;								///
   mapa[y][x]=c_heros;							///
   }
  else if(mapa[y+1][x]==c_ghost)					//jak w ghosta
   {
   zycia--;								//zabiera zycie	
   msg_box("kunfu",0);
   sleep(2);
   flushinp();
   }  
  else if(mapa[y+1][x]==c_diament)
   {
   skrzynia+=1;  
   mapa[y][x]=old;
   y++;
   mapa[y][x]=c_heros;
   }
  else if(mapa[y+1][x]==c_dolar)
   {
   sakwa+=25;  
   mapa[y][x]=old;
   y++;
   mapa[y][x]=c_heros;
   }
  }
 else 
  {
  mapa[y][x]=old;
  y++;
  mapa[y][x]=c_heros;
  } 
 }

void w_gore(char old)
 {
 if(mapa[y-1][x]!=c_powietrze)
  {
  if(mapa[y-1][x]==c_woda)						//jak w wode
   {
   zycia--;								//zabiera zycie	
   mapa[y][x]=c_powietrze;
   msg_box("Bulbulbul... -1 live ;)",0);
   x=h_x_start;								//wraca na start
   y=h_y_start;								///
   mapa[y][x]=c_heros;							///
   }
  else if(mapa[y+1][x]==c_ghost)					//jak w ghosta
   {
   zycia--;								//zabiera zycie	
   msg_box("kunfu",0);
   sleep(2);
   flushinp();
   }
  else if(mapa[y-1][x]==c_diament)
   {
   skrzynia+=1;  
   mapa[y][x]=old;
   y--;
   mapa[y][x]=c_heros;
   }
  else if(mapa[y-1][x]==c_dolar)
   {
   sakwa+=25;  
   mapa[y][x]=old;
   y--;
   mapa[y][x]=c_heros;
   }
  }
 else 
  {
  mapa[y][x]=old;
  y--;
  mapa[y][x]=c_heros;
  }
 }

void w_prawo(char old)
 {
 if(mapa[y][x+1]!=c_powietrze)
  {
  if(mapa[y][x+1]==c_woda)						//jak w wode
   {
   zycia--;								//zabiera zycie	
   mapa[y][x]=c_powietrze;
   msg_box("Bulbulbul... -1 live ;)",0);
   x=h_x_start;								//wraca na start
   y=h_y_start;								///
   mapa[y][x]=c_heros;							///
   }
  else if(mapa[y][x+1]==c_ghost)					//jak w ghosta
   {
   zycia--;								//zabiera zycie	
   msg_box("kunfu",0);
   sleep(2);
   flushinp();
   }
  else if(mapa[y][x+1]==c_diament)
   {
   skrzynia+=1;  
   mapa[y][x]=old;
   x++;
   mapa[y][x]=c_heros;
   }
  else if(mapa[y][x+1]==c_dolar)
   {
   sakwa+=25;  
   mapa[y][x]=old;
   x++;
   mapa[y][x]=c_heros;
   }
  }
 else 
  {
  mapa[y][x]=old;
  x++;
  mapa[y][x]=c_heros;
  } 
 }

void w_lewo(char old)
 {
 if(mapa[y][x-1]!=c_powietrze)
  {
  if(mapa[y][x-1]==c_woda)						//jak w wode
   {
   zycia--;								//zabiera zycie	
   mapa[y][x]=c_powietrze;
   msg_box("Bulbulbul... -1 live ;)",0);
   x=h_x_start;								//wraca na start
   y=h_y_start;								///
   mapa[y][x]=c_heros;							///
   }
  else if(mapa[y][x-1]==c_ghost)					//jak w ghosta
   {
   zycia--;								//zabiera zycie	
   msg_box("kunfu",0);
   sleep(2);
   flushinp();
   }
  else if(mapa[y][x-1]==c_diament)
   {
   skrzynia+=1;  
   mapa[y][x]=old;
   x--;
   mapa[y][x]=c_heros;
   }
  else if(mapa[y][x-1]==c_dolar)
   {
   sakwa+=25;  
   mapa[y][x]=old;
   x--;
   mapa[y][x]=c_heros;
   }
  }
 else 
  {
  mapa[y][x]=old;
  x--;
  mapa[y][x]=c_heros;
  } 
 }

void pokaz(void)
 {
 mapa[y][x]=c_heros;
 }
 
void przesun(int b,int a)
 {
 y=b;x=a;
 }
};
