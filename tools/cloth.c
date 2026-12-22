// 정밀 천 시뮬레이션 (XPBD, 서브스텝 1회 반복). 단위: mm · kg · s
// 빌드: tools/build-cloth.sh
typedef float f; typedef unsigned u32;
#define EXP(n) __attribute__((export_name(#n)))
#define SQ __builtin_sqrtf
extern unsigned char __heap_base;
static u32 top;
EXP(reset) void reset(void){top=(u32)&__heap_base;}
EXP(alloc) u32 alloc(u32 n){top=(top+15)&~15u;u32 p=top;top+=n;u32 have=__builtin_wasm_memory_size(0)*65536u;if(top>have)__builtin_wasm_memory_grow(0,(top-have+65535)/65536);return p;}
static int N,NE,NB,NS,NP,NC,nx,ny,nz; static f lox,loy,loz,sh;
static f *X,*P,*W,*Es,*Bk,*Bc,*Sw,*Th,*R2,*Py; static int *Ei,*Bi,*Si,*Pi,*Cp; static short*Pid; static unsigned char*Ns; static signed char*Sd;
static int *Ta; static f *Tl; static int capC; static int *head,*nxt;
#define HS 65536
EXP(setMesh) void setMesh(int n,f*x,f*p,f*w,f*th,f*r2,short*pid,unsigned char*ns){N=n;X=x;P=p;W=w;Th=th;R2=r2;Pid=pid;Ns=ns;}
EXP(setCons) void setCons(int ne,int*ei,f*es,int nb,int*bi,f*bk,f*bc,int nS,int*si,f*sw,int np,int*pi,f*py){NE=ne;Ei=ei;Es=es;NB=nb;Bi=bi;Bk=bk;Bc=bc;NS=nS;Si=si;Sw=sw;NP=np;Pi=pi;Py=py;}
EXP(setSdf) void setSdf(signed char*s,int a,int b,int c,f x,f y,f z,f h){Sd=s;nx=a;ny=b;nz=c;lox=x;loy=y;loz=z;sh=h;}
EXP(setPairs) void setPairs(int*c,int cap,int*h,int*nn){Cp=c;capC=cap;head=h;nxt=nn;}
EXP(setTether) void setTether(int*a,f*l){Ta=a;Tl=l;}
static inline f sdf(f x,f y,f z){f a=(x-lox)/sh,b=(y-loy)/sh,c=(z-loz)/sh;if(a<0||b<0||c<0||a>nx-1.001f||b>ny-1.001f||c>nz-1.001f)return 127;
 int i=a,j=b,k=c;a-=i;b-=j;c-=k;const signed char*q=Sd+(k*ny+j)*nx+i;int r=nx,s=nx*ny;
 f p0=q[0]+(q[1]-q[0])*a,p1=q[r]+(q[r+1]-q[r])*a,p2=q[s]+(q[s+1]-q[s])*a,p3=q[s+r]+(q[s+r+1]-q[s+r])*a;p0+=(p1-p0)*b;p2+=(p3-p2)*b;return p0+(p2-p0)*c;}
static inline int fl(f x){int i=(int)x;return x<i?i-1:i;}
static inline u32 hk(int a,int b,int c){return ((u32)(a*73856093)^(u32)(b*19349663)^(u32)(c*83492791))&(HS-1);}
// 자기충돌 후보쌍: 반경 rad 안, 같은 천에서 원래 가까운 점(rest)과 봉제선 부근은 제외
EXP(pairs) int pairs(f rad,f rest){f inv=1/rad,r2=rad*rad,q2=rest*rest;for(int i=0;i<HS;i++)head[i]=-1;int n=0;
 for(int i=0;i<N;i++){f*a=X+i*3;int cx=fl(a[0]*inv),cy=fl(a[1]*inv),cz=fl(a[2]*inv);
  for(int dx=-1;dx<2;dx++)for(int dy=-1;dy<2;dy++)for(int dz=-1;dz<2;dz++)for(int j=head[hk(cx+dx,cy+dy,cz+dz)];j>=0;j=nxt[j]){f*b=X+j*3;
   if(fl(b[0]*inv)!=cx+dx||fl(b[1]*inv)!=cy+dy||fl(b[2]*inv)!=cz+dz)continue;
   f x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];if(x*x+y*y+z*z>r2)continue;if(Ns[i]&&Ns[j])continue;
   if(Pid[i]==Pid[j]){f u=R2[i*2]-R2[j*2],v=R2[i*2+1]-R2[j*2+1];if(u*u+v*v<q2)continue;}
   if(n<capC){Cp[n*2]=i;Cp[n*2+1]=j;n++;}}
  u32 k=hk(cx,cy,cz);nxt[i]=head[k];head[k]=i;}
 return NC=n;}
// 평균 속도(mm/s)를 돌려줌
EXP(run) f run(int ns,f dt,f g,f damp,f th,f mu,f vmax){f sp=0;f idt=1/dt,i2=idt*idt;
 for(int s=0;s<ns;s++){
  for(int i=0;i<N*3;i+=3){for(int c=0;c<3;c++){f v=(X[i+c]-P[i+c])*damp;P[i+c]=X[i+c];X[i+c]+=v;}X[i+1]+=g*dt*dt;if(W[i/3]==0){X[i]=P[i];X[i+1]=P[i+1];X[i+2]=P[i+2];}}
  for(int e=0;e<NE;e++){int a=Ei[e*2],b=Ei[e*2+1];f*p=X+a*3,*q=X+b*3;f x=q[0]-p[0],y=q[1]-p[1],z=q[2]-p[2];f d=SQ(x*x+y*y+z*z)+1e-6f,r=Es[e*3];f k=d>r?Es[e*3+1]:Es[e*3+2];f wa=W[a],wb=W[b];f l=(d-r)/((wa+wb+k*i2)*d);
   p[0]+=x*l*wa;p[1]+=y*l*wa;p[2]+=z*l*wa;q[0]-=x*l*wb;q[1]-=y*l*wb;q[2]-=z*l*wb;}
  for(int e=0;e<NB;e++){int*v=Bi+e*4;f*k=Bk+e*4;f x=0,y=0,z=0,w=0;for(int j=0;j<4;j++){f*p=X+v[j]*3;x+=k[j]*p[0];y+=k[j]*p[1];z+=k[j]*p[2];w+=k[j]*k[j]*W[v[j]];}
   if(w<=0)continue;f l=-1/(w+Bc[e]*i2);for(int j=0;j<4;j++){f*p=X+v[j]*3;f m=l*k[j]*W[v[j]];p[0]+=x*m;p[1]+=y*m;p[2]+=z*m;}}
  for(int e=0;e<NC;e++){int a=Cp[e*2],b=Cp[e*2+1];f*p=X+a*3,*q=X+b*3;f x=q[0]-p[0],y=q[1]-p[1],z=q[2]-p[2],d2=x*x+y*y+z*z;if(d2>=th*th||d2<1e-8f)continue;f d=SQ(d2),l=(d-th)/d*0.25f;
   p[0]+=x*l;p[1]+=y*l;p[2]+=z*l;q[0]-=x*l;q[1]-=y*l;q[2]-=z*l;
   // 천끼리 마찰
   for(int c=0;c<3;c++){f va=p[c]-P[a*3+c],vb=q[c]-P[b*3+c],m=(vb-va)*0.1f;p[c]+=m;q[c]-=m;}}
  for(int r=0;r<2;r++)for(int e=0;e<NS;e++){int a=Si[e*3],b=Si[e*3+1],c=Si[e*3+2];f t=Sw[e],u=1-t;f*p=X+a*3,*q=X+b*3,*o=X+c*3;f ma=W[a]>0,mb=W[b]>0,mc=W[c]>0,w=ma+u*u*mb+t*t*mc;if(w<1e-3f)continue;w=1/w;
   for(int j=0;j<3;j++){f d=(p[j]-u*q[j]-t*o[j])*w;if(d>2)d=2;if(d<-2)d=-2;p[j]-=d*ma;q[j]+=d*u*mb;o[j]+=d*t*mc;}}
  // 늘어짐 방지 줄
  if(Ta)for(int i=0;i<N;i++){int a=Ta[i];if(a<0)continue;f*p=X+i*3,*q=X+a*3;f x=p[0]-q[0],y=p[1]-q[1],z=p[2]-q[2],d2=x*x+y*y+z*z,L=Tl[i];if(d2<=L*L)continue;f k=(1-L/SQ(d2))*0.5f;p[0]-=x*k;p[1]-=y*k;p[2]-=z*k;}
  for(int e=0;e<NP;e++){f*p=X+Pi[e]*3+1;if(*p<Py[e])*p=Py[e];}
  for(int i=0;i<N;i++){f*p=X+i*3,*o=P+i*3;if(W[i]==0){p[0]=o[0];p[1]=o[1];p[2]=o[2];continue;}f T=Th[i],d=sdf(p[0],p[1],p[2]);
   if(d<T){f h=5;f x=sdf(p[0]+h,p[1],p[2])-sdf(p[0]-h,p[1],p[2]),y=sdf(p[0],p[1]+h,p[2])-sdf(p[0],p[1]-h,p[2]),z=sdf(p[0],p[1],p[2]+h)-sdf(p[0],p[1],p[2]-h);f l=SQ(x*x+y*y+z*z);
    if(l>1e-4f){x/=l;y/=l;z/=l;f m=T-d;if(m>3)m=3;p[0]+=x*m;p[1]+=y*m;p[2]+=z*m;
     f a=p[0]-o[0],b=p[1]-o[1],c=p[2]-o[2],vn=a*x+b*y+c*z;a-=vn*x;b-=vn*y;c-=vn*z;f vt=SQ(a*a+b*b+c*c)+1e-9f,k=mu*m/vt;if(k>1)k=1;p[0]-=a*k;p[1]-=b*k;p[2]-=c*k;}}
   f a=p[0]-o[0],b=p[1]-o[1],c=p[2]-o[2],v=SQ(a*a+b*b+c*c),L=vmax*dt;if(v>L){f k=1-L/v;o[0]+=a*k;o[1]+=b*k;o[2]+=c*k;v=L;}if(s==ns-1)sp+=v*idt;}
 }return sp/N;}
