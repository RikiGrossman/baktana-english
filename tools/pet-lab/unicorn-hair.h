// long strands that follow each lock, coloured lock by lock with lighter and darker hairs
static V lockColor(int col,float u,float r){static const V base[4]={{.86f,.07f,.34f},{.30f,.10f,.80f},{.02f,.34f,.82f},{.01f,.55f,.46f}};
 float sat=.72f+.2f*G.dark;V c=mix(v(.8f,.75f,.78f),base[col],cl(sat*(.75f+.3f*u)));return mul(c,.7f+.65f*r);}
static void locks(int isTail,int count,float dens){const Lock*l=isTail?TAIL_L:MANE_L;int n=isTail?NTAIL:NMANE;float total=0;for(int i=0;i<n;i++)total+=l[i].r;
 for(int i=0;i<n;i++){int m=count*l[i].r/total;rs=991u*(i+1)+(isTail?7:0);for(int k=0;k<8;k++)rnd();
  for(int s=0;s<m;s++){float u0=rnd()*rnd()*.75f;if(s%3==0)u0=rnd()*.9f;float len_=.28f+.4f*rnd();float a=rnd()*6.2832f,rr=sqrtf(rnd());
   float clump=rnd();float twist=(noise(v(a*2,i*3.1f,rr*4))-.5f)*.8f;float tone=clump<.14f?1.7f:clump<.32f?.15f:noise(v(a*3,i*7.f,rr*5));
   int col=l[i].col;if(noise(v(a*1.3f,i*11.f,.5f))>.68f)col=(col+1)&3;
   V prev,pc;for(int k=0;k<=9;k++){float t=k/9.f,u=fminf(1.04f,u0+len_*t);V c=lockAt(l+i,u),tg=nrm(sub(lockAt(l+i,u+.03f),lockAt(l+i,u-.03f)));
     V e1=nrm(cross(tg,v(0,0,1))),e2=nrm(cross(e1,tg));float an=a+twist*t*2,rad=lockR(l+i,u)*rr*(1+.25f*t*(rnd()-.4f));
     V off=add(mul(e1,cosf(an)*rad),mul(e2,sinf(an)*rad*.75f));V q=add(c,off);
     V nn=nrm(add(off,v(0,0,.04f)));float sh=.35f+.65f*cl(dot(nn,KL)*.8f+.5f);V li=light(nn,sh,.55f+.45f*rr);
     V hv=nrm(add(KL,v(0,0,1)));float th=dot(tg,hv)+.12f*(tone-.8f);float sp=powf(sqrtf(cl(1-th*th)),40);
     V cc=add(had(lockColor(col,u,tone*.6f),mul(li,.42f+.3f*rr)),mul(v(1,.95f,.98f),.24f*sp*sh));
     V w=isTail?ubq(q):uhq(add(HC,q));
     if(k)line(prev,w,dens*(1.25f-.8f*(t-1.f/9)),dens*(1.25f-.8f*t),pc,cc);prev=w;pc=cc;}}}}
static void lashes(void){for(int s=-1;s<=1;s+=2)for(int i=0;i<4;i++){float a=.45f+.24f*i;float r=.19f*G.eye;V p=add(HC,v(s*(EC.x+cosf(a)*r),EC.y+sinf(a)*r*.92f,EC.z+.13f));V d=nrm(v(s*cosf(a*.8f),sinf(a*.8f),.15f));
  for(int k=0;k<8;k++){float t=k/8.f;V q=add(p,mul(d,.011f));d=nrm(add(d,v(0,.09f,0)));V c=v(.03f,.015f,.04f);line(uhq(p),uhq(q),N*2.4f*(1-t)+.6f,N*2.4f*(1-t-.12f)+.6f,c,c);p=q;}}}
