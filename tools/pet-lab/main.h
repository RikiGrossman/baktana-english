// pet SIZE SS STAGE layer...   writes STAGE_layer.pam (layers: tail body head blink egg cracked, or an item name)
int main(int argc,char**a){if(argc<5){fprintf(stderr,"usage: pet size supersample cub|teen|adult|legend layer...\n");return 1;}
 int s=atoi(a[1]);N=atoi(a[2]);G=AGES[0];for(int i=0;i<4;i++)if(!strcmp(a[3],AGES[i].name))G=AGES[i];
 W=H=s*N;{const char*e=getenv("PET");UNI=e&&!strcmp(e,"unicorn");}initTail();initLocks();SC=W/3.3f*G.zoom;CO.y=-.87f+(.55f+.87f)/G.zoom;
 KL=nrm(v(-.55f,.75f,.65f));FL=nrm(v(.8f,.1f,.6f));RL=nrm(v(.55f,.45f,-.75f));
 C=malloc(12L*W*H);Z=malloc(4L*W*H);A=malloc(4L*W*H);
 float wd=2.6f*W/2400.f;float cn=powf(fminf(1,W/2400.f),1.3f); // fewer strands for small previews
 int crown=UNI?HORN|MANE:0,all=TAIL|BODY|HEAD|EYE|NOSE|crown;V hl=v(-1,.3f,-.5f),hh=v(1,2,1.15f+G.muz);
 for(int li=4;li<argc;li++){const char*w=a[li];clr();RECEIVE=0;curItem=0;closedEyes=0;SC=W/3.3f*G.zoom;CO.y=-.87f+(.55f+.87f)/G.zoom;
  if(!strcmp(w,"tail")){if(UNI){locks(1,26000*fmaxf(cn,.3f),wd*.9f);}else{surf(TAIL,0,TAIL|BODY);fur(TAIL,1500000*cn,TAIL|BODY,ubq(v(.15f,-.85f,-.5f)),ubq(v(1.35f,.65f,.2f)),wd);}}
  else if(!strcmp(w,"body")){surf(BODY,0,all);fur(BODY,3200000*cn*(1+.7f*G.leg),BODY|HEAD,ubq(v(-.85f,-.95f,-.5f)),ubq(v(.85f,.75f,.95f)),wd*(UNI?.85f:1));}
  else if(!strcmp(w,"head")||!strcmp(w,"blink")){closedEyes=w[0]=='b';int m=closedEyes?HEAD|NOSE:HEAD|EYE|NOSE;m|=UNI?HORN:0;surf(m,UNI?MANE:0,m|crown);
   if(UNI){fur(HEAD,4200000*cn,m|crown,uhq(hl),uhq(hh),wd*.85f);locks(0,42000*fmaxf(cn,.3f),wd*.9f);if(!closedEyes)lashes();}else{fur(HEAD,4200000*cn,m,uhq(hl),uhq(hh),wd);whiskers();}}
  else{for(int i=1;i<NITEMS;i++)if(!strcmp(w,ITEM_NAMES[i]))curItem=i;if(!curItem){fprintf(stderr,"unknown layer %s\n",w);return 1;}
   RECEIVE=1;SC=W/3.3f*G.zoom;CO.y=-.87f+(.55f+.87f)/G.zoom;
   if(isFood(curItem)){SC=W/1.08f;CO.y=.55f;}
   if(curItem==EGG||curItem==CRACKED||isFood(curItem)){RECEIVE=0;surf(ITEM,0,ITEM);}
   else if(curItem==HALO)surf(ITEM,HEAD|crown,ITEM|HEAD|crown);
   else if(onHead(curItem))surf(ITEM,HEAD|crown,ITEM|HEAD|crown);
   else{surf(ITEM,BODY,ITEM|BODY|HEAD);if(curItem==SCARF)fuzz(60000*cn,ITEM|BODY|HEAD);}}
  char f[64];snprintf(f,sizeof f,"%s_%s.pam",G.name,w);save(f);}
 return 0;}
