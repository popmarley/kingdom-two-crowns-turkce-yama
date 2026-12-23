// Kingdom Two Crowns Türkçe Yama - yama motoru
// Oyunun hiçbir dosyası bu projede yoktur. Program, kullanıcının kendi oyun dosyasını okur,
// Portekizce (Brezilya) metinlerinin yerine Türkçe çeviriyi, iki yazı tipinin yerine Türkçe harfli hallerini yazar.
#include <windows.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <algorithm>
typedef std::vector<BYTE> Veri; typedef std::wstring Yol;
struct Nesne{ size_t kayit; long long yer; DWORD boy; int sinif; };
struct Dosya{ Veri b; long long basla; std::vector<Nesne> n; };
struct Tr{ std::vector<std::pair<int,std::string>> metin; Veri font[2]; };
enum Durum{ YOK, KURULU_DEGIL, KURULU, UYUMSUZ, ESKI }; // ESKI: yamanın önceki sürümü kurulu
static const int HARFLER=200; static const char*I_NOKTALI="\xD1\x96";
static const char*DOSYA_AD[2]={"resources.assets","sharedassets0.assets"};
static const int METIN_SAYISI=735;
static const unsigned long long EN_OZET=0xb9dc0a7a8de0666cull, FONT_ESKI[2]={0xd3c5a73cc9f4b5c1ull,0x6af9be037fd4cb55ull}; static const DWORD FONT_BOY[2]={25652,18336}; static const unsigned long long FONT_V1[2]={0x4073cf95c2e784f0ull,0xe9831a571fbe302ull}; static const DWORD FONT_V1BOY[2]={25776,18720}; static const char*FONT_AD[2]={"Kingdom","KingdomMenu"};

static unsigned long long ozet(const BYTE*p,size_t n){ unsigned long long a=0xcbf29ce484222325ull; while(n--){a^=*p++;a*=0x100000001b3ull;} return a; }
static long long be(const BYTE*p,int n){ long long v=0; for(int i=0;i<n;i++)v=v<<8|p[i]; return v; }
static void bey(BYTE*p,long long v){ for(int i=7;i>=0;i--){p[i]=(BYTE)v;v>>=8;} }
template<class T> static T le(const BYTE*p){ T v; memcpy(&v,p,sizeof v); return v; }
static bool oku(const Yol&y,Veri&b){ HANDLE h=CreateFileW(y.c_str(),GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,0); if(h==INVALID_HANDLE_VALUE)return false;
  LARGE_INTEGER s; DWORD k=0; bool ok=GetFileSizeEx(h,&s)&&s.QuadPart>64&&s.QuadPart<1LL<<30; if(ok){ b.resize((size_t)s.QuadPart); ok=ReadFile(h,b.data(),(DWORD)b.size(),&k,0)&&k==b.size(); } CloseHandle(h); return ok; }
static bool yaz(const Yol&y,const Veri&b){ HANDLE h=CreateFileW(y.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0); if(h==INVALID_HANDLE_VALUE)return false;
  DWORD k=0; bool ok=WriteFile(h,b.data(),(DWORD)b.size(),&k,0)&&k==b.size()&&FlushFileBuffers(h); DWORD e=GetLastError(); CloseHandle(h); if(!ok){DeleteFileW(y.c_str());SetLastError(e);} return ok; }

// Unity SerializedFile (surum 22, tip agaci yok)
static bool coz(Dosya&d){ const Veri&b=d.b; size_t L=b.size(); if(L<64||be(&b[8],4)!=22||b[16]!=0||be(&b[24],8)!=(long long)L)return false;
  long long meta=be(&b[20],4); d.basla=be(&b[32],8); size_t p=48,e=48+(size_t)meta; if(e>L||d.basla<(long long)e||d.basla>(long long)L)return false;
  while(p<e&&b[p])p++; p++; p+=4; if(p+5>e||b[p++])return false; int t=le<int>(&b[p]); p+=4; if(t<0||t>100000)return false; std::vector<int> c;
  for(int i=0;i<t;i++){ if(p+23>e)return false; int id=le<int>(&b[p]); p+=7; if(id==114)p+=16; p+=16; c.push_back(id); }
  if(p+4>e)return false; int n=le<int>(&b[p]); p+=4; if(n<0||n>5000000)return false;
  for(int i=0;i<n;i++){ p=(p+3)&~(size_t)3; if(p+24>e)return false; Nesne o; o.kayit=p; o.yer=le<long long>(&b[p+8]); o.boy=le<DWORD>(&b[p+16]); int k=le<int>(&b[p+20]); p+=24; if(k<0||k>=t||o.yer<0||d.basla+o.yer+o.boy>(long long)L)return false; o.sinif=c[k]; d.n.push_back(o); }
  return true; }
static const BYTE*veri(const Dosya&d,const Nesne&o){ return &d.b[(size_t)(d.basla+o.yer)]; }
static bool adi(const Dosya&d,const Nesne&o,size_t k,const char*ad){ size_t n=strlen(ad); const BYTE*v=veri(d,o); return o.boy>=k+4+n&&le<DWORD>(v+k)==n&&!memcmp(v+k+4,ad,n); }
// Nesnenin verisini degistir. Yeni veri sigmazsa arkadaki nesneler 16'nin kati kadar kaydirilir.
static void degistir(Dosya&d,size_t i,const Veri&v){ Nesne o=d.n[i]; long long son=(long long)d.b.size()-d.basla; for(auto&x:d.n)if(x.yer>o.yer&&x.yer<son)son=x.yer;
  long long alan=son-o.yer,ek=(long long)v.size()>alan?(((long long)v.size()-alan+15)&~15LL):0; size_t a=(size_t)(d.basla+o.yer);
  if(ek){ d.b.insert(d.b.begin()+(size_t)(d.basla+son),(size_t)ek,0); for(auto&x:d.n)if(x.yer>=son){x.yer+=ek; memcpy(&d.b[x.kayit+8],&x.yer,8);} bey(&d.b[24],(long long)d.b.size()); }
  memset(&d.b[a],0,(size_t)(alan+ek)); memcpy(&d.b[a],v.data(),v.size()); d.n[i].boy=(DWORD)v.size(); memcpy(&d.b[o.kayit+16],&d.n[i].boy,4); }
// Dil nesnesi: 28 bayt baslik, ad, 5 yazi tipi baglantisi, metinler
static bool metinler(const Dosya&d,const Nesne&o,size_t&bas,std::vector<std::string>&s){ const BYTE*v=veri(d,o); size_t p=28; if(o.boy<100)return false; p+=(4+le<DWORD>(v+p)+3)&~3u; p+=60; bas=p; s.clear();
  while(p+4<=o.boy){ size_t n=le<DWORD>(v+p); if(n>o.boy||p+4+n>o.boy)return false; s.emplace_back((const char*)v+p+4,n); p=(p+4+n+3)&~(size_t)3; } return p>=o.boy; }
static int dilbul(const Dosya&d,const char*ad){ for(size_t i=0;i<d.n.size();i++)if(d.n[i].sinif==114&&adi(d,d.n[i],28,ad)){ size_t b; std::vector<std::string> s; if(metinler(d,d.n[i],b,s)&&s.size()==(size_t)METIN_SAYISI)return (int)i; } return -1; }
// Büyük başlıklarda Türkçe harfleri de içeren yazı tipi
static int buyukyazi(const Dosya&d){ for(size_t i=0;i<d.n.size();i++)if(d.n[i].sinif==114&&adi(d,d.n[i],28,"BigText Extra Chars"))return (int)i; return -1; }
static bool fontbul(const Dosya&d,int k,const Tr&t,int&i,size_t&yer,Durum&hal){ for(size_t q=0;q<d.n.size();q++)if(d.n[q].sinif==128&&adi(d,d.n[q],0,FONT_AD[k])){ const Nesne&o=d.n[q]; const BYTE*v=veri(d,o);
    for(size_t p=0;p+4<=o.boy&&p<4096;p+=4){ DWORD n=le<DWORD>(v+p); if(p+4+n>o.boy)continue; if(n==FONT_BOY[k]&&ozet(v+p+4,n)==FONT_ESKI[k]){i=(int)q;yer=p;hal=KURULU_DEGIL;return true;} if(n==FONT_V1BOY[k]&&ozet(v+p+4,n)==FONT_V1[k]){i=(int)q;yer=p;hal=ESKI;return true;} if(n==t.font[k].size()&&!memcmp(v+p+4,t.font[k].data(),n)){i=(int)q;yer=p;hal=KURULU;return true;} } } return false; }
static Durum bak(const Dosya&d,int dosya,const Tr&t){
  if(dosya==0){ int p=dilbul(d,"Portuguese (Brazil)"),e=dilbul(d,"English"); if(p<0||e<0||buyukyazi(d)<0)return UYUMSUZ; size_t b; std::vector<std::string> s; metinler(d,d.n[p],b,s); bool tr=s[0]==t.metin[0].second,yeni=s[HARFLER].find(I_NOKTALI)!=std::string::npos;
    metinler(d,d.n[e],b,s); const Nesne&o=d.n[e]; if(ozet(veri(d,o)+b,o.boy-b)!=EN_OZET)return UYUMSUZ; return !tr?KURULU_DEGIL:yeni?KURULU:ESKI; }
  int i; size_t y; Durum a,b; if(!fontbul(d,0,t,i,y,a)||!fontbul(d,1,t,i,y,b)||a!=b)return UYUMSUZ; return a; }
// Menü yazı tipi yalnızca büyük harflidir ve "i" harfi bütün dillerde noktasız görünür. Diğer dillere dokunmamak için
// Türkçe metinlerde "i" yerine aynı görünen U+0456 kullanılır: normal yazı tipinde "i", menü yazı tipinde "İ" olarak çizilir.
static std::string noktali(const std::string&s){ std::string r; int et=0; for(char c:s){ if(c=='<'||c=='{')et++; if(c=='i'&&!et)r+=I_NOKTALI; else r+=c; if((c=='>'||c=='}')&&et)et--; } return r; }
static void uygula(Dosya&d,int dosya,const Tr&t){
  if(dosya==0){ int p=dilbul(d,"Portuguese (Brazil)"),e=dilbul(d,"English"); size_t b; std::vector<std::string> en,s; metinler(d,d.n[e],b,en); metinler(d,d.n[p],b,s); for(auto&m:t.metin)s[m.first]=m.second=="@EN"?en[m.first]:m.first==HARFLER?m.second+I_NOKTALI+"\xD0\x86":noktali(m.second);
    const BYTE*v=veri(d,d.n[p]); Veri y(v,v+b); memcpy(&y[b-60+12+4],&d.b[d.n[buyukyazi(d)].kayit],8); for(auto&x:s){ DWORD n=(DWORD)x.size(); y.insert(y.end(),(BYTE*)&n,(BYTE*)&n+4); y.insert(y.end(),x.begin(),x.end()); while(y.size()%4)y.push_back(0); } degistir(d,p,y); return; }
  for(int k=0;k<2;k++){ int i; size_t p; Durum h; if(!fontbul(d,k,t,i,p,h)||h==KURULU)continue; const Nesne&o=d.n[i]; const BYTE*v=veri(d,o); Veri y(v,v+p); DWORD n=(DWORD)t.font[k].size(); y.insert(y.end(),(BYTE*)&n,(BYTE*)&n+4); y.insert(y.end(),t.font[k].begin(),t.font[k].end()); while(y.size()%4)y.push_back(0);
    y.insert(y.end(),v+((p+4+le<DWORD>(v+p)+3)&~(size_t)3),v+o.boy); degistir(d,i,y); } }
static bool ceviri(const char*p,size_t n,Tr&t){ const char*e=p+n; while(p<e){ const char*q=(const char*)memchr(p,'\n',e-p); if(!q)q=e; const char*a=(const char*)memchr(p,'|',q-p); if(a){ int no=atoi(p); std::string s; for(const char*c=a+1;c<q;c++){ if(*c=='\r')continue; if(*c=='\\'&&c+1<q){ c++; s+=*c=='n'?'\n':*c=='r'?'\r':*c; } else s+=*c; } if(no<0||no>=METIN_SAYISI)return false; t.metin.push_back({no,s}); } p=q+1; } return !t.metin.empty()&&t.metin[0].first==0; }

// --- Kurma ve kaldirma. klasor: ...\KingdomTwoCrowns_Data
static Yol birles(const Yol&k,int i,const wchar_t*ek=L""){ std::string a=DOSYA_AD[i]; return k+L"\\"+Yol(a.begin(),a.end())+ek; }
static bool varmi(const Yol&y){ return GetFileAttributesW(y.c_str())!=INVALID_FILE_ATTRIBUTES; }
static Durum durum(const Yol&k,const Tr&t,Durum*tek=0){ Durum r[2]; for(int i=0;i<2;i++){ Dosya d; r[i]=!oku(birles(k,i),d.b)?YOK:!coz(d)?UYUMSUZ:bak(d,i,t); if(tek)tek[i]=r[i]; }
  if(r[0]==YOK||r[1]==YOK)return YOK; if(r[0]==UYUMSUZ||r[1]==UYUMSUZ)return UYUMSUZ; if(r[0]==KURULU_DEGIL||r[1]==KURULU_DEGIL)return KURULU_DEGIL; return r[0]==KURULU&&r[1]==KURULU?KURULU:ESKI; }
// 0: tamam, 1: uyumsuz, 2: yazma izni yok, 3: disk dolu, 4: dosya kullanimda, 5: diger, 6: yedek yok
static int hata(){ DWORD e=GetLastError(); return e==ERROR_ACCESS_DENIED?2:e==ERROR_DISK_FULL||e==ERROR_HANDLE_DISK_FULL?3:e==ERROR_SHARING_VIOLATION?4:5; }
static int kur(const Yol&k,const Tr&t){ bool is[2]={},es[2]={}; int r=0;
  for(int i=0;i<2&&!r;i++){ Dosya d; if(!oku(birles(k,i),d.b)){r=hata();break;} if(!coz(d)){r=1;break;} Durum s=bak(d,i,t); if(s==KURULU)continue; if(s!=KURULU_DEGIL&&s!=ESKI){r=1;break;} es[i]=s==ESKI;
    uygula(d,i,t); Dosya c; c.b=d.b; if(!coz(c)||c.n.size()!=d.n.size()||bak(c,i,t)!=KURULU){r=1;break;} if(!yaz(birles(k,i,L".yeni"),d.b)){r=hata();break;} is[i]=true; }
  int j=0; for(;j<2&&!r;j++)if(is[j]){ Yol a=birles(k,j),y=birles(k,j,es[j]?L".eski":L".yedek"); if(!MoveFileExW(a.c_str(),y.c_str(),MOVEFILE_REPLACE_EXISTING)){r=hata();break;} if(!MoveFileExW(birles(k,j,L".yeni").c_str(),a.c_str(),MOVEFILE_REPLACE_EXISTING)){r=hata();MoveFileExW(y.c_str(),a.c_str(),0);break;} }
  if(r){ for(int i=0;i<j&&i<2;i++)if(is[i])MoveFileExW(birles(k,i,es[i]?L".eski":L".yedek").c_str(),birles(k,i).c_str(),MOVEFILE_REPLACE_EXISTING); for(int i=0;i<2;i++)DeleteFileW(birles(k,i,L".yeni").c_str()); }
  for(int i=0;i<2;i++)if(es[i]&&!r)DeleteFileW(birles(k,i,L".eski").c_str()); // asıl yedek (.yedek) olduğu gibi kalır
  return r; }
static int kaldir(const Yol&k,const Tr&t){ Durum s[2]; durum(k,t,s); for(int i=0;i<2;i++)if(s[i]==KURULU||s[i]==ESKI){ Dosya d; if(!oku(birles(k,i,L".yedek"),d.b)||!coz(d)||bak(d,i,t)!=KURULU_DEGIL)return 6; }
  for(int i=0;i<2;i++)if((s[i]==KURULU||s[i]==ESKI)&&!MoveFileExW(birles(k,i,L".yedek").c_str(),birles(k,i).c_str(),MOVEFILE_REPLACE_EXISTING))return hata(); return 0; }
