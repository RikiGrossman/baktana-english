// The unicorn: its own head, horn, hooves and coat; the mane and tail are grown as long locks.
// Body, ages, eyes and everything she wears are shared with the tiger.
I float uniEar(V q,float grow){V e=q;e.z=(e.z+.05f)*1.7f-.05f;return cap(e,v(.40f,.46f,-.05f),v(.58f,.97f,-.05f),.165f+grow,.02f,0);}
I float dUniHead(V p){V h=sub(p,HC);V q=v(fabsf(h.x),h.y,h.z);
 float d=ell(h,v(.68f,.63f,.60f));
 d=smin(d,ell(sub(q,v(.34f,-.19f,.12f)),v(.31f,.28f,.33f)),.16f);
 d=smin(d,cap(h,v(0,.10f,.46f),v(0,-.22f,.62f),.16f,.15f,0),.14f);
 float mz=G.muz,mk=1+mz*.8f;
 d=smin(d,ell(sub(h,v(0,-.28f-mz*.25f,.53f+mz*.5f)),v(.30f*mk,.225f*mk,.33f)),.12f);
 if(closedEyes)d=smin(d,len(sub(q,EC))-.172f*G.eye,.04f); else d=smax(d,-(len(sub(q,add(EC,v(0,0,.03f))))-.172f*G.eye),.03f);
 if(!closedEyes)d=smin(d,smax(len(sub(q,EC))-.192f*G.eye,-lidY(q),.012f),.02f);
 float ear=smax(uniEar(q,0),-uniEar(sub(q,v(0,-.02f,.085f)),-.07f),.02f);
 return smin(d,ear,.05f);}
I float uniEarIn(V p){V h=sub(p,HC);V q=v(fabsf(h.x),h.y,h.z);return uniEar(sub(q,v(0,-.02f,.085f)),-.05f);}
I V nostril(void){return v(.165f,-.265f-G.muz*.3f,.79f+G.muz*.7f);}
I float dUniNose(V p){V h=sub(p,HC);V q=v(fabsf(h.x),h.y,h.z);return ell(rotz(sub(q,nostril()),.55f),v(.020f,.038f,.035f));}
I float dHorn(V p){V a=v(0,.55f,.37f),b=add(a,mul(nrm(v(0,.93f,.36f)),.43f+.14f*G.leg));float t;V h=sub(p,HC);float d=cap(h,a,b,.095f,.006f,&t);
 d+=.007f*sinf(t*46+atan2f(h.x,h.z-.37f-.19f*t)*2)*(1-t*.6f);return d*.8f;}
// locks: a path and a thickness, in head space (mane) or body space (tail)
typedef struct{V p[5];float r;int col;}Lock;
static const Lock MANE_L[]={
 {{{.02f,.60f,.30f},{.17f,.69f,.44f},{.35f,.60f,.50f},{.48f,.42f,.47f},{.60f,.33f,.40f}},.12f,0},
 {{{-.03f,.62f,.25f},{-.19f,.68f,.36f},{-.34f,.60f,.42f},{-.44f,.49f,.43f},{-.55f,.47f,.36f}},.09f,1},
 {{{-.10f,.66f,-.05f},{-.62f,.56f,-.02f},{-.76f,.10f,.0f},{-.66f,-.28f,.10f},{-.90f,-.62f,.14f}},.17f,1},
 {{{-.20f,.62f,-.20f},{-.70f,.40f,-.18f},{-.84f,-.04f,-.14f},{-.80f,-.38f,-.06f},{-.68f,-.60f,.0f}},.16f,2},
 {{{-.14f,.60f,.08f},{-.56f,.42f,.05f},{-.68f,.02f,.06f},{-.56f,-.30f,.16f},{-.66f,-.56f,.24f}},.13f,0},
 {{{.10f,.66f,-.08f},{.58f,.56f,-.08f},{.72f,.14f,-.08f},{.64f,-.22f,-.02f},{.84f,-.56f,.06f}},.14f,2},
 {{{.20f,.60f,-.24f},{.66f,.36f,-.24f},{.78f,-.04f,-.20f},{.72f,-.32f,-.14f},{.62f,-.52f,-.08f}},.12f,3}};
static const Lock TAIL_L[]={
 {{{.32f,-.60f,-.3f},{.84f,-.56f,-.2f},{1.06f,-.20f,-.12f},{.98f,.16f,-.08f},{1.16f,.44f,-.05f}},.20f,0},
 {{{.32f,-.66f,-.32f},{.86f,-.74f,-.24f},{1.16f,-.52f,-.14f},{1.16f,-.18f,-.1f},{1.30f,.0f,-.08f}},.14f,2},
 {{{.34f,-.56f,-.34f},{.74f,-.42f,-.28f},{.88f,-.08f,-.2f},{.80f,.24f,-.16f},{.90f,.52f,-.12f}},.12f,1}};
#define NMANE 7
#define NTAIL 3
I V lockAt(const Lock*l,float u){float s=cl(u)*4;int k=(int)fminf(s,3);float t=s-k;V a=l->p[k?k-1:0],b=l->p[k],c=l->p[k+1],d=l->p[k<3?k+2:4];float t2=t*t,t3=t2*t;return mul(add(add(mul(a,-t3+2*t2-t),mul(b,3*t3-5*t2+2)),add(mul(c,-3*t3+4*t2+t),mul(d,t3-t2))),.5f);}
I float lockR(const Lock*l,float u){return l->r*(.45f+.75f*sinf(cl(u*.9f+.08f)*3.1416f))*(1-.55f*u*u);}
static V maneSeg[NMANE][9],tailSeg[NTAIL][9];
static void initLocks(void){for(int i=0;i<NMANE;i++)for(int k=0;k<9;k++)maneSeg[i][k]=lockAt(MANE_L+i,k/8.f);for(int i=0;i<NTAIL;i++)for(int k=0;k<9;k++)tailSeg[i][k]=lockAt(TAIL_L+i,k/8.f);}
I float dLocks(V p,const Lock*l,V seg[][9],int n){V c=sub(p,v(l==MANE_L?0:.85f,l==MANE_L?HC.y-.1f:-.15f,l==MANE_L?HC.z:-.15f));float bb=len(c)-1.3f;if(bb>.2f)return bb;if(l==MANE_L)p=sub(p,HC);float d=9;for(int i=0;i<n;i++)for(int k=0;k<8;k++)d=fminf(d,cap(p,seg[i][k],seg[i][k+1],lockR(l+i,k/8.f)*.7f,lockR(l+i,(k+1)/8.f)*.7f,0));return d;}
I float dMane(V p){return dLocks(p,MANE_L,maneSeg,NMANE);}
I float dUniTail(V p){return dLocks(p,TAIL_L,tailSeg,NTAIL);}
// hooves: cut flat at the floor, no fur on them
I float hooves(V q){float a=smax(ell(sub(q,v(.22f,-.75f,.57f)),v(.155f,.135f,.175f)),-.835f-q.y,.015f),b=smax(ell(sub(q,v(.56f,-.775f,.50f)),v(.14f,.11f,.20f)),-.845f-q.y,.015f);return fminf(a,b);}
I int isHoof(V u){V q=v(fabsf(u.x),u.y,u.z);return u.y<-.70f&&hooves(q)<.012f;}
static inline V uniCoat(V p,int id,float*L_){
 V white=v(.80f,.75f,.74f),shade=v(.66f,.55f,.72f),pink=v(.78f,.40f,.44f),rose=v(.80f,.22f,.32f);
 float n=noise(mul(p,6))-.5f,n2=noise(mul(p,23))-.5f;V c=mix(white,shade,cl(n*.7f+.12f));float Ln=.085f;
 if(id==HEAD){V h=sub(p,HC);float x=fabsf(h.x),y=h.y,z=h.z,mz=G.muz;
  Ln=.045f+.05f*ss(.42f,.72f,x)*ss(.3f,-.2f,y)+.02f*ss(.3f,.5f,y);
  float m=1-ss(.75f,1.15f,hypotf(hypotf(x/(.34f*(1+mz)),(y+.30f+mz*.25f)/.21f),(z-.80f-mz*.6f)/.34f)+n2*.2f);
  c=mix(c,pink,m*.9f);Ln*=1-.65f*m;
  c=mix(c,rose,.5f*(1-ss(.06f,.17f,hypotf(x-.44f,(y+.15f)*1.3f)+n2*.04f))*ss(.2f,.4f,z));
  float ed=len(sub(v(x,y,z),EC));Ln*=.3f+.7f*ss(.17f,.29f,ed);
  if(!closedEyes){float ly=lidY(v(x,y,z));c=mix(c,v(.05f,.025f,.05f),.96f*(1-ss(.178f,.2f,ed))*(ly<0?1:1-ss(.008f,.024f,ly)));}
  else{float t=fabsf(y-(EC.y-.075f+1.7f*(x-.3f)*(x-.3f)));c=mix(c,v(.05f,.025f,.05f),.97f*(1-ss(.014f,.028f,t))*(1-ss(.15f,.175f,fabsf(x-.3f)))*ss(.4f,.5f,z));Ln=fminf(Ln,.03f+.3f*fmaxf(0,ed-.19f));}
  {float t=fabsf(y-(-.415f-mz*.45f+1.7f*x*x))+fmaxf(0,x-.14f);float k=(1-ss(.008f,.018f,t))*ss(.55f,.65f,z);c=mix(c,v(.20f,.05f,.09f),.9f*k);Ln*=1-.5f*k;}
  if(uniEarIn(p)<.02f&&y>.45f){c=mix(v(.80f,.33f,.40f),white,cl(n2*.8f));Ln=.05f;}
  *L_=Ln;return c;}
 float x=fabsf(p.x),y=p.y;Ln=.08f+.06f*ss(.3f,.1f,x)*ss(-.1f,.2f,y);Ln*=1-.55f*ss(-.45f,-.66f,y);Ln+=.035f*ss(-.55f,-.66f,y)*ss(-.70f,-.66f,y);
 *L_=Ln;return c;}
