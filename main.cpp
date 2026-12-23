// Kingdom Two Crowns Türkçe Yama - pencere
#ifndef UNICODE
#define UNICODE
#endif
#include "yama.h"
#include <windowsx.h>
#include <objidl.h>
#include <gdiplus.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <tlhelp32.h>
using namespace Gdiplus;
#define SURUM L"1.1"
#define SAYFA L"https://github.com/popmarley/kingdom-two-crowns-turkce-yama"
#define WM_BITTI (WM_APP+1)
static HWND win; static int D=96,hot=-1,down=-1,mesgul,tur; static Image*icon; static Tr tr; static Yol klasor; static Durum drm=YOK; static wchar_t yazi[200]; static int renk;
enum{B_SEC,B_KUR,B_KAL,B_LINK,B_N};
static const int W0=460,H0=352;
static const RectF R[B_N]={RectF(352,112,72,34),RectF(20,244,262,46),RectF(294,244,146,46),RectF(150,314,160,22)};
static const Color BG(255,17,26,33),CARD(255,25,37,46),LINE(255,43,59,70),BTN(255,36,51,61),BTNH(255,52,70,82),TX(255,238,234,222),DIM(255,150,167,176),GOLD(255,242,184,59),GOLD2(255,255,205,96),GOLD3(255,214,155,34),INK(255,33,24,6),GRN(255,104,196,136),RED(255,230,122,96),OFF(255,96,112,121);
static void inv(){ InvalidateRect(win,0,FALSE); }
static void soyle(const wchar_t*t,int r){ lstrcpynW(yazi,t,200); renk=r; inv(); }
static bool oyunacik(){ bool r=false; HANDLE h=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0); PROCESSENTRY32W e; e.dwSize=sizeof e; if(Process32FirstW(h,&e))do if(!lstrcmpiW(e.szExeFile,L"KingdomTwoCrowns.exe"))r=true; while(Process32NextW(h,&e)); CloseHandle(h); return r; }
static bool uygunmu(const Yol&k){ return varmi(k+L"\\resources.assets")&&varmi(k+L"\\sharedassets0.assets"); }
static bool dene(Yol k){ while(!k.empty()&&k.back()==L'\\')k.pop_back(); if(PathFileExistsW((k+L"\\KingdomTwoCrowns_Data").c_str()))k+=L"\\KingdomTwoCrowns_Data"; const wchar_t*s=PathFindFileNameW(k.c_str()); if(lstrcmpiW(s,L"KingdomTwoCrowns_Data")||!uygunmu(k))return false; klasor=k; return true; }
// Oyunu Steam kütüphanelerinde ara
static void ara(){ wchar_t p[MAX_PATH]; GetModuleFileNameW(0,p,MAX_PATH); for(int i=0;i<3;i++){ PathRemoveFileSpecW(p); if(dene(p))return; }
  DWORD n=sizeof p; if(RegGetValueW(HKEY_CURRENT_USER,L"Software\\Valve\\Steam",L"SteamPath",RRF_RT_REG_SZ,0,p,&n))return; for(wchar_t*c=p;*c;c++)if(*c==L'/')*c=L'\\';
  Yol s=p,o=L"\\steamapps\\common\\Kingdom Two Crowns"; if(dene(s+o))return; Veri b; if(!oku(s+L"\\steamapps\\libraryfolders.vdf",b))return; b.push_back(0);
  for(const char*c=(const char*)b.data();(c=strstr(c,"\"path\""));){ c+=6; const char*a=strchr(c,'"'); if(!a)break; std::string t; for(a++;*a&&*a!='"';a++){ if(*a=='\\'&&a[1]=='\\')a++; t+=*a; } wchar_t w[MAX_PATH]; int k=MultiByteToWideChar(CP_UTF8,0,t.c_str(),-1,w,MAX_PATH); if(k&&dene(Yol(w)+o))return; c=a; } }
static void sec(){ IFileOpenDialog*f=0; if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,0,CLSCTX_ALL,IID_IFileOpenDialog,(void**)&f)))return; DWORD o; f->GetOptions(&o); f->SetOptions(o|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM); f->SetTitle(L"Kingdom Two Crowns klasörünü seç");
  if(SUCCEEDED(f->Show(win))){ IShellItem*i=0; wchar_t*p=0; if(SUCCEEDED(f->GetResult(&i))){ if(SUCCEEDED(i->GetDisplayName(SIGDN_FILESYSPATH,&p))){ if(dene(p)){mesgul=1;tur=0;} else soyle(L"Bu klasörde oyun bulunamadı.",2); CoTaskMemFree(p); } i->Release(); } } f->Release(); }
static void durumyaz(){ if(drm==KURULU)soyle(L"Türkçe yama kurulu. Oyunda Dil menüsünden Türkçe'yi seç.",1); else if(drm==ESKI)soyle(L"Yamanın eski sürümü kurulu, güncellemeye hazır.",0); else if(drm==KURULU_DEGIL)soyle(L"Oyun bulundu, yama kurulmaya hazır.",0); else if(drm==UYUMSUZ)soyle(L"Oyunun bu sürümü desteklenmiyor. Yamanın yeni sürümüne bak.",2); else soyle(L"Oyun bulunamadı. Klasörü \"Seç\" düğmesiyle göster.",2); }
static DWORD WINAPI is(LPVOID){ int r=0; if(tur==1)r=kur(klasor,tr); if(tur==2)r=kaldir(klasor,tr); drm=durum(klasor,tr); PostMessageW(win,WM_BITTI,r,0); return 0; }
static void basla(int t){ if(t&&oyunacik()){soyle(L"Önce oyunu kapat, sonra tekrar dene.",2);return;} mesgul=1; tur=t; soyle(t==1?L"Yama kuruluyor…":t==2?L"Yama kaldırılıyor…":L"Oyun dosyaları kontrol ediliyor…",0); CloseHandle(CreateThread(0,0,is,0,0,0)); }
static bool acik(int i){ return i==B_LINK||(!mesgul&&(i==B_SEC||(i==B_KUR&&(drm==KURULU_DEGIL||drm==ESKI))||(i==B_KAL&&(drm==KURULU||drm==ESKI)))); }

static void rr(GraphicsPath&p,RectF r,float d){ p.AddArc(r.X,r.Y,d,d,180,90);p.AddArc(r.GetRight()-d,r.Y,d,d,270,90);p.AddArc(r.GetRight()-d,r.GetBottom()-d,d,d,0,90);p.AddArc(r.X,r.GetBottom()-d,d,d,90,90);p.CloseFigure(); }
static void box(Graphics&g,RectF r,float rad,Color f,const Color*ln=0){ GraphicsPath p; rr(p,r,rad*2); SolidBrush b(f); g.FillPath(&b,&p); if(ln){Pen q(*ln,1);g.DrawPath(&q,&p);} }
static void txt(Graphics&g,const wchar_t*s,RectF r,float px,int bold,Color c,int al=0,int yol=0){
  static const wchar_t*fn=0,*fb=0; if(!fn){ const wchar_t*k[]={L"Segoe UI",L"Open Sans",L"Tahoma",L"Arial"}; fn=k[3]; for(int i=0;i<4;i++){FontFamily q(k[i]); if(q.IsAvailable()){fn=k[i];break;}} FontFamily q(L"Segoe UI Semibold"); if(q.IsAvailable())fb=L"Segoe UI Semibold"; }
  Font f(bold&&fb?fb:fn,px,bold&&!fb?FontStyleBold:0,UnitPixel); StringFormat sf(StringFormat::GenericTypographic()); sf.SetAlignment(al?StringAlignmentCenter:StringAlignmentNear); sf.SetLineAlignment(StringAlignmentCenter); if(yol<2)sf.SetFormatFlags(StringFormatFlagsNoWrap); else sf.SetFormatFlags(0); if(yol==1)sf.SetTrimming(StringTrimmingEllipsisPath); SolidBrush b(c); g.DrawString(s,-1,&f,r,&sf,&b); }
static void dugme(Graphics&g,int i,const wchar_t*s,int altin){ bool a=acik(i),h=hot==i&&a,d=down==i&&a; box(g,R[i],10,!a?Color(255,29,41,50):altin?(d?GOLD3:h?GOLD2:GOLD):(d?LINE:h?BTNH:BTN)); txt(g,s,R[i],i==B_SEC?13.5f:15.f,1,!a?OFF:altin?INK:TX,1); }
static void scene(Graphics&g){
  if(icon)g.DrawImage(icon,RectF(20,20,48,48)); txt(g,L"Kingdom Two Crowns Türkçe Yama",RectF(82,20,360,28),18.5f,1,TX); txt(g,L"Sürüm " SURUM L"  ·  Pop Marley",RectF(82,46,300,20),13,0,DIM);
  box(g,RectF(20,88,420,70),12,CARD,&LINE); txt(g,L"Oyun klasörü",RectF(36,97,200,20),12.5f,0,DIM); Yol k=klasor; size_t q=k.rfind(L"\\KingdomTwoCrowns_Data"); if(q!=Yol::npos)k.resize(q); txt(g,klasor.empty()?L"Bulunamadı":k.c_str(),RectF(36,120,304,24),14,0,TX,0,1); dugme(g,B_SEC,L"Seç",0);
  box(g,RectF(20,170,420,58),12,CARD,&LINE); SolidBrush b(renk==1?GRN:renk==2?RED:DIM); g.FillEllipse(&b,37.f,195.f,8.f,8.f); txt(g,yazi,RectF(56,174,374,50),14,0,TX,0,2);
  dugme(g,B_KUR,drm==KURULU?L"Kurulu":drm==ESKI?L"Yamayı Güncelle":L"Yamayı Kur",1); dugme(g,B_KAL,L"Kaldır",0);
  Color c=hot==B_LINK?Color(255,160,214,255):Color(255,110,182,240); txt(g,L"github.com/popmarley",R[B_LINK],13.5f,0,c,1); }
// 4x4 büyük çizip küçültme: her ekranda pürüzsüz yazı ve kenar
static void paint(HDC dc){ enum{N=4}; RECT rc; GetClientRect(win,&rc); int w=rc.right,h=rc.bottom; if(w<1||h<1)return; std::vector<BYTE> big((size_t)w*N*4*h*N),sm((size_t)w*4*h);
  { Bitmap bm(w*N,h*N,w*N*4,PixelFormat32bppRGB,big.data()); Graphics g(&bm); g.SetSmoothingMode(SmoothingModeAntiAlias); g.SetTextRenderingHint(TextRenderingHintAntiAlias); g.SetInterpolationMode(InterpolationModeHighQualityBicubic); g.SetPixelOffsetMode(PixelOffsetModeHalf); g.Clear(BG); g.ScaleTransform(N*D/96.f,N*D/96.f); scene(g); }
  int bs=w*N*4; for(int y=0;y<h;y++)for(int x=0;x<w;x++){ unsigned a=8,b=8,c=8; for(int j=0;j<N;j++){BYTE*p=&big[(size_t)(y*N+j)*bs+x*N*4]; for(int i=0;i<N;i++,p+=4){a+=p[0];b+=p[1];c+=p[2];}} BYTE*o=&sm[(size_t)(y*w+x)*4]; o[0]=a>>4;o[1]=b>>4;o[2]=c>>4;o[3]=255; }
  BITMAPINFO bi={}; bi.bmiHeader.biSize=sizeof bi.bmiHeader; bi.bmiHeader.biWidth=w; bi.bmiHeader.biHeight=-h; bi.bmiHeader.biPlanes=1; bi.bmiHeader.biBitCount=32; SetDIBitsToDevice(dc,0,0,w,h,0,0,0,h,sm.data(),&bi,DIB_RGB_COLORS); }
static int hit(LPARAM l){ float x=GET_X_LPARAM(l)*96.f/D,y=GET_Y_LPARAM(l)*96.f/D; for(int i=0;i<B_N;i++)if(acik(i)&&R[i].Contains(x,y))return i; return -1; }
static LRESULT CALLBACK wp(HWND h,UINT m,WPARAM w,LPARAM l){ switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);paint(d);EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_BITTI:{ mesgul=0; static const wchar_t*H[]={0,L"Oyunun bu sürümü desteklenmiyor. Hiçbir dosya değiştirilmedi.",L"Oyun klasörüne yazılamadı. Programa sağ tıklayıp yönetici olarak çalıştır.",L"Diskte yeterli yer yok. En az 300 MB boş yer aç.",L"Dosyalar kullanımda. Oyunu kapatıp tekrar dene.",L"İşlem tamamlanamadı. Steam'den dosya bütünlüğünü doğrulayıp tekrar dene.",L"Yedek bulunamadı. Steam'den oyun dosyalarının bütünlüğünü doğrularsan yama kalkar."};
    if(w)soyle(H[w<7?w:5],2); else if(tur==2&&drm==KURULU_DEGIL)soyle(L"Yama kaldırıldı, oyun eski haline döndü.",1); else if(tur==1&&drm==KURULU)soyle(L"Yama kuruldu! Oyunda Dil menüsünden Türkçe'yi seç.",1); else durumyaz(); return 0; }
  case WM_DPICHANGED:{ D=LOWORD(w); RECT*r=(RECT*)l; SetWindowPos(h,0,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE); inv(); return 0; }
  case WM_MOUSEMOVE:{ int i=hit(l); if(i!=hot){hot=i;inv();} TRACKMOUSEEVENT t={sizeof t,TME_LEAVE,h,0};TrackMouseEvent(&t);return 0;}
  case WM_MOUSELEAVE: if(hot>=0){hot=-1;inv();} return 0;
  case WM_SETCURSOR: if(LOWORD(l)==HTCLIENT){SetCursor(LoadCursor(0,hot>=0?IDC_HAND:IDC_ARROW));return 1;} break;
  case WM_LBUTTONDOWN: down=hot=hit(l); SetCapture(h); inv(); return 0;
  case WM_LBUTTONUP:{ int i=hit(l),d=down; down=-1; ReleaseCapture(); if(i>=0&&i==d){ if(i==B_SEC){sec(); if(mesgul)basla(0);} if(i==B_KUR)basla(1); if(i==B_KAL)basla(2); if(i==B_LINK)ShellExecuteW(h,L"open",SAYFA,0,0,SW_SHOWNORMAL); } inv(); return 0; }
  case WM_CLOSE: if(mesgul)return 0; break;
  case WM_DESTROY: PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,m,w,l); }
static void kaynak(int id,const void*&p,DWORD&n){ HRSRC r=FindResourceW(0,MAKEINTRESOURCEW(id),(LPCWSTR)RT_RCDATA); n=SizeofResource(0,r); p=LockResource(LoadResource(0,r)); }
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int){ const void*p; DWORD n; kaynak(10,p,n); if(!ceviri((const char*)p,n,tr))return 9; for(int i=0;i<2;i++){kaynak(11+i,p,n);tr.font[i].assign((const BYTE*)p,(const BYTE*)p+n);}
  int c; wchar_t**v=CommandLineToArgvW(GetCommandLineW(),&c); if(c==3&&v[1][0]==L'/'){ if(!dene(v[2]))return 8; if(!lstrcmpiW(v[1],L"/kur"))return kur(klasor,tr); if(!lstrcmpiW(v[1],L"/kaldir"))return kaldir(klasor,tr); if(!lstrcmpiW(v[1],L"/durum"))return 10+durum(klasor,tr); return 8; }
  CoInitializeEx(0,COINIT_APARTMENTTHREADED); ULONG_PTR tk; GdiplusStartupInput gi; GdiplusStartup(&tk,&gi,0); kaynak(13,p,n); if(IStream*s=SHCreateMemStream((const BYTE*)p,n))icon=Image::FromStream(s);
  typedef UINT(WINAPI*DF)(); DF df=(DF)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),"GetDpiForSystem"); if(df)D=df();
  WNDCLASSEXW w={sizeof w}; w.lpfnWndProc=wp; w.hInstance=hi; w.lpszClassName=L"K2CTurkceYama"; w.hIcon=(HICON)LoadImageW(hi,MAKEINTRESOURCEW(1),IMAGE_ICON,MulDiv(32,D,96),MulDiv(32,D,96),0); w.hIconSm=(HICON)LoadImageW(hi,MAKEINTRESOURCEW(1),IMAGE_ICON,MulDiv(16,D,96),MulDiv(16,D,96),0); RegisterClassExW(&w);
  DWORD sty=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX; win=CreateWindowW(L"K2CTurkceYama",L"Kingdom Two Crowns Türkçe Yama",sty,CW_USEDEFAULT,CW_USEDEFAULT,400,300,0,0,hi,0);
  typedef UINT(WINAPI*WF)(HWND); WF wf=(WF)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),"GetDpiForWindow"); if(wf&&wf(win))D=wf(win);
  { typedef BOOL(WINAPI*A)(LPRECT,DWORD,BOOL,DWORD,UINT); A a=(A)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),"AdjustWindowRectExForDpi"); RECT r={0,0,MulDiv(W0,D,96),MulDiv(H0,D,96)}; if(!a||!a(&r,sty,0,0,D))AdjustWindowRect(&r,sty,0); SetWindowPos(win,0,0,0,r.right-r.left,r.bottom-r.top,SWP_NOMOVE|SWP_NOZORDER); }
  if(HMODULE dw=LoadLibraryW(L"dwmapi.dll")){ typedef HRESULT(WINAPI*F)(HWND,DWORD,LPCVOID,DWORD); F f=(F)(void*)GetProcAddress(dw,"DwmSetWindowAttribute"); if(f){BOOL t=1;f(win,20,&t,4);COLORREF k=RGB(17,26,33);f(win,35,&k,4);} }
  ara(); if(klasor.empty())durumyaz(); else basla(0); ShowWindow(win,SW_SHOW); MSG m; while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);} return 0; }
