#ifndef bqtQBlibIOemuHH
#define bqtQBlibIOemuHH

#include <sys/io.h>
# define inportb(x) inb(x)
# define outportb(p,x) outb(x,p)
#if defined(__BORLANDC__) || defined(DJGPP)
# include <dos.h>
#endif

#include <vector>
#include <sched.h> // for sched_yield()
#include <sys/time.h>

#include <SDL.h>

#include "error.hh"
#include "gfx.hh"
#include "ioemu.hh"

/************/

static bool DO_VGA_PALETTE_EMULATION = true;
static bool DO_VGA_TEXTMODE_EMULATION = true;
static bool DO_VGA_MODE13_EMULATION = true;
static bool DO_ADLIB_EMULATION = true;
static bool DO_BIOSMEM_EMULATION = true;

class IOEmulator
{
public:
    virtual ~IOEmulator() { }
    virtual bool DoINP(int /*port*/, int& /*result*/) { return false; }
    virtual bool DoOUT(int /*port*/, int /*value*/)   { return false; }
    virtual bool DoPEEK(int /*addr*/, int& /*result*/) { return false; }
    virtual bool DoPOKE(int /*addr*/, int /*value*/)  { return false; }
    virtual void Tick(double/* time_elapsed*/) { }
};

static class VGA_Palette_Emulator: public IOEmulator
{
} VGA_Palette_Emulator;

static class VGA_Textmode_Emulator: public IOEmulator
{
public:
    virtual bool DoPEEK(int addr, int& result)
    {
        if(addr >= 0xB8000 && addr <= 0xBAFFF && DO_VGA_TEXTMODE_EMULATION)
        {
            // Do transparent text mode poke emulation
            int offs = addr - 0xB8000;

            // Cannot use B_FuncWIDTH() here, because the terminal
            // width may be random but code usually assumes that
            // we have a width of 80, because that's how DOS works.

            int wid = 80;//B_FuncWIDTH();

            int y = offs / (wid*2);
            int x = (offs / 2) % wid;
            int colorflag = offs % 2;

            //fprintf(stderr, "DoPEEK(%d,%d)\n",x,y);

            if(y < 25 && x < 80)
                result = B_FuncSCREEN(y+1, x+1, colorflag);
            return true;
        }
        return false;
    }
    virtual bool DoPOKE(int addr, int value)
    {
        if(addr >= 0xB8000 && addr <= 0xBAFFF && DO_VGA_TEXTMODE_EMULATION)
        {
            // Do transparent text mode poke emulation
            int offs = addr - 0xB8000;

            int wid = 80;//B_FuncWIDTH();

            int y = offs / (wid*2);
            int x = (offs / 2) % wid;
            int colorflag = offs % 2;

            //Afprintf(stderr, "DoPEEK(%d,%d)\n",x,y);
            if(y < 25 && x < 80)
                B_ScreenPOKE(x+1,y+1,colorflag, value);
            return true;
        }
        return false;
    }
} VGA_Textmode_Emulator;

static class VGA_Mode13_Emulator: public IOEmulator
{
public:
    virtual bool DoPOKE(int addr, int value)
    {
        if(addr >= 0xA0000 && addr <= 0xAFA00 && DO_VGA_MODE13_EMULATION)
        {
            int offs = addr - 0xA0000;
            int x = offs % 320, y = offs / 320;
            B_ScreenPOKE(x, y, false, value);
            return true;
        }
        return false;
    }
    virtual bool DoPEEK(int addr, int& result)
    {
        if(addr >= 0xA0000 && addr <= 0xAFA00 && DO_VGA_MODE13_EMULATION)
        {
            int offs = addr - 0xA0000;
            int x = offs % 320, y = offs / 320;
            result = B_FuncPOINT(x,y);
            return true;
        }
        return false;
    }
} VGA_Mode13_Emulator;

static class BIOSMEM_Emulator: public IOEmulator
{
public:
    virtual bool DoPEEK(int addr, int& result)
    {
        if(addr >= 0x400 && addr <= 0x4FF) { result = 0; return true; }
        return false;
    }
    virtual bool DoPOKE(int addr, int value)
    {
        if(addr >= 0x400 && addr <= 0x4FF) return true;
        return false;
    }
} BIOSMEM_Emulator;


extern "C" {
#include "fmopl.h"
}

extern "C" {
static void AdlibMixCallback(void*,Uint8*,int);
}

/* TODO: Integrate this with play.cc */
static class VGA_Adlib_Emulator: public IOEmulator
{
private:
    unsigned rate;
    SDL_AudioSpec desired;

    int opl;
    int oplregno, oplretval;
    double samplepos;

#define OPLNew(x,r)  YM3812Init(1, (x),(r))
#define OPLResetChip YM3812ResetChip
#define OPLWrite     YM3812Write
#define OPLUpdateOne YM3812UpdateOne
private:
    void Init()
    {
        int i = SDL_Init(SDL_INIT_AUDIO);
        fprintf(stderr, "SDL_Init: %d\n", i);

        memset(&desired,0,sizeof(desired));
        desired.freq     = rate;
        desired.format   = AUDIO_S16LSB;
        desired.channels = 1;
        desired.samples  = 512;
        desired.callback = AdlibMixCallback;
        desired.userdata = (void*)this;
        int o = SDL_OpenAudio(&desired, &desired);
        fprintf(stderr, "OpenAudio: %d\n",o);
        perror("");

        SDL_PauseAudio(0);

        rate = desired.freq;

        opl = OPLNew(1789772*2, rate);
        if(opl < 0) return;

        OPLResetChip(opl);
    }
public:
    VGA_Adlib_Emulator()
        : rate(48000),
          opl(-1), oplregno(0), oplretval(0),
          samplepos(0)
    {
    }

    virtual bool DoINP(int port, int& result)
    {
        class AudioLock { public:
          AudioLock() { SDL_LockAudio(); }
          ~AudioLock() { SDL_UnlockAudio(); } } Lock;

        if(port < 0x388 || port > 0x38B || opl < 0 || !DO_ADLIB_EMULATION) return false;
        result = oplretval;
        return true;
    }

    virtual bool DoOUT(int port, int value)
    {
        class AudioLock { public:
          AudioLock() { SDL_LockAudio(); }
          ~AudioLock() { SDL_UnlockAudio(); } } Lock;

        if(port < 0x388 || port > 0x38B || !DO_ADLIB_EMULATION) return false;
        int ind = port-0x388;

        if(opl < 0) Init();
        {
            if(opl < 0) return false;

        }
        OPLWrite(opl, ind, value);
        if(!(ind & 1)) oplregno = value;
        else if(oplregno == 4) { if(value == 0x80) oplretval = 0x02;
                            else if(value == 0x21) oplretval = 0xC0; }
        return true;
    }

    void Mix(Uint8*p, int l)
    {
        OPLUpdateOne(opl, (short*)p, l/2);
    }
    virtual void Tick(double /*time_elapsed*/)
    {
        // TODO
        /*
        if(!DO_ADLIB_EMULATION || opl < 0) return;

        samplepos += time_elapsed * rate;
        unsigned n_samples = samplepos;
        samplepos -= n_samples;

        std::vector<short> buf(n_samples);
        OPLUpdateOne(opl, &buf[0], n_samples);

        fwrite(&buf[0], 2, n_samples, fo);
        */
    }
} VGA_Adlib_Emulator;

static void AdlibMixCallback(void*/*u*/, Uint8*p, int l)
{
    VGA_Adlib_Emulator.Mix(p, l);
}


/************/

extern "C" {

static void GetPerm(int port)
{
    static std::vector<bool> permissions(0x400, false);
    if(permissions[port])
    {
        return;
    }
    int i = ioperm(port, 1, 1);
    if(i == -1)
        B_ERROR_Errno();
    permissions[port] = true;
}

int B_FuncINP(int port)
{
    { int res;
      if(VGA_Palette_Emulator.DoINP(port,res)) return res;
      if(VGA_Adlib_Emulator.DoINP(port,res)) return res;
      // TODO: Keyboard I/O
    }

    GetPerm(port);
    return inportb(port);
}

void B_StmtOUT(int port, int value)
{
    { if(VGA_Palette_Emulator.DoOUT(port,value)) return;
      if(VGA_Adlib_Emulator.DoOUT(port,value)) return;
    }

    GetPerm(port);
    outportb(port, value);
}

void B_StmtWAIT(int port, int andvalue, int xorvalue=0)
{
    for(;;)
    {
        int value = (B_FuncINP(port) & andvalue) ^ xorvalue;
        if(value != 0) break;
        sched_yield();
    }
}

static int DefSeg = 0;

void B_StmtDEFSEG(int seg)
{
    DefSeg = seg;
}

int B_FuncPEEK(int addr)
{
    addr += DefSeg * 16;

    { int res;
      if(VGA_Textmode_Emulator.DoPEEK(addr,res)) return res;
      if(VGA_Mode13_Emulator.DoPEEK(addr,res)) return res;
      if(BIOSMEM_Emulator.DoPEEK(addr,res)) return res;
    }
    B_ERROR(70); // Permission denied
}

void B_StmtPOKE(int addr, int value)
{
    addr += DefSeg * 16;

    { if(VGA_Textmode_Emulator.DoPOKE(addr,value)) return;
      if(VGA_Mode13_Emulator.DoPOKE(addr,value)) return;
      if(BIOSMEM_Emulator.DoPOKE(addr,value)) return;
    }

    B_ERROR(70); // Permission denied
}

void IOemu_tick(const struct timeval& tv)
{
    static struct timeval old_tv = { 0, 0 };
    if(old_tv.tv_sec == 0
    && old_tv.tv_usec == 0)
    {
        old_tv = tv;
        return;
    }

    double tv_diff =      (tv.tv_sec - old_tv.tv_sec)
                        + (tv.tv_usec - old_tv.tv_usec) * 1e-6;

    old_tv = tv;

    VGA_Adlib_Emulator.Tick(tv_diff);
}

}

#endif
