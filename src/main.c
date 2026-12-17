/* Moth Rush - three gardens before the sun rises */
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#define NIGHT RGB(2,3,8)
#define PEARL RGB(31,30,24)
#define MINT RGB(10,31,24)
#define PINK RGB(31,7,12)
#define GOLD RGB(31,24,6)
const palette_color_t bg[]={
 NIGHT,RGB(6,8,15),RGB(12,15,22),PEARL,
 NIGHT,RGB(3,11,13),RGB(5,20,18),MINT,
 NIGHT,RGB(19,8,4),GOLD,RGB(31,31,19),
 NIGHT,RGB(16,5,11),PINK,RGB(31,13,16),
 NIGHT,RGB(10,7,18),RGB(18,12,28),RGB(26,21,31),
 NIGHT,RGB(16,6,6),RGB(30,14,2),GOLD
};
const palette_color_t sp[]={
 NIGHT,RGB(1,8,12),MINT,PEARL,
 NIGHT,RGB(10,1,5),PINK,PEARL,
 NIGHT,RGB(8,4,17),RGB(16,11,22),RGB(21,18,30),
 NIGHT,RGB(4,18,23),RGB(16,31,31),RGB(31,31,31),
 NIGHT,RGB(19,8,4),GOLD,PEARL
};
const uint8_t tiles[]={
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,16,0,40,16,16,0,0,0,0,0,
0,0,64,0,0,0,0,0,0,0,4,0,0,0,0,0,
0,0,48,0,0,24,0,8,16,8,32,16,64,0,0,0,
0,0,1,0,128,3,64,134,128,108,0,56,16,0,0,0,
1,0,48,3,88,50,72,48,48,1,0,3,0,6,12,0,
0,0,0,126,60,126,60,126,0,126,126,0,0,0,0,0,
0,0,126,0,66,0,66,0,66,0,126,0,0,0,0,0,
0,0,0,0,60,60,126,126,126,126,60,60,0,0,0,0,
0,0,1,0,51,1,3,1,15,1,30,15,24,15,12,3,
0,0,128,0,192,128,204,128,240,128,120,240,24,240,48,192,
7,1,10,7,9,6,6,0,33,0,25,6,7,0,0,0,
224,128,80,224,144,96,96,0,132,0,152,96,224,0,0,0
};
const uint8_t sprites[]={
0,0,8,0,100,0,235,112,231,123,183,122,71,58,91,39,
0,0,16,0,38,0,215,14,231,222,237,222,226,220,218,228,
33,31,90,61,86,57,73,48,48,0,32,0,0,0,0,0,
132,248,90,188,106,156,146,12,12,0,4,0,0,0,0,0,
0,0,8,0,4,0,11,0,23,11,55,26,55,26,55,27,
0,0,16,0,32,0,208,0,232,208,236,216,236,216,236,216,
37,27,38,25,46,25,21,8,20,8,8,0,0,0,0,0,
164,216,100,152,116,152,168,16,40,16,16,0,0,0,0,0,
0,129,153,102,129,126,36,126,189,126,36,90,90,60,0,36,
0,0,24,129,129,126,165,126,60,126,165,90,90,60,0,66,
0,0,16,0,40,16,84,56,40,16,16,0,0,0,0,0,
0,0,0,0,16,0,40,16,16,0,0,0,0,0,0,0
};

const uint8_t letters[][7]={
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},
{31,16,16,30,1,17,14},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},{30,17,17,17,17,17,30},
{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{15,16,16,23,17,17,15},{17,17,17,31,17,17,17},
{14,4,4,4,4,4,14},{7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
{17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},{1,1,2,4,8,16,16}};
const uint8_t bx[]={24,80,136,24,136,24,80,136};
const uint8_t by[]={32,32,32,72,72,112,112,112};
const uint16_t tones[]={1547,1654,1714,1798,1840,1881,1923,1943};
uint8_t buf[16],fx[3],fy[3],stun[3],x,y,collected,count,level,total,best,cool,dash,scene,waitKey,clock8,last,trailX[6],trailY[6];
int8_t dx,dy;
void note(uint16_t pitch,uint8_t env){
 NR21_REG=0x80;NR22_REG=env;NR23_REG=(uint8_t)pitch;NR24_REG=0x80|(pitch>>8);
}
void put(uint8_t a,uint8_t b,uint8_t t,uint8_t p){
 set_bkg_tile_xy(a,b,t);set_bkg_attribute_xy(a,b,p);
}
uint8_t ch(char c){if(c==' ')return 0;if(c=='/')return 52;return c>='A'?26+c-'A':16+c-'0';}
void text(uint8_t a,uint8_t b,const char *s,uint8_t p){while(*s)put(a++,b,ch(*s++),p);}
void score(uint8_t a,uint8_t b,uint8_t n){put(a,b,16+n/10,2);put(a+1,b,16+n%10,2);}
void font(void){
 uint8_t i,j,k,m,r,v,w,q;const char *name="MOTHRUSH";
 for(i=0;i!=37;i++){
  for(j=0;j!=7;j++)buf[j*2]=buf[j*2+1]=letters[i][j]<<2;
  set_bkg_data(16+i,1,buf);
 }
 for(i=0;i!=8;i++)for(k=0;k!=4;k++){
  for(j=0;j!=8;j++){
   r=(k>>1)*8+j;v=r<14?letters[name[i]-'A'+10][r>>1]:0;w=0;
   for(m=0;m!=8;m++){
    q=(k&1)*8+m;
    w<<=1;if(q>=2&&q<12&&((16>>((q-2)>>1))&v))w++;
   }
   buf[j*2]=w;buf[j*2+1]=(r<9)?w:(w|(w>>1));
  }
  set_bkg_data(64+i*4+k,1,buf);
 }
}
void title(uint8_t row){
 uint8_t i,k;
 for(i=0;i!=8;i++)for(k=0;k!=4;k++)put(1+i*2+(i>=4?2:0)+(k&1),row+(k>>1),64+i*4+k,i>=4?5:1);
}
const palette_color_t dark[]={NIGHT,NIGHT,NIGHT,NIGHT};
void reveal(void){
 vsync();set_bkg_palette(0,6,bg);SHOW_SPRITES;
}
void clean(void){
 uint8_t a,b;
 vsync();HIDE_SPRITES;for(a=0;a!=6;a++)set_bkg_palette(a,1,dark);
 for(a=0;a!=20;a++)hide_sprite(a);
 fill_bkg_rect(0,0,20,18,0);
 VBK_REG=1;fill_bkg_rect(0,0,20,18,0);VBK_REG=0;
 for(b=2;b!=16;b++){
  put(0,b,(b%3==0)?5:3,1);put(19,b,(b%3==1)?5:3,1|S_FLIPX);
  for(a=1;a!=19;a++)if(((a*7+b*3)%13)<2)put(a,b,(a&3)?2:1,(a&2)?4:0);
 }
 for(a=0;a!=20;a++){put(a,1,a%4?4:5,1|S_FLIPY);put(a,16,a%4?4:5,1);}
}
void bloom(uint8_t a,uint8_t b,uint8_t erase){
 uint8_t i;for(i=0;i!=4;i++)put(a-1+(i&1),b-1+(i>>1),erase?0:9+i,2);
}
void bug(uint8_t id,uint8_t xx,uint8_t yy,uint8_t tile,uint8_t p){
 set_sprite_prop(id,p);set_sprite_tile(id,tile);move_sprite(id,xx+4,yy+12);
}
void moth(void){
 uint8_t i;for(i=0;i!=4;i++){
  set_sprite_tile(i,((clock8&8)&&!dash?4:0)+i);
  set_sprite_prop(i,dash?3:0);move_sprite(i,x+(i&1)*8,y+8+(i>>1)*8);
 }
}
void menu(uint8_t state){
 scene=state;waitKey=18;dash=0;
 clean();
 text(4,0,"MIDNIGHT JAM",4);
 title(3);
 x=80;y=56;
 bloom(4,7,0);bloom(16,7,0);
 if(state==0){
  text(2,9,"GATHER 24 BLOOMS",2);
  text(2,11,"A DASH STUNS RED",3);
  text(3,14,"START TO PLAY",1);
 }else{
  if(state==2){text(4,9,"CAUGHT AT",3);note(620,0xb5);}
  else {text(4,9,"SUNRISE",1);note(1950,0xa7);}
  score(14,9,total);
  text(6,11,"BEST",0);score(12,11,best);
  text(3,14,"START TO RETRY",1);
 }
 text(4,17,"THREE GROVES",4);
 reveal();
}
void grove(void){
 uint8_t i;
 clean();scene=1;collected=0;count=0;cool=0;dash=0;x=80;y=72;dx=1;dy=0;clock8=0;
 text(1,0,"GROVE",1);put(7,0,17+level,0);text(10,0,"BLOOM",2);text(16,0,"0/8",0);
 text(1,17,"A DASH",1);for(i=0;i!=10;i++)put(9+i,17,6,1);
 for(i=0;i!=8;i++)bloom(bx[i]>>3,by[i]>>3,0);
 for(i=0;i!=6;i++){trailX[i]=x;trailY[i]=y;}
 fx[0]=12;fy[0]=20;fx[1]=148;fy[1]=124;fx[2]=148;fy[2]=20;
 for(i=0;i!=3;i++)stun[i]=0;
 moth();note(1510+level*100,0x83);reveal();
}
uint8_t gap(uint8_t a,uint8_t b){return a>b?a-b:b-a;}
void play(uint8_t keys,uint8_t pressed){
 uint8_t i,d,s,foes,near;int8_t mx,my;
 clock8++;
 for(i=5;i!=0;i--){trailX[i]=trailX[i-1];trailY[i]=trailY[i-1];}
 trailX[0]=x;trailY[0]=y;
 mx=keys&J_LEFT?-1:keys&J_RIGHT?1:0;my=keys&J_UP?-1:keys&J_DOWN?1:0;
 if(!dash&&(mx||my)){dx=mx;dy=my;}
 if(!cool&&(pressed&J_A)){
  dash=8;cool=40;note(940,0xb1);
  for(i=0;i!=10;i++)set_bkg_tile_xy(9+i,17,7);
 }
 if(cool){cool--;if(!(cool&3))set_bkg_tile_xy(18-(cool>>2),17,6);}
 if(dash){d=(dx&&dy)?3:4;x+=dx*d;y+=dy*d;}
 else if(!(mx&&my)|| (clock8&3)){x+=mx;y+=my;}
 if(x<12)x=12;if(x>148)x=148;if(y<20)y=20;if(y>124)y=124;
 for(i=0;i!=3;i++)bug(8+i,trailX[1+i*2],trailY[1+i*2],(dash||i==0)?10:11,dash?3:2);
 moth();
 for(i=0;i!=8;i++){
  if(!(collected&(1<<i))&&gap(x,bx[i])<10&&gap(y,by[i])<10){
   collected|=1<<i;bloom(bx[i]>>3,by[i]>>3,1);
   note(tones[count],0xb3);count++;total++;if(total>best)best=total;
   set_bkg_tile_xy(16,0,16+count);
   if(count==8){level++;if(level==3)menu(3);else grove();return;}
  }
 }
 foes=1+level;
 for(i=0;i!=foes;i++){
  if(stun[i]){stun[i]--;}
  else if((clock8&1)|| (level==2&&!(clock8&3))){
   s=gap(fx[i],x);d=gap(fy[i],y);
   if(s&&((clock8&3)!=1||s>=d))fx[i]+=fx[i]<x?1:-1;
   if(d&&((clock8&3)!=1||d>=s))fy[i]+=fy[i]<y?1:-1;
  }
  near=(gap(x,fx[i])<8&&gap(y,fy[i])<8);
  if(!stun[i]&&near){
   if(dash){stun[i]=85;note(1250,0xb2);}
   else {menu(2);return;}
  }
  bug(4+i,fx[i],fy[i],8+((clock8>>2)&1),stun[i]?((stun[i]<24&&(stun[i]&4))?3:2):1);
 }
 if(dash)dash--;
}
void main(void){
 uint8_t keys,press;
 DISPLAY_OFF;
 NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
 set_bkg_palette(0,6,bg);set_sprite_palette(0,5,sp);
 set_bkg_data(0,13,tiles);set_sprite_data(0,12,sprites);font();
 SHOW_BKG;SHOW_SPRITES;DISPLAY_ON;
 menu(0);
 while(1){
  vsync();keys=joypad();press=keys&~last;last=keys;
  if(scene==1)play(keys,press);
  else{
   clock8++;y=56+((clock8>>4)&1);moth();
   bug(4,48+((clock8>>1)&63),100,8+((clock8>>2)&1),scene==3?2:1);
   if(waitKey)waitKey--;
   else if((press&(J_START|J_A))||(!scene&&(keys&J_START))){level=total=0;grove();}
  }
 }
}
