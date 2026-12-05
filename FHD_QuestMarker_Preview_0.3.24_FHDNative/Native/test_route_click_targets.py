#!/usr/bin/env python3
"""Host-side regression test for the exact route-info stop-picker C code.

The original i386 ABI test requires Unicorn on Linux; this narrow test runs
with the host compiler and checks object ordering and engine's 3-slot cap.
"""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

source = Path(__file__).with_name('quest_route.h').read_text(encoding='utf-8')
start = source.index('static u8 *route_info_stop(int index)')
end = source.index('int FHD_RouteInfoPlanet1(void)', start)
implementation = source[start:end]

program = r'''
#include <assert.h>
#include <stddef.h>
typedef unsigned char u8;
#define RP_HOPS 128
static struct {int hops; int refuel[RP_HOPS];} routePlan;
static u8 *routeRefuelPlanets[RP_HOPS];
static u8 *routePlayer, *routeGoal, *routePlanet;
static u8 stars[8];
''' + implementation + r'''
static void reset(void) {
  routePlan.hops=0;
  for(int i=0;i<RP_HOPS;++i){routePlan.refuel[i]=0;routeRefuelPlanets[i]=0;}
  routePlayer=&stars[0];routeGoal=&stars[1];routePlanet=0;
}
int main(void) {
  reset();routePlanet=&stars[6];
  assert(route_info_stop(0)==&stars[6]);
  assert(route_info_stop(1)==0 && route_info_stop(2)==0);
  reset();routePlan.hops=3;
  routePlan.refuel[0]=1;routeRefuelPlanets[0]=&stars[2];
  routePlan.refuel[2]=1;routeRefuelPlanets[2]=&stars[3];
  routePlanet=&stars[6];
  assert(route_info_stop(0)==&stars[2]);
  assert(route_info_stop(1)==&stars[3]);
  assert(route_info_stop(2)==&stars[6]);
  reset();routePlan.hops=4;
  for(int i=0;i<4;++i){routePlan.refuel[i]=1;routeRefuelPlanets[i]=&stars[2+i];}
  routePlanet=&stars[7];
  assert(route_info_stop(0)==&stars[2]);
  assert(route_info_stop(1)==&stars[3]);
  assert(route_info_stop(2)==&stars[7]);
  reset();routePlan.hops=3;
  routePlan.refuel[0]=1;routeRefuelPlanets[0]=&stars[2];
  routePlan.refuel[1]=1;routeRefuelPlanets[1]=&stars[2];
  routePlan.refuel[2]=1;routeRefuelPlanets[2]=&stars[3];
  routePlanet=&stars[3];
  assert(route_info_stop(0)==&stars[2]);
  assert(route_info_stop(1)==&stars[3]);
  assert(route_info_stop(2)==0);
  reset();routePlan.hops=4;
  for(int i=0;i<4;++i){routePlan.refuel[i]=1;routeRefuelPlanets[i]=&stars[2+i];}
  assert(route_info_stop(0)==&stars[2]);
  assert(route_info_stop(1)==&stars[3]);
  assert(route_info_stop(2)==&stars[4]);
  reset();assert(route_info_stop(0)==0 && route_info_stop(1)==0);
  return 0;
}
'''
with TemporaryDirectory() as tmp:
    src = Path(tmp)/'click_targets.c'
    exe = Path(tmp)/'click_targets'
    src.write_text(program, encoding='utf-8')
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', str(src), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print('PASS: stop ordering, 2 refuels + landing, deduplication, same-star, 3-target engine limit')
