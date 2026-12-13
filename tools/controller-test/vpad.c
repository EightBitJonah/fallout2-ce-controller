// Test only: attaches an in-process virtual controller, scripted from $VPAD_FIFO.
// Commands: "b <button> <0|1>", "a <axis> <value>", "m <dx> <dy>".
#define _GNU_SOURCE
#include <SDL.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static SDL_Joystick* js; static int fd=-1; static char buf[4096]; static int n;
static void step(void){
  if(fd<0){const char*p=getenv("VPAD_FIFO"); if(p) fd=open(p,O_RDONLY|O_NONBLOCK);}
  if(!js && SDL_WasInit(SDL_INIT_GAMECONTROLLER)){
    int i=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,SDL_CONTROLLER_AXIS_MAX,SDL_CONTROLLER_BUTTON_MAX,0);
    js=i>=0?SDL_JoystickOpen(i):0; fprintf(stderr,"vpad index %d js %p gc %d %s\n",i,(void*)js,i>=0?SDL_IsGameController(i):0,SDL_GetError());
    if(js){SDL_JoystickSetVirtualAxis(js,4,-32768);SDL_JoystickSetVirtualAxis(js,5,-32768);}
  }
  if(!js||fd<0) return;
  int r=read(fd,buf+n,sizeof buf-1-n); if(r>0)n+=r; buf[n]=0;
  char*nl; while((nl=strchr(buf,'\n'))){*nl=0; int x,y;
    if(sscanf(buf,"b %d %d",&x,&y)==2)SDL_JoystickSetVirtualButton(js,x,y);
    else if(sscanf(buf,"a %d %d",&x,&y)==2)SDL_JoystickSetVirtualAxis(js,x,y);
    n-=nl+1-buf; memmove(buf,nl+1,n+1);}
}
void SDL_PumpEvents(void){static void(*r)(void); if(!r)r=dlsym(RTLD_NEXT,"SDL_PumpEvents"); step(); r();}
