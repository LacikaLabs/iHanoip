#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200809L
#endif
#include "ihanoipctl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#if defined(_WIN32)
#define POPEN _popen
#define PCLOSE _pclose
#else
#define POPEN popen
#define PCLOSE pclose
#endif

typedef struct { const char *ios; const char *darwin; } profile;
static const profile targets[] = {
 {"16.5","22.x (exact build mapping to verify)"},
 {"17.2","23.x (exact build mapping to verify)"},
 {"18.2","24.x (exact build mapping to verify)"},
 {"26.2","mapping not yet verified"},
 {"27.2","mapping not yet verified"}
};
static int run_readonly(const char *cmd, char *out, size_t cap) {
 FILE *p=POPEN(cmd,"r"); size_t n=0; int c, status;
 if(!p) return -1;
 while((c=fgetc(p))!=EOF) if(n+1<cap) out[n++]=(char)c;
 out[n]='\0'; status=PCLOSE(p); return status;
}
static int has_tool(const char *tool) {
 char cmd[128];
#if defined(_WIN32)
 snprintf(cmd,sizeof(cmd),"where %s >NUL 2>NUL",tool);
#else
 snprintf(cmd,sizeof(cmd),"command -v %s >/dev/null 2>&1",tool);
#endif
 return system(cmd)==0;
}
int ih_show_profiles(void) {
 size_t i;
 puts("Experimental target profiles (not compatibility claims):");
 for(i=0;i<sizeof(targets)/sizeof(targets[0]);i++)
  printf(" %zu) iOS %s | Darwin %s\n",i+1,targets[i].ios,targets[i].darwin);
 return 0;
}
int ih_detect_device(void) {
 char out[8192]={0}, props[1024]={0};
 int adb=has_tool("adb"), fb=has_tool("fastboot");
 printf("ADB: %s\nFastboot: %s\n",adb?"available":"not found",fb?"available":"not found");
 puts("\nUNLOCKED BOOTLOADER IS REQUIRED!");
 if(!adb) { puts("Install Android Platform-Tools; connect the phone with USB debugging enabled."); return 2; }
 (void)run_readonly("adb devices -l",out,sizeof(out));
 puts("ADB devices:"); puts(out[0]?out:"(none detected)");
 if(strstr(out,"unauthorized")) puts("Authorize this computer on the phone.");
 if(run_readonly("adb shell getprop ro.product.device",props,sizeof(props))==0) {
  printf("Device codename: %s",props[0]?props:"unknown\n");
  puts(strstr(props,"hanoip")?"Moto G60 target match.":"Moto G60 codename not confirmed.");
 }
 memset(props,0,sizeof(props));
 if(run_readonly("adb shell getprop ro.boot.vbmeta.device_state",props,sizeof(props))==0) {
  printf("VBMeta device state: %s",props[0]?props:"unknown\n");
  puts(strstr(props,"unlocked")?"Boot state reports UNLOCKED.":"Unlocked state not confirmed.");
 }
 memset(props,0,sizeof(props));
 if(run_readonly("adb shell getprop ro.boot.flash.locked",props,sizeof(props))==0)
  printf("ro.boot.flash.locked: %s",props[0]?props:"unknown\n");
 puts("These Android properties are informational, not cryptographic proof.");
 return 0;
}
static uint16_t rd16(const unsigned char*p){return (uint16_t)(p[0]|((uint16_t)p[1]<<8));}
static uint32_t rd32(const unsigned char*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
int ih_check_image(const char *path) {
 FILE *f; unsigned char b[512]; size_t n;
 if(!path||!*path){puts("Usage: ihanoipctl image-check FILE");return 2;}
 f=fopen(path,"rb"); if(!f){perror("Cannot open image");return 2;}
 n=fread(b,1,sizeof(b),f); fclose(f);
 if(n>=8&&!memcmp(b,"ANDROID!",8)){puts("Android boot image magic detected.");puts("Header recognition only; full format validation not performed.");return 0;}
 if(n>=64&&b[0]=='M'&&b[1]=='Z'){
  uint32_t off=rd32(&b[0x3c]); unsigned char h[256];
  if(off>1024U*1024U){puts("Invalid PE header offset.");return 3;}
  f=fopen(path,"rb");if(!f)return 2;
  if(fseek(f,(long)off,SEEK_SET)!=0){fclose(f);return 3;}
  n=fread(h,1,sizeof(h),f);fclose(f);
  if(n<90||memcmp(h,"PE\0\0",4)){puts("Invalid or truncated PE header.");return 3;}
  if(rd16(&h[4])!=0xAA64){puts("PE machine is not AArch64.");return 3;}
  if(rd16(&h[24])!=0x20B){puts("Optional header is not PE32+.");return 3;}
  if(rd16(&h[24+68])!=10){puts("PE subsystem is not EFI Application.");return 3;}
  puts("AArch64 PE32+ EFI application detected.");
  puts("Format check only; this does not prove device boot compatibility.");return 0;
 }
 puts("Unknown image format. Expected Android boot image or AArch64 EFI PE/COFF.");return 3;
}
int ih_self_test(void) {
 if(sizeof(targets)/sizeof(targets[0])!=5)return 1;
 if(strcmp(targets[0].ios,"16.5")||strcmp(targets[4].ios,"27.2"))return 1;
 puts("Self-test PASS: target profile table.");
 puts("No device operations or storage writes performed.");return 0;
}
static void menu(void) {
 char line[32]; unsigned long n;
 ih_show_profiles(); printf("Select target (1-5, 0 to cancel): ");
 if(!fgets(line,sizeof(line),stdin))return;
 n=strtoul(line,NULL,10); if(n==0)return;
 if(n>5){puts("Invalid selection.");return;}
 printf("Selected iOS %s / Darwin %s\n",targets[n-1].ios,targets[n-1].darwin);
 puts("Profile selection only; no OS image is supplied or installed.");
}
int main(int argc,char **argv) {
 printf("iHanoipCtl %s - experimental host utility\n",IH_VERSION);
 if(argc==1){puts("Commands: profiles | detect | image-check FILE | self-test");menu();return 0;}
 if(!strcmp(argv[1],"profiles"))return ih_show_profiles();
 if(!strcmp(argv[1],"detect"))return ih_detect_device();
 if(!strcmp(argv[1],"image-check")&&argc==3)return ih_check_image(argv[2]);
 if(!strcmp(argv[1],"self-test"))return ih_self_test();
 puts("Unknown command or invalid arguments.");return 2;
}
