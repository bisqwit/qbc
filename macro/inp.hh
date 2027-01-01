#include "macro/adlib_emu.hh"
#include "macro/screen.hh"
#include "macro/ioperm.hh"


    int B_FuncINP(int port)
    {
        switch(port)
        {
            case 0x3C9: // VGA PALETTE
                return 0; // FIXME

            case 0x388: case 0x389: case 0x38A: case 0x38B: // ADLIB
                return AdlibEmulator.Input(port & 3);

            case 0x60: // KEYBOARD
                return CurScreen->RawInput();
            case 0x64: // Keyboard status, bit 0: a byte is ready on port 60h.
                B_ServiceUI(true);
                return !B_ScanBytes.empty();
        }
        GetIOperm(port);
        return inportb(port);
    }
