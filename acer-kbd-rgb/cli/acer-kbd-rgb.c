// SPDX-License-Identifier: GPL-2.0
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define DEV "/dev/acer_kbd_rgb"
struct color { const char *name; unsigned char r,g,b; };
static const struct color colors[] = {
 {"off",0,0,0}, {"red",255,0,0}, {"scarlet",255,36,0},
 {"orange",255,127,0}, {"amber",255,191,0}, {"gold",255,215,0},
 {"yellow",255,255,0}, {"lime",127,255,0}, {"chartreuse",127,255,0},
 {"light-green",63,255,0}, {"green",0,255,0}, {"mint",152,255,152},
 {"green-cyan",0,255,70}, {"teal",0,128,128}, {"turquoise",64,224,208},
 {"cyan",0,255,255}, {"sky-blue",0,170,255}, {"light-blue",0,127,200},
 {"blue",0,0,255}, {"navy",0,0,128}, {"indigo",75,0,130},
 {"violet",127,0,200}, {"purple",128,0,255}, {"lavender",181,126,220},
 {"magenta",255,0,255}, {"fuchsia",255,0,200}, {"pink",255,105,180},
 {"hot-pink",255,20,147}, {"rose",255,51,102}, {"coral",255,127,80},
 {"salmon",250,128,114}, {"peach",255,190,150}, {"brown",150,75,0},
 {"warm-white",255,244,214}, {"bluish-white",200,220,255},
 {"ice-blue",128,255,255}, {"white",255,255,255}
};
static int valid_brightness(const char *s, int *b) { char *e; long v=strtol(s,&e,10); if(!*s||*e||v<0||v>4)return 0;*b=(int)v;return 1; }
static int write_command(const char *cmd) {
 int fd=open(DEV,O_WRONLY); if(fd<0){fprintf(stderr,"Cannot open %s: %s\n",DEV,strerror(errno));return 1;}
 size_t n=strlen(cmd); ssize_t w=write(fd,cmd,n); close(fd); if(w!=(ssize_t)n){fprintf(stderr,"Keyboard write failed: %s\n",strerror(errno));return 1;} return 0;
}
static void usage(const char *p){fprintf(stderr,"Usage: %s set <color|#RRGGBB> <brightness 0-4>\n       %s off\n       %s list-colors\n       %s status\n",p,p,p,p);}
int main(int argc,char **argv){
 if(argc<2){usage(argv[0]);return 2;}
 if(!strcmp(argv[1],"list-colors")){for(size_t i=0;i<sizeof(colors)/sizeof(colors[0]);i++)printf("%-15s #%02X%02X%02X\n",colors[i].name,colors[i].r,colors[i].g,colors[i].b);return 0;}
 if(!strcmp(argv[1],"status")){printf("Device: %s\nHardware interface: CLV0001 / DCHU\nRGB function: ACPI _DSM 0x67\nArbitrary HEX: supported\n",access(DEV,F_OK)==0?DEV:"not present");return 0;}
 if(!strcmp(argv[1],"off")) return write_command("rgb #000000 0\n");
 if(!strcmp(argv[1],"set")&&argc==4){int b;if(!valid_brightness(argv[3],&b)){fprintf(stderr,"Brightness must be 0-4.\n");return 2;} char cmd[64]; if(argv[2][0]=='#'||strlen(argv[2])==6){unsigned int x;if(sscanf(argv[2][0]=='#'?argv[2]+1:argv[2],"%06x",&x)==1&&strlen(argv[2]+(argv[2][0]=='#'))==6){snprintf(cmd,sizeof(cmd),"rgb #%06X %d\n",x,b);return write_command(cmd);}} for(size_t i=0;i<sizeof(colors)/sizeof(colors[0]);i++)if(!strcmp(argv[2],colors[i].name)){snprintf(cmd,sizeof(cmd),"rgb #%02X%02X%02X %d\n",colors[i].r,colors[i].g,colors[i].b,b);return write_command(cmd);} fprintf(stderr,"Unknown color: %s\n",argv[2]);return 2;}
 usage(argv[0]);return 2;
}
