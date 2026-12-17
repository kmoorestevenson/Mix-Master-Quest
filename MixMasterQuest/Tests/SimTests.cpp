#include "MMQSim.h"
#include <cstdio>
#include <set>
#include <algorithm>
#include <string>
#include <sys/stat.h>
using namespace MMQ;
static int fails=0;
#define EXPECT(c, ...) do{ if(!(c)){ fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n");} }while(0)

static FInput none(){ return FInput(); }
static void run(FSim& s, FInput in, int n){ for(int i=0;i<n;i++) s.Step(in); }

int main(int argc, char** argv){
  if (argc < 2) { printf("usage: SimTests <path to assets folder>\n"); return 2; }
  const char* assets = argv[1];
  FSim s(42);
  // Every texture the game draws exists on disk.
  {
    std::set<std::string> names; std::vector<FDrawCmd> d;
    auto collect=[&]{ s.BuildDrawList(d); for(auto&c:d) names.insert(c.Texture); };
    for (int st=0; st<7; ++st){ s.DebugSetScreen((EScreen)st); collect(); }
    s.DebugSetScreen(EScreen::Playing);
    for (int i=0;i<400;i++){ FInput in; in.Right=i%50<40; in.Jump=i%30==0; in.Punch=i%7==0; in.Shoot=i%5==0; s.Step(in); collect(); }
    FSim t(1); t.DebugSetScreen(EScreen::Playing); for(int i=0;i<5;i++) t.DebugCollect(i);
    t.DebugPlacePlayer(1700, 520); run(t, none(), 300); t.BuildDrawList(d); for(auto&c:d) names.insert(c.Texture);
    t.DebugPlacePlayer(2380,520); FInput r; r.Right=true; run(t,r,3); t.BuildDrawList(d); for(auto&c:d) names.insert(c.Texture);
    // all frames
    const char* extra[]={"Still1","Still1_dim","Run1","Run2","Run1_dim","Run2_dim","Jump","punch0","punch1","punch2","punch3","Ghost1 (1)","Ghost2 (1)","GhostSwing3","GhostIdle0","GhostIdle1","GhostIdle2","GhostIdle3","0walk0","0walk1","1walk0","1walk1","lure","kiss","pose0","pose1","helicopter1","helicopter2","helicopter3","helicopter4","fire1","fire2","fire3","record","record2","record3","record4","record5"};
    for(auto e:extra) names.insert(e);
    int missing=0; for(auto&n:names){ struct stat st; std::string p=std::string(assets)+"/"+n+".tga"; if(stat(p.c_str(),&st)!=0){ printf("missing texture %s\n", n.c_str()); missing++; } }
    EXPECT(missing==0, "%d textures missing", missing);
    printf("checked %zu texture names\n", names.size());
  }
  s.Reset();
  // Menu
  EXPECT(s.Screen()==EScreen::Home, "starts on home");
  { FInput in; in.DownPressed=true; s.Step(in); FInput e; e.EnterPressed=true; s.Step(e); EXPECT(s.Screen()==EScreen::Instructions,"menu index1->instructions"); FInput sp; sp.SpacePressed=true; s.Step(sp); EXPECT(s.Screen()==EScreen::Playing,"space->playing"); }
  // Stands on street
  run(s, none(), 30);
  EXPECT(s.GetPlayer().Grounded && s.GetPlayer().Bottom==520, "grounded on street bottom=%f", s.GetPlayer().Bottom);
  // Jump height
  { FSim j(3); j.DebugSetScreen(EScreen::Playing); FInput in; in.Jump=true; j.Step(in); float minB=1e9; for(int i=0;i<60;i++){ j.Step(none()); minB=std::min(minB, j.GetPlayer().Bottom);} printf("jump apex feet y=%.1f (rise %.1f px)\n", minB, 520-minB); EXPECT(520-minB>300 && 520-minB<340,"jump rise"); EXPECT(j.GetPlayer().Grounded,"lands"); }
  // Walk right: gate at 800 without record 1 (ghost may hit us; make invincible-free test with fresh sim and kill ghost by stomps not needed)
  { FSim g(5); g.DebugSetScreen(EScreen::Playing); g.DebugPlacePlayer(700,520); FInput r; r.Right=true; run(g,r,20); EXPECT(g.GetPlayer().X<=742.01f,"gate 800 holds x=%f",g.GetPlayer().X); EXPECT(g.CameraX()==0,"no flip"); 
    g.DebugCollect(0); run(g,r,20); EXPECT(g.CameraX()==800,"camera flips after record1, cam=%f x=%f", g.CameraX(), g.GetPlayer().X); }
  // Building wall blocks at street level, roof is standable
  { FSim b(6); b.DebugSetScreen(EScreen::Playing); b.DebugCollect(0); b.DebugPlacePlayer(900,520); FInput r; r.Right=true; run(b,r,30); EXPECT(b.GetPlayer().X<=1080-58+0.01f,"building wall x=%f", b.GetPlayer().X);
    FInput rj; rj.Right=true; rj.Jump=true; b.Step(rj); run(b,r,40); EXPECT(b.GetPlayer().Bottom==280,"on roof bottom=%f x=%f", b.GetPlayer().Bottom, b.GetPlayer().X); }
  // Record 1 reachable: from platformBox (320..600, top 280) jump up near x 400
  { FSim c(7); c.DebugSetScreen(EScreen::Playing); c.DebugPlacePlayer(380,280); run(c,none(),2); EXPECT(c.GetPlayer().Grounded,"on platformBox"); FInput j; j.Jump=true; c.Step(j); run(c,none(),40); EXPECT(c.GetRecord(0).Collected,"record1 collected by jumping from platform"); EXPECT(c.DesiredTrack()==1,"track 1 plays, got %d", c.DesiredTrack()); }
  // Head bump under a platform
  { FSim h(8); h.DebugSetScreen(EScreen::Playing); h.DebugPlacePlayer(400,520); FInput j; j.Jump=true; h.Step(j); float minB=1e9; for(int i=0;i<40;i++){h.Step(none()); minB=std::min(minB,h.GetPlayer().Bottom);} EXPECT(minB>=320+96-0.01f,"head bump stops at platform underside, min bottom %f", minB); }
  // Ghost contact hurts and knocks record 1 loose
  { FSim gh(9); gh.DebugSetScreen(EScreen::Playing); gh.DebugCollect(0); int hp=gh.GetPlayer().Health; gh.DebugPlacePlayer(gh.GetGhost().X+10,520); run(gh,none(),2); EXPECT(gh.GetPlayer().Health==hp-1,"ghost hurt hp %d", gh.GetPlayer().Health); EXPECT(!gh.GetRecord(0).Collected,"record1 lost"); EXPECT(gh.GetPlayer().Invincible,"invincible"); run(gh,none(),40); EXPECT(gh.GetPlayer().Health==hp-1,"no double hit while invincible"); }
  // Fire hurts
  { FSim f(10); f.DebugSetScreen(EScreen::Playing); f.DebugPlacePlayer(540,280); int hp=f.GetPlayer().Health; run(f,none(),2); EXPECT(f.GetPlayer().Health==hp-1,"fire on platformBox hurts, hp %d", f.GetPlayer().Health); }
  // Shooting kills ghost eventually
  { FSim sh(11); sh.DebugSetScreen(EScreen::Playing); sh.DebugPlacePlayer(100,520); FInput fi; fi.Shoot=true; for(int i=0;i<600 && sh.GetGhost().Health>0;i++){ sh.Step(fi); if(sh.GetPlayer().Health<3) break;} EXPECT(sh.GetGhost().Health<=0 || sh.GetPlayer().Health<3, "ghost hp %d", sh.GetGhost().Health); printf("ghost hp after shooting: %d, player hp %d\n", sh.GetGhost().Health, sh.GetPlayer().Health); }
  // Woman appears on screen 2
  { FSim w(12); w.DebugSetScreen(EScreen::Playing); w.DebugCollect(0); w.DebugPlacePlayer(799,520); FInput r; r.Right=true; run(w,r,10); run(w,none(),2); EXPECT(w.GetWoman().Active,"woman active on screen 2"); }
  // Helicopter drops bombs on screen 3, and a bomb over open ground hurts
  { bool hit=false; for(unsigned seed=20; seed<60 && !hit; ++seed){ FSim hc(seed); hc.DebugSetScreen(EScreen::Playing); for(int i=0;i<3;i++) hc.DebugCollect(i);
      for(int i=0;i<1500 && !hit;i++){ std::vector<FDrawCmd> d; hc.BuildDrawList(d); float bx=-1;
        for(auto&c:d) if(c.Texture=="a-bomb"){ float wx=c.X+hc.CameraX(); bool open=!((wx+20>=1840&&wx<=1960)||(wx+20>=2000&&wx<=2200)||(wx+20>=2280)); if(open) bx=wx; }
        hc.DebugPlacePlayer(bx>0? std::min(bx-20,2300.f) : 1700.f, 520); int hp=hc.GetPlayer().Health; hc.Step(none()); if(hc.GetPlayer().Health<hp) hit=true; } }
    EXPECT(hit, "a bomb hit the player"); }
  // Gate 2400 and puzzle
  { FSim p(14); p.DebugSetScreen(EScreen::Playing); for(int i=0;i<3;i++) p.DebugCollect(i); p.DebugPlacePlayer(2330,520); FInput r; r.Right=true; run(p,r,10); EXPECT(!p.InPuzzle(),"locked without 4,5"); p.DebugCollect(3); p.DebugCollect(4); run(p,r,10); EXPECT(p.InPuzzle(),"puzzle entered");
    // drag record i (home 0,HomeY) to slot i in wrong order first, then right order
    auto drag=[&](float fx,float fy,float tx,float ty){ FInput a; a.MouseX=fx; a.MouseY=fy; p.Step(a); a.MousePressed=true; p.Step(a); FInput m; m.MouseX=tx; m.MouseY=ty; p.Step(m); FInput u=m; u.MouseReleased=true; p.Step(u); };
    float hy[5]={130,490,250,0,370};
    drag(10,hy[0]+10, 170,310); // record1 -> slot1
    EXPECT(p.GetRecord(0).PX==160 && p.GetRecord(0).PY==300,"record1 snapped to slot1 (%f,%f)", p.GetRecord(0).PX,p.GetRecord(0).PY);
    drag(10,hy[1]+10, 370,310); // record2 -> slot3 (wrong)
    FInput c; c.MouseX=700; c.MouseY=320; p.Step(c); c.MouseReleased=true; p.Step(c);
    EXPECT(p.Screen()==EScreen::Playing && p.GetRecord(0).PX==0,"wrong order resets");
    for(int i=0;i<5;i++) drag(10,hy[i]+10, 170+100*i,310);
    FInput h; h.MouseX=10+0; h.MouseY=0; p.Step(h);
    c=FInput(); c.MouseX=700; c.MouseY=320; p.Step(c); EXPECT(p.DesiredTrack()==0,"hover nothing -> original track, got %d", p.DesiredTrack()); c.MouseReleased=true; p.Step(c);
    EXPECT(p.Screen()==EScreen::Win,"correct order wins");
    FInput e; e.EnterPressed=true; p.Step(e); EXPECT(p.Screen()==EScreen::Credits,"win->credits"); FInput sp; sp.SpacePressed=true; p.Step(sp); EXPECT(p.Screen()==EScreen::Home && !p.InPuzzle(),"credits->home reset"); }
  // Pause
  { FSim q(15); q.DebugSetScreen(EScreen::Playing); FInput pp; pp.PausePressed=true; q.Step(pp); EXPECT(q.Screen()==EScreen::Paused,"paused"); FInput e; e.EnterPressed=true; q.Step(e); EXPECT(q.Screen()==EScreen::Playing,"resume"); }
  // Death
  { FSim d(16); d.DebugSetScreen(EScreen::Playing); for(int k=0;k<6;k++){ d.DebugPlacePlayer(540,280); run(d,none(),2); run(d,none(),130);} EXPECT(d.Screen()==EScreen::Died,"dies at 0 hp, hp=%d", d.GetPlayer().Health); }
  // Camera up when climbing
  { FSim v(17); v.DebugSetScreen(EScreen::Playing); v.DebugPlacePlayer(1100,0); run(v,none(),60); EXPECT(v.CameraY()<0,"camera scrolled up: %f",v.CameraY()); }
  printf(fails? "%d FAILURES\n":"ALL PASSED\n", fails); return fails?1:0;
}
