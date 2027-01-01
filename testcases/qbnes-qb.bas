' Emulator for the Nintendo Entertainment System / Famicom
' Created by Joel Yliluoma, copyright (c) in 2014 -- http://iki.fi/bisqwit/
'
' Compile with QB64 (http://www.qb64.net/), or QBC (http://iki.fi/bisqwit/source/qbc.html)
'
' Based on NESEMU1 - https://youtu.be/y71lli8MS8s - But still reimplemented from scratch.
'

' SETTINGS:

CONST tracing=0
CONST nestest=0 ' nestest: Set to 1 for running nestest.nes only

' Set tracing=1 if you want disassembly trace to be written into cpu.log
' as the emulator runs. tracing=2 also tracks memory writesa nd reads,
' and tracing=3 will include various debugging, mostly related to what
' happens inside theP ALU opcodes.

CONST DecimalModeSupport=0

' Just for fun, my emulator emulates a perfect 6502 with all its quirks,
' including the decimal mode, even in undocumented opcodes.
' The NES however does not have contain the decimal mode for patent reasons.
' To make the emulator slightly faster and to pass some pedantic tests,
' keep DecimalModeSupport=0.

CONST GraphicsSupport=5

' Graphics Support options:
'
'     Option   Screen mode       What is displayed
'     0        text              nothing (except PRINTed text)
'     1        graphics          full graphics options
'     2        graphics          full graphics emulation, but
'                                NTSC signal is displayed rather than decoded
'     3        graphics          full graphics emulation, but
'                                NTSC signal is not generated; rather, screen
'                                will show what kind of signal it _would_ generate.
'     4        graphics          NTSC signal is not generated; pixels are rendered verbatim
'     5        graphics          MODE 13 (required when compiling with real QuickBASIC 4.5)

CONST ScanlineMultiple=1 'Screen scaling.
CONST ScreenWidth=320
CONST ScreenHeight=240
CONST PixelCarryHi = ScreenWidth
CONST PixelCarryLo = 2262 '(11+15+256)*8 + 6   (QB64 does not support constant expressions)
CONST LeftDelay = 3 ' How many half-cycles to skip rendering in the left side of the screen. Should be >= 0.

' If you want to only render the game image without borders (with proper aspect ratio),
' use ScreenWidth=291*ScanlineMultiple, PixelCarryLo=2048, LeftDelay=120.

CONST FrameSkip=1

CONST MaxFrameSkipBeforeSlowingDown = 5 '5
CONST GoodFrameSkipBeforeSpeedingUp = 8 '8
CONST AbsoluteMaximumFrameSkip = 500

CONST SignalBufferWidth = 24 'Multiple of 12. Bigger value = potentially more ghosting (depending on TuningQuality).
CONST SinePrecision = 11 'Limit: 32767 / (SignalBufferWidth*SignaLuma3Hi). Lower value = less accurate colors.
CONST YTuningQuality = 12 'Limits: 0-23. The larger number you put, the worse the TV is tuned.
                          '              Decreasing from 12 will produce some chroma dots artifacting.
CONST IQTuningQuality = 0 'Similar to YTuningQuality.
CONST Ymultiplier  = 1104.0! 'Should be (SignalBufferWidth-YTuningQuality)*(SignalLuma3Hi-SignalLuma1Lo)
CONST IQmultiplier =15180.0! 'Should be (SignalBufferWidth-IQTuningQuality)*(SignalLuma3Hi-SignalLuma1Lo)*SinePrecision/1.6.
                             'Adjust if you want to change saturation.
CONST GammaMultiplier = 1.222! ' 2.2/1.8  . Adjust to change gamma.

CONST IntegerColorPrecision   = 192 'Limits observed: -114..291
CONST ColorTranslationTableHi = 319
CONST ColorTranslationTableLo = -128

'These constants are only used in 256-color mode (dithering, GraphicsSupport=5):
CONST BayerDitheringResolution = 4
'Define the linear palette type. The total of these should not exceed 256.
'I.e. 4*7*9 = 252, 5*6*8 = 240, 4*8*8 = 256, 6*6*7 = 252, 5*7*7 = 245.
CONST PaletteResolutionRed   = 5
CONST PaletteResolutionGreen = 7
CONST PaletteResolutionBlue  = 7

CONST SwapROMfile=1
' If you set SwapROMfile=1, the emulator will constantly access the ROM file
' on disk and only keep a 16 kB part of the PRG-ROM and 8 kB part of the CHR-ROM
' resident at times. This is required if you want to run this emulator on QuickBASIC,
' and allows running large ROMs such as Kirby's Adventure on 16-bit DOS without EMS/XMS.


DEFINT A-Z '$STATIC
OPTION BASE 0
DECLARE SUB CartLoad(f$)
DECLARE SUB CPUexecute(mode AS INTEGER, op AS INTEGER)
DECLARE SUB WB(t AS INTEGER)
DECLARE FUNCTION RB% ()
DECLARE SUB dummyRB ()
DECLARE FUNCTION WBr(t AS INTEGER)
DECLARE SUB RBmakeAddr(s AS INTEGER)
DECLARE SUB DisassemblyTrace(where AS INTEGER, op AS INTEGER)
DECLARE SUB SetFlags(pvalue AS INTEGER)
DECLARE SUB MemAccess(w)
DECLARE SUB PPUaccess(w)
DECLARE SUB CartTick ()
DECLARE SUB CPUtick(w)
DECLARE SUB PPUtick ()
DECLARE SUB APUtick(w)
DECLARE SUB APUread ()
DECLARE SUB APUwrite ()
DECLARE FUNCTION HEXs$(value AS LONG, wid AS INTEGER)
DECLARE FUNCTION IncAddr(how AS INTEGER)
DECLARE FUNCTION Flags ()
DECLARE SUB JoyRead(index AS INTEGER)
DECLARE SUB JoyStrobe(how AS INTEGER)
DECLARE SUB CartSetPRG(size AS INTEGER, baseaddr AS INTEGER, index AS INTEGER)
DECLARE SUB CartSetCHR(size AS INTEGER, baseaddr AS INTEGER, index AS INTEGER)
DECLARE SUB CartAccess(w)
DECLARE SUB CartSetMirroring(mode AS INTEGER)
DECLARE SUB PPUrender(mode AS LONG)
DECLARE SUB TelevisionDecode(level AS INTEGER)
DECLARE FUNCTION YUVtoRGB&(yin AS INTEGER, iin AS INTEGER, qin AS INTEGER)
DECLARE FUNCTION YUVtoRGBpaletted(yin AS INTEGER, iin AS INTEGER, qin AS INTEGER, bayer AS INTEGER)

DIM SHARED CPUmodes(0 TO 255) AS INTEGER, CPUops(0 TO 255) AS INTEGER, OpcodeNames$
' Opcode names
CONST oORA= 0,oAND= 1,oEOR= 2,oADC= 3,oSTA= 4,oLDA= 5,oCMP= 6,oSBC= 7,oASLA= 8
CONST oNOP= 9,oBRK=10,oJSR=11,oRTI=12,oRTS=13,oANE=14,oTAX=15,oSBX=16,oROLA=17
CONST oANC=18,oBCS=19,oPHP=20,oPLP=21,oPHA=22,oPLA=23,oDEY=24,oTAY=25,oLSRA=26
CONST oINX=27,oCLD=28,oDEX=29,oBPL=30,oBMI=31,oBVC=32,oBVS=33,oBCC=34,oRORA=35
CONST oINY=36,oBEQ=37,oSED=38,oTSX=39,oASL=40,oROL=41,oLSR=42,oROR=43,oSTX=44
CONST oLDX=45,oDEC=46,oINC=47,oTXA=48,oTXS=49,oSLO=50,oRLA=51,oSRE=52,oRRA=53
CONST oSAX=54,oLAX=55,oDCP=56,oISB=57,oSHS=58,oLAS=59,oBNE=60,oBIT=61,oJMP=62
CONST oJMI=63,oSTY=64,oLDY=65,oCPY=66,oCPX=67,oASR=68,oARR=69,oCLC=70,oSEC=71
CONST oCLI=72,oSEI=73,oTYA=74,oCLV=75, oRESET=76, oNMI=77, oIRQ=78
OpcodeNames$="ORAANDEORADCSTALDACMPSBCASLNOPBRKJSRRTIRTSANETAXSBXROLANCBCS"+_
             "PHPPLPPHAPLADEYTAYLSRINXCLDDEXBPLBMIBVCBVSBCCRORINYBEQSEDTSX"+_
             "ASLROLLSRRORSTXLDXDECINCTXATXSSLORLASRERRASAXLAXDCPISBSHSLAS"+_
             "BNEBITJMPJMISTYLDYCPYCPXASRARRCLCSECCLISEITYACLV"
' Addressing modes and instructions (as used by CPUexecute())
DATA 12,13,11,13,0,0,0,0 ,10,0,40,50, 9,0,40,50:REM 00: BRK,ORA,ASL,SLO,NOP,ORA,ASL,SLO
DATA 10,11,10,11,1,1,1,1 ,20,0, 8,18, 9,0,40,50:REM 08: PHP,ORA,ASL,ANC,NOP,ORA,ASL,SLO
DATA 12,17,16,16,2,2,2,2 ,30,0,40,50, 9,0,40,50:REM 10: BPL,ORA,ASL,SLO,NOP,ORA,ASL,SLO
DATA 10, 6,10,14,3,3,4,4 ,70,0, 9,50, 9,0,40,50:REM 18: CLC,ORA,NOP,SLO,NOP,ORA,ASL,SLO
DATA 12,13,11,13,0,0,0,0 ,11,1,41,51,61,1,41,51:REM 20: JSR,AND,ROL,RLA,BIT,AND,ROL,RLA
DATA 10,11,10,11,1,1,1,1 ,21,1,17,18,61,1,41,51:REM 28: PLP,AND,ROL,ANC,BIT,AND,ROL,RLA
DATA 12,17,16,16,2,2,2,2 ,31,1,41,51, 9,1,41,51:REM 30: BMI,AND,ROL,RLA,NOP,AND,ROL,RLA
DATA 10, 6,10,14,3,3,4,4 ,71,1, 9,51, 9,1,41,51:REM 38: SEC,AND,NOP,RLA,NOP,AND,ROL,RLA
DATA 10,13,11,13,0,0,0,0 ,12,2,42,52, 9,2,42,52:REM 40: RTI,EOR,LSR,SRE,NOP,EOR,LSR,SRE
DATA 10,11,10,11,1,1,1,1 ,22,2,26,68,62,2,42,52:REM 48: PHA,EOR,LSR,ASR,JMP,EOR,LSR,SRE
DATA 12,17,16,16,2,2,2,2 ,32,2,42,52, 9,2,42,52:REM 50: BVC,EOR,LSR,SRE,NOP,EOR,LSR,SRE
DATA 10, 6,10,14,3,3,4,4 ,72,2, 9,52, 9,2,42,52:REM 58: CLI,EOR,NOP,SRE,NOP,EOR,LSR,SRE
DATA 12,13,11,13,0,0,0,0 ,13,3,43,53, 9,3,43,53:REM 60: RTS,ADC,ROR,RRA,NOP,ADC,ROR,RRA
DATA 10,11,10,11,1,1,1,1 ,23,3,35,69,63,3,43,53:REM 68: PLA,ADC,ROR,ARR,JMI,ADC,ROR,RRA
DATA 12,17,16,16,2,2,2,2 ,33,3,43,53, 9,3,43,53:REM 70: BVS,ADC,ROR,RRA,NOP,ADC,ROR,RRA
DATA 10, 6,10,14,3,3,4,4 ,73,3, 9,53, 9,3,43,53:REM 78: SEI,ADC,NOP,RRA,NOP,ADC,ROR,RRA
DATA 11,13,11,13,0,0,0,0 , 9,4, 9,54,64,4,44,54:REM 80: NOP,STA,NOP,SAX,STY,STA,STX,SAX
DATA 10,11,10,11,1,1,1,1 ,24,9,48,14,64,4,44,54:REM 88: DEY,NOP,TXA,ANE,STY,STA,STX,SAX
DATA 12,16,16,15,2,2,5,5 ,34,4,44,54,64,4,44,54:REM 90: BCC,STA,STX,SAX,STY,STA,STX,SAX
DATA 10,14,10, 9,7,4,8,9 ,74,4,49,58,64,4,44,54:REM 98: TYA,STA,TXS,SHS,STY,STA,STX,SAX
DATA 11,13,11,13,0,0,0,0 ,65,5,45,55,65,5,45,55:REM A0: LDY,LDA,LDX,LAX,LDY,LDA,LDX,LAX
DATA 10,11,10,11,1,1,1,1 ,25,5,15,55,65,5,45,55:REM A8: TAY,LDA,TAX,LAX,LDY,LDA,LDX,LAX
DATA 12,17,17,17,2,2,5,5 ,19,5,45,55,65,5,45,55:REM B0: BCS,LDA,LDX,LAX,LDY,LDA,LDX,LAX
DATA 10, 6,10, 6,3,3,6,6 ,75,5,39,59,65,5,45,55:REM B8: CLV,LDA,TSX,LAS,LDY,LDA,LDX,LAX
DATA 11,13,11,13,0,0,0,0 ,66,6, 9,56,66,6,46,56:REM C0: CPY,CMP,NOP,DCP,CPY,CMP,DEC,DCP
DATA 10,11,10,11,1,1,1,1 ,36,6,29,16,66,6,46,56:REM C8: INY,CMP,DEX,SBX,CPY,CMP,DEC,DCP
DATA 12,17,16,16,2,2,2,2 ,60,6,46,56, 9,6,46,56:REM D0: BNE,CMP,DEC,DCP,NOP,CMP,DEC,DCP
DATA 10, 6,10,14,3,3,4,4 ,28,6, 9,56, 9,6,46,56:REM D8: CLD,CMP,NOP,DCP,NOP,CMP,DEC,DCP
DATA 11,13,11,13,0,0,0,0 ,67,7, 9,57,67,7,47,57:REM E0: CPX,SBC,NOP,ISB,CPX,SBC,INC,ISB
DATA 10,11,10,11,1,1,1,1 ,27,7, 9, 7,67,7,47,57:REM E8: INX,SBC,NOP,SBC,CPX,SBC,INC,ISB
DATA 12,17,16,16,2,2,2,2 ,37,7,47,57, 9,7,47,57:REM F0: BEQ,SBC,INC,ISB,NOP,SBC,INC,ISB
DATA 10, 6,10,14,3,3,4,4 ,38,7, 9,57, 9,7,47,57:REM F8: SED,SBC,NOP,ISB,NOP,SBC,INC,ISB
DIM m,n,q,r,s$,s
FOR m=0 TO 31: FOR n=0 TO 7: READ CPUmodes(m*8+n): NEXT: FOR n=0 TO 7: READ CPUops(m*8+n): NEXT n,m

TYPE CPUtype
  A  AS INTEGER
  X  AS INTEGER
  Y  AS INTEGER
  S  AS INTEGER
  PC AS INTEGER
  ' Flags:
  C  AS INTEGER         'Set: <>0       Clear: 0      - possible values: 0,1,&H80,-1
  I  AS INTEGER 'Set: &H04      Clear: &H00   - possible values: &H00,&H04
  D  AS INTEGER           'Set: -1        Clear: 0      - possible values: 0,-1
  V  AS INTEGER 'Set: AND &H40  Clear: 0      - possible values; 0-255
  NZ AS INTEGER         'Possible values: 0-511
                          '     00:  Z=1, N=0
                          '  01-7F:  Z=0, N=0  In other words, 00,100 = Z=1 else Z=0
                          '  81-FF:  Z=0, N=1                >=80     = N=1 else N=0
                          '    100:  Z=1, N=1  Values 100-1FF are used when N and Z are set separately.
                          '101-1FF:  Z=0, N=1  When they are set together, 00-FF are used.
  ' Other:
  nmi        AS INTEGER
  irq        AS INTEGER
  NextOpcode AS INTEGER
  CycleCounter AS INTEGER
  DMCdelay   AS INTEGER 'Number of idle cycles inserted by DPCM DMA
END TYPE

TYPE PPUtype
  'BaseNTA   AS INTEGER '_BIT*2   $2000 BITS 0-1
  Inc        AS INTEGER '     1   $2000 BIT 2
  SPaddr     AS INTEGER         '_BIT*13  $2000 BIT 3, multiplied by &H1000
  BGaddr     AS INTEGER         '_BIT*13  $2000 BIT 4, multiplied by &H1000
  SPsize     AS INTEGER ' 8 or 16
  NMIenabled AS INTEGER '_BIT*1   $2000 BIT 7


  Grayscale  AS INTEGER ' &H3F normally, &H30 when grayscale
  ShowBG8    AS INTEGER '_BIT*1   $2001 BIT 1
  ShowSP8    AS INTEGER '_BIT*1   $2001 BIT 2
  ShowBG     AS INTEGER '_BIT*1   $2001 BIT 3
  ShowSP     AS INTEGER '_BIT*1   $2001 BIT 4
  Show       AS INTEGER           ' Cache of (ShowBG OR ShowSP) (i.e. -1 if either is 1, 0 if both are 0)
  EmphasisPhases AS LONG         '_BIT*12  $2001 BITS 5-7, translated into a phase bitmask, multiplied by &H40

  SPoverflow AS INTEGER ' &H20 when overflow
  SP0hit     AS INTEGER ' &H40 when hit
  InVBlank   AS INTEGER           '_BIT*1   $2002 BIT 7

  'Vaddr components:
  Xcoarse    AS INTEGER    '_BIT*5: Vaddr bits 0-4
  Ycoarse    AS INTEGER    '_BIT*5: Vaddr bits 5-9
  Ycoarse32  AS INTEGER            '        Ycoarse multiplied by 32. Cached for speed reasons.
  BaseNTA    AS INTEGER            '        Vaddr bits 10-11 multiplied by &H400. &H400=horiz, &H800=vert
  FineY      AS INTEGER    '_BIT*3: Vaddr bits 12-14
  OffsetToggle AS INTEGER  '_BIT*1   Used for $2005/$2006 toggles
  'Scroll components:
  XcoarseS   AS INTEGER
  YcoarseS   AS INTEGER
  BaseNTAS   AS INTEGER            ' $2000 bits 0-1 multiplied by &H400
  FineYS     AS INTEGER
  FineXS     AS INTEGER    '_BIT*3
  FineXSdiv  AS INTEGER            ' Cache of 2%~ ^ (15-ppu.FineXS)

  ' Bits in Scroll and Vaddr:
  '   Bit  Position  Numbits  Mask  Name
  '   0    0000      5        001F  Xcoarse
  '   5    0020      5        03E0  Ycoarse
  '   10   0400      1        0400  BaseNTA_h
  '   11   0800      1        0800  BaseNTA_v
  '   12   1000      3        7000  FineY

  AddressLine  AS INTEGER            ' &H4000: Address enabled. &H3FFF = Address. &HFF = Data that was read. &H8000 = Writing.
  ReadBuffer   AS INTEGER            ' &HFF = Read buffer for $2007. &H100 = $2007 access is active. Range: 0-1FF
  TilePat1     AS INTEGER    '         8-bit tile
  TilePat2     AS INTEGER    '         8-bit tile
  TileAttr     AS INTEGER    ' _BIT*2  2-bit attribute read during rendering
  TileNumber   AS INTEGER            ' Temporary during rendering

  ShiftPat1    AS INTEGER    'Two 16-bit shift registers for pattern data
  ShiftPat2    AS INTEGER    'Two 16-bit shift registers for pattern data
  ShiftAttr1   AS INTEGER    'Two 16-bit shift registers for attribute data
  ShiftAttr2   AS INTEGER    'Two 16-bit shift registers for attribute data
  PixelQueue   AS LONG     '6*4 buffer to simulate the rendering pipeline

  OAMposLo   AS INTEGER   '_BIT*2
  OAMposHi   AS INTEGER   '_BIT*6
  OAM2pos    AS INTEGER   '_BIT*5
  OAMphase   AS INTEGER
  OAM3limit  AS INTEGER   'Number of entries in OAM3. Not required, it's here just for speed reasons.

  Row        AS INTEGER           '0..261
  Column     AS INTEGER           '0..341
  CycleCount AS LONG
  RowClass   AS INTEGER
  FrameCount AS LONG

  CurrentSignalMode AS LONG '-3 TO &H3FFFF
END TYPE
TYPE APUchannelType
  ' All channels except triangle and DMC:
  EnvDecayRate         AS INTEGER '_BIT*4 (register 0 bits 0-3)
  EnvDecayDisable      AS INTEGER '_BIT*1 (register 0 bit 4)
  EnvDecayLoopEnable   AS INTEGER '_BIT*1 (register 0 bit 5)
  Envelope      AS INTEGER '_BIT*4 (Current volume level)
  EnvDelay      AS INTEGER '_BIT*4 (counter 0..EnvDecayRate)
  ' All channels except DMC. For triangle, the disable-bit also applies to the Linear Counter.
  LengthCounterDisable AS INTEGER '_BIT*1 (register 0 bit 5). For channel 2, this is bit 7.
  LengthCounterInit    AS INTEGER '_BIT*5 (register 3 bits 3-7)
  LengthCounter AS INTEGER '0-192: initialized through APUlengths()
  ' Square wave channels only:
  DutyCycle            AS INTEGER '_BIT*2 (register 0 bits 6,7) mapped into a 8-bit bitmask.
  SweepShift           AS INTEGER '_BIT*3 (register 1 bits 0-2)
  SweepDecrease        AS INTEGER '_BIT*1 (register 1 bit 3)
  SweepRate            AS INTEGER '_BIT*3 (register 1 bits 4-6)
  SweepEnable          AS INTEGER '_BIT*1 (register 1 bit 7)
  SweepDelay    AS INTEGER '_BIT*3 (counter 0..SweepRate)
  ' All channels except noise:
  WaveLength           AS INTEGER  '_BIT*11 (registers 2-3)
  ' All channels:
  WaveCounter   AS INTEGER
  Phase         AS INTEGER
  Level         AS INTEGER
END TYPE
TYPE APUtype
  ' General
  FrameDelay       AS INTEGER           '_BIT*15
  ChannelsEnabled  AS INTEGER   '_BIT*5
  Frame            AS INTEGER   '_BIT*4
  IRQdisable       AS INTEGER   '_BIT*1
  ' Triangle specific
  LinearCounterInit    AS INTEGER '_BIT*7 (register 0 bits 0-6)
  LinearCounter        AS INTEGER '0-127 (counter 0..LinearCounterInit)
  ' Noise specific
  NoiseFreq            AS INTEGER '_BIT*4 (register 2 bits 0-3)
  NoiseType            AS INTEGER '_BIT*1 (register 2 bit 7)
  NoiseLFSR            AS INTEGER         '15-bit LFSR
  ' DMC specific
  Address              AS INTEGER
  AddressInit          AS INTEGER
  PCMlength            AS INTEGER         '_BIT*8 (register $13)
  LoopEnabled          AS INTEGER '_BIT*1 (register 3 bit 6)
  IRQenable            AS INTEGER '_BIT*1 (register 3 bit 7)
  PCMbyte              AS INTEGER
END TYPE

' CPU and its memory
DIM SHARED cpu as CPUtype, RAM(0 TO &H7FF) AS INTEGER
DIM SHARED addr AS INTEGER, iobyte AS INTEGER, ppuiobyte AS INTEGER

' Joypad I/O
DIM SHARED joyPos(4) AS INTEGER, joyCur(4) AS INTEGER, joyNext(4) AS INTEGER

' PRG-ROM
CONST prgGranularity = &H2000%, prgGranularityPages = &H20%
REDIM SHARED prgROM(0 TO 0) AS INTEGER
DIM SHARED prgBanks(0 TO 7) AS LONG, prgSizePages as INTEGER
DIM SHARED MapReg(0 TO 70) AS INTEGER, MapperNum AS INTEGER
' Many cartridges include 8192 kB of WRAM that may be battery-backed.
DIM SHARED WRAM(0 TO &H1FFF) AS INTEGER

' CHR-ROM
CONST chrGranularity = &H400%, chrGranularityPages = &H4%
REDIM SHARED chrROM(0 TO 0) AS INTEGER
DIM SHARED chrBanks(0 TO 7) AS LONG, chrSizePages AS INTEGER

' PPU and its memory
CONST ntaGranularity = &H400%
DIM SHARED ppu AS PPUtype
DIM SHARED NRAM(0 TO &H1FFF) AS INTEGER, NTA(0 TO 3) AS INTEGER
DIM SHARED PRAM(0 TO &H1F) AS INTEGER, OAM(0 TO &HFF) AS INTEGER
DIM SHARED OAM2(0 TO &H1F) AS INTEGER
DIM SHARED OAM3Tile1(0 TO 7) AS INTEGER, OAM3Tile2(0 TO 7) AS INTEGER
DIM SHARED OAM3x(0 TO 7) AS INTEGER, OAM3Attr(0 TO 7) AS INTEGER
DIM SHARED FrameTimings(0 TO 15) AS SINGLE 'For automatic framerate throttling

' Flag bits for ppu.OAMphase
CONST Sprite0Processed = 4, SpriteTableFull = 8, SpritesFinished = 16

' NTSC television & codec
DIM SHARED SignalHistory(0 TO SignalBufferWidth-1) AS INTEGER, ScaledSine(0 TO 39) AS INTEGER
DIM SHARED SignalLo(0 TO &H3F) AS INTEGER, SignalHi(0 TO &H3F) AS INTEGER
FOR n=0 TO 39: ScaledSine(n) = COS((n-1.9) * ATN(1) * (8/12)) * SinePrecision: NEXT
CONST SignalSync=-1, SignalBlack=-2, SignalBurst=-3 'Special values for ppu.CurrentSignalMode
CONST SignalSyncLo =  0
CONST SignalBurstLo= 14, SignalBurstHi= 60  ' 0.218, 0.931
CONST SignalLuma0Lo= 22, SignalLuma0Hi= 70  ' 0.350, 1.090
CONST SignalLuma1Lo= 33, SignalLuma1Hi= 96  ' 0.518, 1.500
CONST SignalLuma2Lo= 62, SignalLuma2Hi= 125 ' 0.962, 1.960
CONST SignalLuma3Lo= 99, SignalLuma3Hi= 125 ' 1.550, 1.960
' Precalculate the low and high signal chosen for each 64 base colors
PRINT "Pregenerating signal lookup table...";CHR$(13)
FOR n = 0 TO &H3F
  IF (n AND &H0F) >= &H0E THEN r=&H1D ELSE r=n
  SELECT CASE r\&H10
    CASE 0: m=SignalLuma0Lo: q=SignalLuma0Hi
    CASE 1: m=SignalLuma1Lo: q=SignalLuma1Hi
    CASE 2: m=SignalLuma2Lo: q=SignalLuma2Hi
    CASE 3: m=SignalLuma3Lo: q=SignalLuma3Hi
  END SELECT
  IF (r AND &H0F)=13 THEN q=m ELSE IF (r AND &H0F)=0 THEN m=q
  SignalLo(n) = m: SignalHi(n) = q
NEXT

' APU variables
DATA 10,254,20,2, 40, 4,80,6,  160,8,60,10,  14,12,26,14 :'length counters 0-15
DATA 12,16,24,18, 48,20,96,22, 192,24,72,26, 16,28,32,30 :'length counters 16-31
DATA 2,4,8,16,    32,48,64,80, 101,127,190,254, 381,508,1017,2023 :'noise periods
DATA 428,380,340,320, 286,254,226,214, 190,160,142,128, 106,84,72,54 :'dmc periods
DIM SHARED APUlengths(0 TO 31), APUnoisePeriods(0 TO 15), APUperiodsDMC(0 TO 15)
DIM SHARED apu AS APUtype, APUchannels(0 TO 4)AS APUchannelType, SampleRate AS LONG
FOR n=0 TO 31: READ APUlengths(n): NEXT
FOR n=0 TO 15: READ APUnoisePeriods(n): NEXT
FOR n=0 TO 15: READ APUperiodsDMC(n): NEXT
DIM SHARED TurboFactor AS SINGLE
TurboFactor = 1.0

' Initialize PPU's ColumnCategories. For "groups", see PPUsetRowClass for meanings.
' This lookup array is used in PPUtick to determine which actions to perform on each clock cycle.
DIM SHARED ColumnCategories(0 TO (341*9)-1) AS INTEGER
' Bitmask:
'           EDCBA9876543210
'           RyyyyCASVHvhxxx;  xxx=signal type
'                                    1 = Sync
'                                    2 = Black
'                                    3 = Colorburst
'                                    4 = Pulse
'                                    5 = Border
'                                    6 = Game content part 1
'                                    7 = Game content part 2
'                        8    h  =increment Horiz of Vaddr
'                       16    v  =increment Vert of Vaddr
'                       32    H = reset Horiz of Taddr to Vaddr
'                       64    V = reset Vert of Taddr to Vaddr
'                      128    S = shift bitmaps
'                      256    C = clear OAM2
'                      512    A = analyze OAM and write OAM2
'                     1024    R = Reload shifter
'                              yyyy=action type
'                       &H0800       1 = Set nametable address
'                       &H1000       2 = Set attribute table address
'                       &H1800       3 = Act upon nametable data
'                       &H2000       4 = Act upon attribute table data
'                       &H2800       5 = Set background tile address (low)
'                       &H3000       6 = Set background tile address (high)
'                       &H3800       7 = Act upon background tile address (low)
'                       &H4000       8 = Act upon background tile address (high)
'                       &H4800       9 = Set sprite tile address (low)
'                       &H5000      10 = Set sprite tile address (high)
'                       &H5800      11 = Act upon sprite tile address (low)
'                       &H6000      12 = Act upon sprite tile address (high)
DATA 1, 1,280,280, 0,1,2,3,4,5,6,7,8,-1: REM Sync signal: Always at x=280
DATA 2, 1,257,257, 3,6,-1              : REM Black signal: At 257 for groups 3 and 6
DATA 2, 1,271,271, 0,2,5,-1            : REM Black signal
DATA 2,19,305,324, 3,0,2,5,1,4,8,-1    : REM Black signal at 305 and 324 for all groups except 6,7
DATA 3, 1,309,309, 0,1,2,3,4,5,8,-1    : REM Color burst
DATA 4, 1,329,329, 0,1,2,8,-1          : REM Pulse (grayscale border): At x=329 for groups 0-2
DATA 5, 1,0,270,   2,5,-1              : REM Border: At 0-270 for groups 2,5
DATA 5, 1,260,270, 0,-1                : REM Border: At 260-270 for group 0
DATA 5, 1,330,340, 2,0,1,8,-1          : REM Border: At 330-340
DATA 6, 1,1,256,   0,-1                : REM Game content: At x=1-256 for groups 0
DATA 7, 1,257,259, 0,-1                : REM Game content: At x=1-256 for groups 0
DATA   8, 8,8,256,   0,1,-1,       8, 8,328,336,  0,1,-1 : REM IncH: 8-256 and 328-336 on 8 column intervals for groups 0,1
DATA  16, 1,256,256, 0,1,-1                              : REM IncV
DATA  32, 1,257,257, 0,1,-1                              : REM CopyH
DATA  64, 1,280,304,   1,-1                              : REM CopyV
DATA 128, 1,1,255,   0,1,-1,     128, 1,321,336, 0,1,-1  : REM Shift
DATA 256, 2,2,64,    0,-1                                : REM OAM2 clear
DATA 512, 2,66,256,  0,-1                                : REM OAM2 init
DATA 1024,   8,9,257, 0,  -1, 1024,   8,329,337, 0,1,-1  : REM Reloading shifter
DATA &H0800, 8,1,337, 0,1,-1                             : REM NTaddr / setNTaddr
DATA &H1000, 8,3,339, 0,1,-1                             : REM ATaddr / setATaddr
DATA &H1800, 8,2,242, 0,  -1, &H1800, 8,322,330, 0,1,-1  : REM NTload / gotNTdata
DATA &H2000, 8,4,244, 0,  -1, &H2000, 8,324,332, 0,1,-1  : REM ATload / gotATdata
DATA &H2800, 8,5,253, 0,1,-1, &H2800, 8,325,333, 0,1,-1  : REM BGaddrLo / setBGlo
DATA &H3000, 8,7,255, 0,1,-1, &H3000, 8,327,335, 0,1,-1  : REM BGaddrHi / setBGhi
DATA &H3800, 8,6,246, 0,  -1, &H3800, 8,326,334, 0,1,-1  : REM BGloadLo / gotBGlo
DATA &H4000, 8,8,248, 0,  -1, &H4000, 8,328,336, 0,1,-1  : REM BGloadHi / gotBGhi
DATA &H4800, 8,261,317, 0,1,-1   : REM SPaddrLo / setSPlo
DATA &H5000, 8,263,319, 0,1,-1   : REM SPaddrHi / setSPhi
DATA &H5800, 8,262,318, 0,  -1   : REM SPloadLo / gotSPlo
DATA &H6000, 8,264,320, 0,  -1, 0: REM SPloadHi / gotSPhi
5 READ n: IF n<=0 THEN 7
  READ s,m,q 'step,begin,end
6 READ r: IF r<0 THEN 5
  FOR r = r*341+m TO r*341+q STEP s: ColumnCategories(r)=ColumnCategories(r)OR n: NEXT
  GOTO 6
7

'FOR n=0 TO 340: PRINT n,HEX$(ColumnCategories(6*341+n)): NEXT: END


' Swapping support (when you want the emulator to run in about 64 kB of memory)
DIM SHARED SwapFileHandle AS LONG, SwapPRGbasis AS LONG, SwapCHRbasis AS LONG, bs AS STRING
SwapFileHandle = -1

CartLoad COMMAND$ '"ntdec5n1.nes"

OPEN "cpu.log" FOR OUTPUT AS #2

'Graphics initialization. Generate lookup tables for relatively fast YIQ->RGB conversions.
DIM SHARED TranslateColor(ColorTranslationTableLo TO ColorTranslationTableHi) AS INTEGER
PRINT "Pregenerating color lookup table...";CHR$(13)
FOR n=ColorTranslationTableLo TO ColorTranslationTableHi
  p! = n / CSNG(IntegerColorPrecision)
  IF p! <= 1e-3 THEN
    TranslateColor(n) = 0
  ELSEIF p! >= 1 THEN
    TranslateColor(n) = 255
  ELSE
    TranslateColor(n) = CINT(255 * EXP(GammaMultiplier * LOG(p!)))
  END IF
NEXT

  DIM SHARED mode13pixels(ScreenWidth) AS INTEGER
  DIM SHARED TranslateRedBayer(  ColorTranslationTableLo TO ColorTranslationTableHi, 0 TO (BayerDitheringResolution-1)) AS INTEGER
  DIM SHARED TranslateGreenBayer(ColorTranslationTableLo TO ColorTranslationTableHi, 0 TO (BayerDitheringResolution-1)) AS INTEGER
  DIM SHARED TranslateBlueBayer( ColorTranslationTableLo TO ColorTranslationTableHi, 0 TO (BayerDitheringResolution-1)) AS INTEGER
IF GraphicsSupport=5 THEN 'This part is just for QuickBASIC (16-bit DOS)
  ' Set standard mode-13 320x200 graphics mode
  SCREEN 13
  ' Change the graphics mode into 320x240 unchained mode-x (so called "tweaked mode-x")
1 READ s$: m=VAL("&H"+s$): IF m=0 THEN 4 ELSE 3
2 OUT m, n AND 255: OUT m+1, (n\256) AND 255
3 READ s$: n=VAL("&H"+s$): IF n=0 THEN 1 ELSE 2
4 DATA 3C4, 604,100,0
  DATA 3C2, E3E3,0
  DATA 3C4, 300,0
  DATA 3D4, 2C11,0D06,3E07,EA10,AC11,DF12,E715,0616,0014,E317,2813,0
  DATA 3C4, F02,0, 0
  ' Set regular linear 4x7x9 palette (252 colors)
  PRINT "Pregenerating palette...";CHR$(13)
  OUT &H3C8, 0
  FOR n=1 TO PaletteResolutionRed
   FOR m=1 TO PaletteResolutionGreen
    FOR q=1 TO PaletteResolutionBlue
     OUT &H3C9, (n-1)*63\(PaletteResolutionRed-1)
     OUT &H3C9, (m-1)*63\(PaletteResolutionGreen-1)
     OUT &H3C9, (q-1)*63\(PaletteResolutionBlue-1)
  NEXT q,m,n
  ' We use bayer 2x2 dithering matrix...
  PRINT "Pregenerating dithering lookup table...";CHR$(13)
  FOR n=ColorTranslationTableLo TO ColorTranslationTableHi
    FOR m=0 TO BayerDitheringResolution-1
      r = PaletteResolutionBlue-1
      q = INT(TranslateColor(n)*(r/255.0) + (m/BayerDitheringResolution)): IF q>r THEN q=r
      TranslateBlueBayer(n,m) = q
      r = PaletteResolutionGreen-1
      q = INT(TranslateColor(n)*(r/255.0) + (m/BayerDitheringResolution)): IF q>r THEN q=r
      TranslateGreenBayer(n,m) = q*PaletteResolutionBlue
      r = PaletteResolutionRed-1
      q = INT(TranslateColor(n)*(r/255.0) + (m/BayerDitheringResolution)): IF q>r THEN q=r
      TranslateRedBayer(n,m) = q*(PaletteResolutionGreen*PaletteResolutionBlue)
    NEXT
  NEXT
ELSEIF GraphicsSupport>=2 THEN
  SCREEN 13 :
ELSEIF GraphicsSupport>0 THEN
  SCREEN 13 :  : REM display
END IF
'SCREEN 0: WIDTH 80,25 : CLS

'Reset
cpu.NZ=1 'Clear ZF & NF
addr=&H4017: iobyte=&H40: APUwrite 'disable IRQ
apu.NoiseLFSR = 1

SampleRate = 8000

CPUexecute 0, oRESET
IF nestest=1 THEN cpu.PC = &HBFFF: ppu.Column=332: ppu.Row=240: CPUexecute 0, oNOP

DO
   CPUexecute CPUmodes(cpu.NextOpcode), CPUops(cpu.NextOpcode)
LOOP
END



SUB CPUexecute(mode AS INTEGER, op AS INTEGER)
  DIM i1 AS INTEGER, i2 AS INTEGER, d AS INTEGER
  DIM s AS INTEGER, l AS INTEGER
  DIM ldc AS INTEGER, udc AS INTEGER, lbc AS INTEGER, ubc AS INTEGER
  DIM t AS INTEGER, f AS INTEGER

  '10= mode 0 implied
  '11= mode 1 immediate
  '12= mode 2 (branch, JSR and BRK)
  '0 = mode 3 zeropage
  '2 = mode 4 zero-x
  '5 = mode 5 zero-y
  '13= mode 6 indexed-indirect-x
  '16= mode 7 indirect-indexed-y W or RMW (such as ROL)
  '17= mode 7 indirect-indexed-y R        (such as LDA)
  '1 = mode 8 absolute
  '4 = mode 9 absolute-indexed-x W or RMW  (such as INC)
  '3 = mode 9 absolute-indexed-x R         (such as ORA)
  '14= mode 10 absolute-indexed-y W or RMW (such as DCP)
  '6 = mode 10 absolute-indexed-y R        (such as LDX)
  '
  ' Specials:
  '
  '15 = Opcode 93 (SAX/SHA iy):       Buggy 16 with A & X
  ' 9 = Opcode 9B (SHS absy):         Buggy 14 with A & X
  ' * = Opcode 9F (SAX/SHA absy):     Buggy 14 with A & X
  ' 7 = Opcode 9C (SHY/SYA/SAY absx): Buggy 4  with Y
  ' 8 = Opcode 9E (SHX/SXA/XAS absy): Buggy 14 with X
  '
  ' 83 = SAX indx doesn't need special treatment
  ' 87 = SAX zp,  doesn't need special treatment
  ' 8F = SAX abs, doesn't need special treatment
  ' 93 = SHA indy
  ' 97 = SAX zpy, doesn't need special treatment
  ' 9B = SHS absy
  ' 9C = SHY absx
  ' 9E = SHX absy
  ' 9F = SHA absy

  ' At entrance, cpu.PC points to the SECOND byte of opcode
  addr = cpu.PC
  ON mode GOTO mAbs,mZX,mAbsXR,mAbsXW,mZY,mAbsYR,mSHY,mSHX,mSHS,mImpl,mImm,mBranch,mIndX,mAbsYW,mSAX,mIndYW,mIndYR
  '^ QuickBASIC does not optimize SELECT CASE well, but at least it optimizes ON..GOTO.
       s=RB%: cpu.PC=cpu.PC+1: addr=s: s=255: GOTO DoneMode '0: mZP
mZX:   s=RB%: cpu.PC=cpu.PC+1: addr=s: dummyRB : f=IncAddr(cpu.X) : s=255: GOTO DoneMode '+x
mZY:   s=RB%: cpu.PC=cpu.PC+1: addr=s: dummyRB : f=IncAddr(cpu.Y) : s=255: GOTO DoneMode '+y
mIndX: s=RB%: cpu.PC=cpu.PC+1: addr=s: dummyRB : f=IncAddr(cpu.X)
                                         s=RB% : f=IncAddr(1): GOTO AbsNoIndex 'ind+x
mIndYW:s=RB%: cpu.PC=cpu.PC+1: addr=s: s=RB% : f=IncAddr(1): f=cpu.Y: GOTO AbsWrite  'ind+y WRITE
mIndYR:s=RB%: cpu.PC=cpu.PC+1: addr=s: s=RB% : f=IncAddr(1): f=cpu.Y: GOTO AbsRead   'ind+y READ
mSAX:  s=RB%: cpu.PC=cpu.PC+1: addr=s: s=RB% : f=IncAddr(1): f=cpu.Y: d=cpu.X AND cpu.A: GOTO AbsBuggy

mAbs:  s=RB%: cpu.PC=cpu.PC+1: GOTO AbsPCnoIndex
     AbsPCnoIndex: addr=cpu.PC: cpu.PC=cpu.PC+1
     AbsNoIndex:   RBmakeAddr s
       s=255: GOTO DoneMode

mAbsXW:s=RB%: cpu.PC=cpu.PC+1: f=cpu.X: GOTO AbsPCwrite
mAbsYW:s=RB%: cpu.PC=cpu.PC+1: f=cpu.Y 'GOTO AbsPCwrite
     AbsPCwrite:   addr=cpu.PC: cpu.PC=cpu.PC+1
     AbsWrite:     RBmakeAddr s: f=IncAddr(f):           dummyRB : addr=addr+f 'abs+reg WRITE
       s=255: GOTO DoneMode

mAbsXR:s=RB%: cpu.PC=cpu.PC+1: f=cpu.X: GOTO AbsPCread
mAbsYR:s=RB%: cpu.PC=cpu.PC+1: f=cpu.Y 'GOTO AbsPCread
     AbsPCread:    addr=cpu.PC: cpu.PC=cpu.PC+1
     AbsRead:      RBmakeAddr s: f=IncAddr(f): IF f THEN dummyRB : addr=addr+f 'abs+reg READ
       GOTO DoneMode

mSHS:  s=RB%: cpu.PC=cpu.PC+1: f=cpu.Y: d=cpu.X AND cpu.A: GOTO AbsPCbuggy
mSHY:  s=RB%: cpu.PC=cpu.PC+1: f=cpu.X: d=cpu.Y: GOTO AbsPCbuggy
mSHX:  s=RB%: cpu.PC=cpu.PC+1: f=cpu.Y: d=cpu.X' GOTO AbsPCbuggy
     AbsPCbuggy:   addr=cpu.PC: cpu.PC=cpu.PC+1
     AbsBuggy:     RBmakeAddr s: f=IncAddr(f): dummyRB : s=((addr+f)\256) AND d: IF f THEN addr=(addr AND 255)+256*s
       GOTO DoneMode
     ' According to VICE, here's how the buggy should work:
     '     1. Do misread normally
     '     2. If the address wrapped, "correct" the address by anding the HIGH byte with the input register
     '     Whether or not it did wrap, the value stored is the corrected highbyte AND input register
     '
     '     Example: X=$30, Y=$31    SHY $EAEA,X first reads from $EA1A, then writes $21 into $211A.
     '              X=$30, Y=$31    SHY $EA1A,X first reads from $EA4A, then writes $21 into $EA4A.
mBranch:s=RB%' GOTO mImm
mImm:           cpu.PC=cpu.PC+1: GOTO DoneMode
mImpl:  s=RB%'                 GOTO DoneMode
DoneMode:

  IF tracing>=3 THEN PRINT #2,USING "mode=## addr=\  \ t=\\ PC=\  \"; mode; HEXs$(CLNG(addr)AND &HFFFF&,4); HEXs$((s),2); HEXs$(CLNG(cpu.PC)AND &HFFFF&,4)

  'FIXME: BIG PROBLEM:
  '  QB64 is a horribly unoptimizing compiler. In particular, it never generates switch-cases.
  '  Even if you try to use ON expr GOTO a,b,c .. It will still make a long sequence of if()s.
  '  The problem: The performance of sequence of ifs is O(N) whereas switch is O(1).
  '  There does not seem to be any way to make QB64 generate switches.
  '  Since it cannot do function arrays either, the only way this could be made faster
  '  is by using binary search on the opcode. Silly...
  'This is the major reason you see a HUGE performance boost when you compile this
  'program with QBC (http://bisqwit.iki.fi/source/qbc.html) rather than with QB64.

  'QuickBASIC also does not optimize SELECT-CASES, but at least it optimizes ON..GOTO!
  'Note: BC has a limit. Of course it does. It can't put all these labels in one ON..GOTO.
  '"Too many labels". Luckily, dividing it in half is enough.
  IF op<oINY THEN
    ON op-oORA+1 GOTO doORA,doAND,doEOR,doADC,doSTA,doLDA,doCMP,doSBC,doASLA,_
                      doNOP,doBRK,doJSR,doRTI,doRTS,doANE,doTAX,doSBX,doROLA,_
                      doANC,doBCS,doPHP,doPLP,doPHA,doPLA,doDEY,doTAY,doLSRA,_
                      doINX,doCLD,doDEX,doBPL,doBMI,doBVC,doBVS,doBCC,doRORA
  ELSE
    ON op-oINY+1 GOTO doINY,doBEQ,doSED,doTSX,doASL,doROL,doLSR,doROR,doSTX,_
                      doLDX,doDEC,doINC,doTXA,doTXS,doSLO,doRLA,doSRE,doRRA,_
                      doSAX,doLAX,doDCP,doISB,doSHS,doLAS,doBNE,doBIT,doJMP,_
                      doJMI,doSTY,doLDY,doCPY,doCPX,doASR,doARR,doCLC,doSEC,_
                      doCLI,doSEI,doTYA,doCLV, doRESET, doNMI, doIRQ
  END IF
  PRINT #2, "RESET HIT: UNKNOWN OPCODE ";op
  ERROR 5

doNOP: IF mode<>10 THEN dummyRB
       GOTO doneOp
doCLC: cpu.C=0: GOTO doneOp
doSEC: cpu.C=1: GOTO doneOp
doCLD: cpu.D=0: GOTO doneOp
doSED: cpu.D=-1: GOTO doneOp
doCLV: cpu.V=&H00: GOTO doneOp
doCLI: cpu.I=&H00: GOTO doneOp
doSEI: cpu.I=&H04: GOTO doneOp
doBMI: IF (cpu.NZ >= &H80)     THEN GOTO branchop ELSE GOTO doneOp
doBPL: IF (cpu.NZ < &H80)      THEN GOTO branchop ELSE GOTO doneOp
doBVS: IF (cpu.V AND &H40)     THEN GOTO branchop ELSE GOTO doneOp
doBVC: IF (cpu.V AND &H40)=0   THEN GOTO branchop ELSE GOTO doneOp
doBEQ: IF (cpu.NZ AND &HFF)=0  THEN GOTO branchop ELSE GOTO doneOp
doBNE: IF (cpu.NZ AND &HFF)<>0 THEN GOTO branchop ELSE GOTO doneOp
doBCS: IF cpu.C                THEN GOTO branchop ELSE GOTO doneOp
doBCC: IF cpu.C=0 THEN 'GOTO branchop
     branchop:
         addr = cpu.PC: dummyRB ' Read next opcode, but discard it
         DIM bytetemp AS INTEGER
         bytetemp = (s AND 127) - (s AND 128)
         ' Bytetemp casts "t" as signed 8-bit. If there is no INTEGER available,
         ' it could be rewritten as: bytetemp = (t AND &H7F) - (t AND &H80)
         f = IncAddr(bytetemp): IF f THEN dummyRB: addr = addr+f
         cpu.PC = addr
       END IF
       GOTO doneOp
    ' Memory stores
doSTA: WB            cpu.A: GOTO doneOp
doSTX: WB      s AND cpu.X: GOTO doneOp           'also SHX/SXA
doSTY: WB      s AND cpu.Y: GOTO doneOp           'also SHY/SYA
doSAX: WB      s AND cpu.A AND cpu.X : GOTO doneOp'also SHA,AHX
doSHS: cpu.S =   WBr(cpu.A AND cpu.X): GOTO doneOp
    ' Memory loads
doLDA: s = RB%:                              GOTO ANZdoneOp
doLDX: s = RB%:                     cpu.X=s: GOTO NZdoneOp
doLDY: s = RB%:                     cpu.Y=s: GOTO NZdoneOp
doLAX: s = RB%:                     cpu.X=s: GOTO ANZdoneOp
doLAS: s = RB% AND cpu.S : cpu.S=s: cpu.X=s: GOTO ANZdoneOp
    ' Register transfers
doTXS: s =           cpu.X : cpu.S=s:          GOTO doneOp
doTXA: s =           cpu.X :                   GOTO ANZdoneOp
doTYA: s =           cpu.Y :                   GOTO ANZdoneOp
doTAX: s =           cpu.A :          cpu.X=s: GOTO NZdoneOp
doTAY: s =           cpu.A :          cpu.Y=s: GOTO NZdoneOp
doTSX: s =           cpu.S :          cpu.X=s: GOTO NZdoneOp
    ' Simple arithmetic
doAND: s = RB% AND cpu.A :                   GOTO ANZdoneOp
doORA: s = RB%  OR cpu.A :                   GOTO ANZdoneOp
doEOR: s = RB% XOR cpu.A :                   GOTO ANZdoneOp
doANE: s = RB% XOR cpu.X :                   GOTO ANZdoneOp
doANC: s = RB% AND cpu.A : cpu.C=s AND &H80: GOTO ANZdoneOp
doDEX: s = (cpu.X-1)AND 255 :         cpu.X=s: GOTO NZdoneOp
doINX: s = (cpu.X+1)AND 255 :         cpu.X=s: GOTO NZdoneOp
doDEY: s = (cpu.Y-1)AND 255 :         cpu.Y=s: GOTO NZdoneOp
doINY: s = (cpu.Y+1)AND 255 :         cpu.Y=s: GOTO NZdoneOp
doDEC: s =  WBr(WBr(RB%)-1):                 GOTO NZdoneOp
doINC: s =  WBr(WBr(RB%)+1):                 GOTO NZdoneOp
doDCP: i1 = WBr(WBr(RB%)-1) XOR 255: i2=cpu.A: GOTO CMPcommon 'DEC+CMP
doISB: i1 = WBr(WBr(RB%)+1) XOR 255          : GOTO SBCcommon 'INC+SBC
    ' Shifts
doSLO: s =      WBr(RB%):                    cpu.C=s AND &H80: s=WBr(s+s)      OR cpu.A:GOTO ANZdoneOp ' ASL+ORA
doASL: s =      WBr(RB%):                    cpu.C=s AND &H80: s=WBr(s+s):              GOTO NZdoneOp
doASLA:s = cpu.A          :                    cpu.C=s AND &H80:   s =(s+s)     AND 255:  GOTO ANZdoneOp
doRLA: s =      WBr(RB%): lbc = -(cpu.C<>0): cpu.C=s AND &H80: s=WBr(s+s+lbc) AND cpu.A:GOTO ANZdoneOp ' ROL+AND
doROL: s =      WBr(RB%): lbc = -(cpu.C<>0): cpu.C=s AND &H80: s=WBr(s+s+lbc):          GOTO NZdoneOp
doROLA:s = cpu.A          : lbc = -(cpu.C<>0): cpu.C=s AND &H80:    s=(s+s+lbc) AND 255:  GOTO ANZdoneOp
doSRE: s =      WBr(RB%):                    cpu.C=s AND 1:    s=WBr(s\2)     XOR cpu.A:GOTO ANZdoneOp ' LSR+EOR
doLSR: s =      WBr(RB%):                    cpu.C=s AND 1:    s=WBr(s\2):              GOTO NZdoneOp
doLSRA:s = cpu.A          :                    cpu.C=s AND 1:       s= s\2:               GOTO ANZdoneOp
doASR: s = cpu.A AND RB%:                    cpu.C=s AND 1:       s= s\2:               GOTO ANZdoneOp 'TODO: Write-back the original value or not?
doRRA: s =      WBr(RB%): lbc = -(cpu.C<>0): cpu.C=s AND 1:   i1=WBr(s\2+128*lbc):      GOTO ADCcommon 'ROR+ADC;
doROR: s =      WBr(RB%): lbc = -(cpu.C<>0): cpu.C=s AND 1:    s=WBr(s\2+128*lbc):      GOTO NZdoneOp
doRORA:s = cpu.A          : lbc = -(cpu.C<>0): cpu.C=s AND 1:       s= s\2+128*lbc:       GOTO ANZdoneOp
    ' Arithmetic
doADC: i1=RB%:                  ' GOTO ADCcommon
    ADCcommon:                   :i2=cpu.A: s = 0: d=-(cpu.C<>0): GOTO aluop
doSBC: i1=RB% XOR 255           ' GOTO SBCcommon
    SBCcommon:                   :i2=cpu.A: s = 2: d=-(cpu.C<>0): GOTO aluop
doARR: i1=RB% AND cpu.A:i2=i1   : s = 4: d=-(cpu.C<>0): GOTO aluop ' ARR needs carry in d only for ROR
doSBX: i1=RB% XOR 255  :i2=cpu.A AND cpu.X: s = 9: d=1: GOTO aluop 'a.k.a. ASX
doCPX: i1=RB% XOR 255  :i2=cpu.X: GOTO CMPcommon
doCPY: i1=RB% XOR 255  :i2=cpu.Y: GOTO CMPcommon
doCMP: i1=RB% XOR 255  :i2=cpu.A' GOTO CMPcommon
    CMPcommon:                                s = 1: d=1 'GOTO aluop
    aluop:
      IF tracing>=3 THEN PRINT #2, "aluop "; s; "i1=";i1;"i2=";i2;"d=";d
      ' This is the ALU core. Process the following instructions:

      ' s=1 : CMP,CPX,CPY,DCP,SBC:  Sub=Yes, Carry=1       (+8 = SBX)
      ' s=2 : SBC,ISB  Decimal=yes, Sub=Yes, Carry=Flag
      ' s=0 : ADC,RRA  Decimal=yes, Sub=No,  Carry=Flag
      ' s=4 : ARR      Decimal=yes, Sub=No,  Carry=anything

      t = (i1 AND &HF0) + (i2 AND &HF0)     ' Calculate the upper nibbles sum (00-1E0).
      l = (i1 AND &H0F) + (i2 AND &H0F) + d ' Calculate the lower nibbles sum (00-1F), with carry = either 1 or the C flag.
      ' Note: Separation of the nibbles is only useful for decimal mode support.
      '       However, for code simplicity we drive all cases through the same code,
      '       even though it incurs a small performance penalty.
      '       Note: This code is accurate. It produces identical results and flags
      '             for all possible inputs compared to the real 6502.

      IF tracing>=3 THEN PRINT #2, "aluop t=";t;"l=";l

      cpu.NZ = (t+l)AND 255   ' Always calculate Z flag from the binary addition. Doesn't affect ARR.

      IF DecimalModeSupport AND cpu.D AND (s AND 3)=0 THEN
        ldc = l >= &H0A        ' Lower-half decimal carry (used by ADC and ARR)
        l = l + (ldc AND &H06) ' Decimal correction for ADC. Doesn't affect ARR.
      END IF

      lbc = l >= &H10        ' Lower-half binary carry (used by everything except ARR)
      t = t + (lbc AND &H10) ' Carry from lower nibble to higher nibble. Doesn't affect ARR
      ubc = t >= &H100       ' Upper-half binary carry (used by everything)

      IF DecimalModeSupport THEN
        udc = t >= &HA0        ' Upper-half decimal carry (used by ADC and ARR)
      END IF

      IF (s AND 1)=0 THEN cpu.V = ((i1 XOR t)AND(i2 XOR t))\2        'V flag is set for everything except CMP and SBX
      IF (s AND 4)   THEN t = i1\2+128*d: cpu.NZ=t: l=t: t=t AND &HF0 'ARR does ROR and decomposes the operand again

      cpu.NZ = cpu.NZ OR ((t*2)AND &H100): cpu.C=ubc  ' Calculate N and C flags

      IF tracing>=3 THEN PRINT #2, "aluop t=";t;"l=";l;"lbc=";lbc;"udc=";udc;"ubc=";ubc;"NZ=";cpu.NZ;"C=";cpu.C

      IF DecimalModeSupport AND cpu.D THEN 'Decimal mode corrections
        IF (s AND 3)=0  AND udc THEN t = t+&H60: cpu.C=1                                ' ADC & ARR
        IF (s AND 4)    AND ldc THEN l = l+&H06                                         ' ARR only
        IF (s AND 2)            THEN l = l+(NOT lbc AND &H0A): t = t+(NOT ubc AND &HA0) ' SBC only
      END IF

      IF (s AND 1)=0 THEN cpu.A = (t AND &HF0) OR (l AND &H0F) 'Everything saves to A except CMP and SBX
      IF (s AND 8)   THEN cpu.X = (t AND &HF0) OR (l AND &H0F) 'SBX saves to X, though
    GOTO doneOp

    ' Bit is an oddball command that is hard to categorize.
doBIT: s=RB%: cpu.V = s: cpu.NZ = ((s*2) AND &H100) OR (s AND cpu.A): GOTO doneOp

    ' Stack and control-flow operations
doPLA: addr=&H100+cpu.S: dummyRB: f=IncAddr(1): s=RB%: cpu.S=addr AND 255: GOTO ANZdoneOp
doPLP: addr=&H100+cpu.S: dummyRB: f=IncAddr(1): s=RB%: cpu.S=addr AND 255: SetFlags s: GOTO doneOp
doRTS: addr=&H100+cpu.S: dummyRB: f=IncAddr(1): s=RB%:
                                  f=IncAddr(1): cpu.S=addr AND 255
                                      RBmakeAddr s: cpu.PC=addr: CALL dummyRB: cpu.PC=cpu.PC+1: GOTO doneOp
doRTI: addr=&H100+cpu.S: dummyRB: f=IncAddr(1): s=RB%: SetFlags s
                                  f=IncAddr(1): s=RB%
                                  f=IncAddr(1): cpu.S=addr AND 255
                                      RBmakeAddr s: cpu.PC=addr: GOTO loadNextOp
doPHA: addr=&H100+cpu.S: WB cpu.A:          f=IncAddr(-1): cpu.S=addr AND 255: GOTO doneOp
doPHP: addr=&H100+cpu.S: WB Flags OR &H30  :f=IncAddr(-1): cpu.S=addr AND 255: GOTO doneOp
doJSR: dummyRB
       addr=&H100+cpu.S: WB INT(cpu.PC/256) :f=IncAddr(-1)
                         WB cpu.PC AND 255  :f=IncAddr(-1): cpu.S=addr AND 255
                         addr=cpu.PC: RBmakeAddr s: cpu.PC=addr: GOTO loadNextOp
doJMP:                                cpu.PC = addr: GOTO doneOp
doJMI: s=RB%: f=IncAddr(1):         RBmakeAddr s: cpu.PC=addr: GOTO loadNextOp

doBRK: d=&HFE: s=&H30: GOTO IntrCommon
doIRQ: d=&HFE: s=&H20: cpu.PC=cpu.PC-1: GOTO IntrCommon
doNMI: d=&HFA: s=&H20: cpu.PC=cpu.PC-1 'GOTO IntrCommon
          IntrCommon:    addr=&H100+cpu.S
                         ' INT(value/256) is done as a substitute to the lack of right-shift in QB.
                         ' value \ 256 will round incorrectly for negative values.
                         WB INT(cpu.PC/256) :f=IncAddr(-1)
                         WB cpu.PC AND 255  :f=IncAddr(-1)
                         WB Flags OR s      :f=IncAddr(-1) 'GOTO VecJumpCommon
          VecJumpCommon: cpu.S=addr AND 255
                         addr=&HFF00+d: s=RB%: f=IncAddr(1): cpu.I=&H04
                                      RBmakeAddr s: cpu.PC=addr: GOTO loadNextOp
doRESET: d=&HFC: addr=&H100+cpu.S
                         CALL dummyRB      :f=IncAddr(-1)
                         CALL dummyRB      :f=IncAddr(-1)
                         CALL dummyRB      :f=IncAddr(-1): GOTO VecJumpCommon

ANZdoneOp:
  cpu.A=s
NZdoneOp:
  cpu.NZ=s
doneOp:
  addr=cpu.PC
loadNextOp:
  'IF tracing THEN PRINT #2, "Next opcode loading from "; HEXs$((addr),4)
  cpu.NextOpcode = RB% ' Loads next opcode.

  ' If the DPCM channel inserted some delays, process them here.
  WHILE cpu.DMCdelay > 0
    dummyRB
    cpu.DMCdelay = cpu.DMCdelay - 1
  WEND

  IF(cpu.nmi AND 6)=2 THEN ' Rising edge has been detected
    cpu.nmi = cpu.nmi OR 4     ' Don't clear edge (or it will be detected again), but mark it as processed
    IF tracing>=1 THEN DisassemblyTrace cpu.PC, oNMI
    CPUexecute 0, oNMI
  ELSEIF cpu.irq<>0 AND cpu.I=0 THEN
    IF tracing>=1 THEN DisassemblyTrace cpu.PC, oIRQ
    CPUexecute 0, oIRQ
  ELSE
    IF tracing>=1 THEN DisassemblyTrace cpu.PC, cpu.NextOpcode  '#2
    cpu.PC = cpu.PC+1
  END IF
  IF cpu.nmi AND 1 THEN
    cpu.nmi = cpu.nmi OR 2       ' Remember that we saw an edge
  ELSEIF cpu.nmi AND 4 THEN
    cpu.nmi = 0              ' Only when it has been processed and the NMI no longer active, clear the edge flag
  END IF
END SUB

' Increments the addressline by given delta. Does not carry between the lower and higher byte.
' Instead, the carry is returned as a "correction" value which can be manually added later.
FUNCTION IncAddr(how AS INTEGER)  ' how = -128 .. 255
  DIM sum AS INTEGER
  sum   = addr + how   'Outcome if the CPU calculated right
  addr  = (addr AND &HFF00) OR (sum AND &HFF) ' Outcome when it doesn't
  IncAddr = sum - addr 'How to correct it
END FUNCTION

' Memory-write cycle by the CPU
SUB WB(t AS INTEGER)
  iobyte = t AND 255
  MemAccess 1
END SUB

' Memory-read cycle by the CPU
FUNCTION RB%
  MemAccess 0
  RB% = iobyte
END FUNCTION

' Memory-read cycle without storing the result (because in BASIC you can't call functions without storing the result)
SUB dummyRB
  MemAccess 0
END SUB

' WBr is like WB, but it also returns the byte that was written.
FUNCTION WBr(t AS INTEGER)
  WBr = t AND 255
  WB t
END FUNCTION

SUB RBmakeAddr(s AS INTEGER)
  IF LEN(s) = 1 THEN
    addr = RB% * &H100 + s
    '^ Nice, but causes Overflow Error in QuickBASIC IDE.
    '  Doesn't cause an error in the BC-compiled EXE though.
  ELSE
    addr = RB%
    IF addr AND &H80 THEN addr = ((addr AND &H7F) * &H100 + s) OR &H8000 ELSE addr = addr * &H100 + s
  END IF
END SUB

' Composes a byte from the the CPU's flags (used in interrupts and PHP)
FUNCTION Flags
  DIM v AS INTEGER
  v = (cpu.V AND &H40) OR cpu.I
  IF cpu.C THEN v = v OR 1
  IF cpu.D THEN v = v OR 8
  IF (cpu.NZ >= &H80)    THEN v = v OR &H80 ' N flag
  IF (cpu.NZ AND &HFF)=0 THEN v = v OR &H02 ' Z flag
  Flags = v
END FUNCTION

' Decomposes a byte into the CPU's flags (used in PLP and RTI)
SUB SetFlags(pvalue AS INTEGER)
  cpu.C = pvalue AND 1
  cpu.I = pvalue AND &H04
  cpu.D =(pvalue AND 8)<>0
  cpu.V = pvalue AND &H40
  cpu.NZ = (pvalue AND &H80)*2 + 2 - (pvalue AND 2)
END SUB

SUB CPUtick(w)
  ' For every CPU tick, the PPU is clocked three times on the NTSC.
  ' On the PAL, the ratio would be 3.2 cycles per CPU clock.
  PPUtick
  PPUtick
  PPUtick
  ' The APU runs at the same clock rate as the CPU.
  APUtick w
  cpu.CycleCounter = (cpu.CycleCounter + 1) AND &HFF

  ' nmi values:
  '         00  -
  '         01  NMI fired:                                  Possible followups: 00,03
  '         02  NMI no longer active, but edge was detected
  '         03  NMI fired and edge detected                 Possible followups: 02,07
  '         04unused
  '         05unused
  '         06  NMI no longer active, but edge was detected and processed    Followups: 00
  '         07  NMI fired and edge detected and processed   Possibly followups: 06
END SUB

' Memory access as invoked by the CPU. Decodes the address line and fires
' the memory access to the respectable party. w=0 for read, w=1 for write.
' The global varible "Addr" designates the memory address that is being accessed.
SUB MemAccess(w)
  ' Because APUtick (invoked by CPUtick) may rewrite iobyte,
  ' we place it before reading and after writing, so that
  ' replacing iobyte will cause no harm.
  IF w=0 THEN CPUtick 0

  IF tracing>=2 THEN IF w   THEN PRINT #2, USING "Writes \\ to \  \"; HEXs$((iobyte),2), HEXs$(CLNG(addr)AND &HFFFF&,4)

  IF addr AND &H8000 THEN
    CartAccess w
  ELSEIF addr < &H2000 THEN
    ' 0000-1FFF
    IF w THEN RAM(addr AND &H7FF) = iobyte ELSE iobyte = RAM(addr AND &H7FF)
  ELSEIF addr < &H4000 THEN
    ' 2000-3FFF
    IF w<>0 THEN ppuiobyte = iobyte
    PPUaccess w
    IF w=0 THEN iobyte = ppuiobyte
  ELSEIF addr <= &H4013 THEN
    ' 4000 to 4013 (write only):
    IF w THEN APUwrite
  ELSEIF addr >= &H4018 THEN
    CartAccess w
  ELSE
    ON addr-&H4014 GOTO a4015,a4016,a4017
      '4014 (read/write)
      IF w=0 THEN GOTO DoneAddr
      ' first, do one idle tick (TODO: two if falls on odd CPU cycle)
      DO: CPUtick 1: LOOP WHILE (cpu.CycleCounter AND 1)=0
      DIM a AS INTEGER, c AS INTEGER
      c = (iobyte AND 7) * &H100&
      FOR a=0 TO 255
        addr=c+a:    MemAccess 0
        addr=&H2004: MemAccess 1
      NEXT
      GOTO DoneAddr
    a4015: '4015 (read/write)
      IF w=0 THEN APUread   ELSE APUwrite
      GOTO DoneAddr
    a4016: '4016 (read/write)
      IF w=0 THEN JoyRead 0 ELSE JoyStrobe iobyte
      GOTO DoneAddr
    a4017: '4017 (read/write)
      IF w=0 THEN JoyRead 1 ELSE APUwrite
      'GOTO DoneAddr
  END IF
DoneAddr:
  IF tracing>=2 THEN IF w=0 THEN PRINT #2, USING "Reads from \  \ -> \\"; HEXs$(CLNG(addr)AND &HFFFF&,4); HEXs$((iobyte),2)
  IF w<>0 THEN CPUtick 1
END SUB

SUB JoyRead(index AS INTEGER)
  iobyte = (iobyte AND &HC0) OR (joyNext(index) AND 1)
  joyNext(index) = joyNext(index) \ 2
END SUB

SUB JoyStrobe(how AS INTEGER)
  STATIC player1 AS INTEGER, player2 AS INTEGER

  IF how=0 THEN EXIT SUB

  ' Drain pending scan bytes before latching, including arrow prefixes and repeats.
  DO
    SELECT CASE INP(&H60)
      ' Player1 arrows
      CASE &H48: player1=player1 OR &H10:  CASE &HC8:   player1=player1 AND NOT &H10
      CASE &H50: player1=player1 OR &H20:  CASE &HD0:   player1=player1 AND NOT &H20
      CASE &H4B: player1=player1 OR &H40:  CASE &HCB:   player1=player1 AND NOT &H40
      CASE &H4D: player1=player1 OR &H80:  CASE &HCD:   player1=player1 AND NOT &H80
      ' P,H,A,D:
      CASE 25: player1=player1 OR &H08:    CASE 25+128: player1=player1 AND NOT &H08
      CASE 35: player1=player1 OR &H04:    CASE 35+128: player1=player1 AND NOT &H04
      CASE 30: player1=player1 OR &H02:    CASE 30+128: player1=player1 AND NOT &H02
      CASE 32: player1=player1 OR &H01:    CASE 32+128: player1=player1 AND NOT &H01
    END SELECT
  LOOP WHILE (INP(&H64) AND 1) <> 0

  joyNext(0) = player1
  joyNext(1) = player2
END SUB

SUB APUread
  DIM n AS INTEGER
  iobyte = (iobyte AND &H20) OR (cpu.irq AND &HC0) ' frame IRQ and DMC irq
  FOR n=0 TO 4
    IF APUchannels(n).LengthCounter<>0 THEN iobyte = iobyte OR (2& ^ n)
  NEXT
  PRINT #2, "APUread: IRQ=";HEX$(cpu.irq);";outcome=";HEX$(iobyte)
  cpu.irq = cpu.irq AND &HBF 'disable frame IRQ (&H40)
END SUB

SUB APUwrite
  DIM chno AS INTEGER, n AS INTEGER
  chno = (addr AND &H1F) \ 4
  SELECT CASE addr AND &H1F
    'Square and noise channels, register 0
    CASE 0,4, &H0C
      SELECT CASE (iobyte \ &H40) AND 3
        CASE 0: APUchannels(chno).DutyCycle = &H04
        CASE 1: APUchannels(chno).DutyCycle = &H0C
        CASE 2: APUchannels(chno).DutyCycle = &H3C
        CASE 3: APUchannels(chno).DutyCycle = &HF3
      END SELECT ' Ignored for noise channels
      APUchannels(chno).EnvDecayLoopEnable   = (iobyte \ &H20) AND 1
      APUchannels(chno).LengthCounterDisable = (iobyte \ &H20) AND 1
      APUchannels(chno).EnvDecayDisable      = (iobyte \ &H10) AND 1
      APUchannels(chno).EnvDecayRate         = (iobyte AND &H0F)
      IF APUchannels(chno).EnvDecayDisable  THEN
        APUchannels(chno).Envelope           = (iobyte AND &H0F)
      END IF
      'PRINT #2, "Channel ";chno;" length counter-disable set as ";APUchannels(chno).LengthCounterDisable
    'Square channels, register 1
    CASE 1,5
      APUchannels(chno).SweepEnable          = (iobyte \ &H80) AND 1
      APUchannels(chno).SweepRate            = (iobyte \ &H10) AND 7
      APUchannels(chno).SweepDecrease        = (iobyte \ &H08) AND 1
      APUchannels(chno).SweepShift           = (iobyte AND &H07)
    'Square & triangle channels, register 2
    CASE 2,6,&H0A
      APUchannels(chno).WaveLength = (APUchannels(chno).WaveLength AND &H700) OR iobyte
    'Square and noise channels, register 3
    CASE 3,7, &H0F
      APUchannels(chno).WaveLength = (APUchannels(chno).WaveLength AND &H0FF) OR ((iobyte AND 7)*&H100) ' Ignored for noise channels
      APUchannels(chno).EnvDelay   = APUchannels(chno).EnvDecayRate
      IF APUchannels(chno).EnvDecayDisable=0 THEN APUchannels(chno).Envelope = 15
      APUchannels(chno).Phase      = 0
      GOTO LengthCounterWritten
    CASE 8
      chno=2
      apu.LinearCounterInit = (iobyte AND &H7F)
      IF APUchannels(chno).LengthCounterDisable <> 0 THEN
        apu.LinearCounter = apu.LinearCounterInit 'reload linear counter
      END IF
      APUchannels(chno).LengthCounterDisable = (iobyte \ &H80) AND 1 'Also the linear counter disable flag
      'PRINT #2, "Channel ";chno;" length counter-disable set as ";APUchannels(chno).LengthCounterDisable
    'CASE 9: Triangle channel does not have register 1
    'Triangle channel, register 3
    CASE &H0B
      chno=2
      APUchannels(chno).WaveLength = (APUchannels(chno).WaveLength AND &H0FF) OR ((iobyte AND 7)*&H100)
      apu.LinearCounter     = apu.LinearCounterInit
    LengthCounterWritten:
      APUchannels(chno).LengthCounterInit    = (iobyte \ &H08) AND &H1F
      'PRINT #2, "Channel ";chno;" length counter init set as ";APUchannels(chno).LengthCounterInit
      IF (apu.ChannelsEnabled AND (2^chno)) <> 0 THEN
        APUchannels(chno).LengthCounter = APUlengths( APUchannels(chno).LengthCounterInit )
        'PRINT #2, "Channel ";chno;" length counter initialized as ";APUlengths( APUchannels(chno).LengthCounterInit )
      END IF
    'CASE &H0D: Noise channel does not have register 1
    '' Noise channel register 2
    CASE &H0E
      chno=3
      apu.NoiseType                          = (iobyte \ &H80) AND 1
      apu.NoiseFreq                          = (iobyte AND &H0F)
    'DMC channel register 0
    CASE &H10
      chno=4
      apu.IRQenable                          = (iobyte \ &H80) AND 1
      apu.LoopEnabled                        = (iobyte \ &H40) AND 1
      APUchannels(4).WaveLength              = APUperiodsDMC(iobyte AND &H0F)
    'DMC channel register 1
    CASE &H11
      'TODO: DAC. nesemu1 puts this in channel's linear_counter...
      APUchannels(4).Level                   = (iobyte AND &H7F)
    'DMC channel register 2
    CASE &H12
      chno=4
      apu.Address = (iobyte*&H40) OR &HC000
      apu.AddressInit = apu.Address 'Save as backup for reloading
    'DMC channel register 3
    CASE &H13
      chno=4
      apu.PCMlength = iobyte*16+1
      IF APUchannels(chno).LengthCounter=0 THEN APUchannels(chno).LengthCounter = apu.PCMlength
    '$4015
    CASE &H15
      apu.ChannelsEnabled = iobyte AND &H1F
      'PRINT #2, "Channels enabled: ";apu.ChannelsEnabled
      FOR n=0 TO 4
        IF (apu.ChannelsEnabled AND (2^n)) = 0 THEN
          APUchannels(n).LengthCounter = 0
        ELSEIF n=4 AND APUchannels(n).LengthCounter=0 THEN
          APUchannels(4).LengthCounter = apu.PCMlength
          APUchannels(4).Phase = 0
          apu.Address = apu.AddressInit 'reload address
        END IF
      NEXT
      cpu.irq = cpu.irq AND &H7F 'disable DMC IRQ
    '$4017
    CASE &H17
      apu.IRQdisable = (iobyte \ &H40) AND 1
      apu.FrameDelay = apu.FrameDelay AND 1
      ' ^ Jitter. The correct formula would be to take jitter ^ cyclecounter where cyclecounter
      '           is the global cycle counter and jitter is a global variable that gets xorred
      '           by the low bit of global cycle counter at end of every "frame", according
      '           to blargg_validated_apu. What are these "frames" it speaks of, though?
      '
      apu.Frame      = 6 'assume 5-cycle mode
      IF apu.IRQdisable<>0 THEN cpu.irq = cpu.irq AND &HBF 'disable frame IRQ
      IF (iobyte AND &H80)=0 THEN 'change to 4-cycle mode
        apu.FrameDelay = apu.FrameDelay + 7458+1: apu.Frame = 0 'TODO: Check if this should be 2 instead of 7458
      END IF
  END SELECT
END SUB

SUB APUframeTick
  ' Frames:
  '   Mode 0    Mode 1      Mode=apu.FiveCycleDivider
  '
  ' - - - f    - - - - -    f = fire IRQ if apu.IRQdisable=0
  ' - l - l    l - l - -    l = clock length counters and sweep
  ' e e e e    e e e e -    e = envelope and linear counter
  '
  ' From blargg_validated_apu, we get the following:
  '
  '  mode 0
  '    step 0: 7456 cycles to next step
  '    step 1: 7458 cycles to next step, also clock length
  '    step 2: 7457 cycles to next step
  '    step 3:    1 cycle  to next step, also set irq (irq delay 1) - don't run linear counter
  '    step 4:    1 cycle  to next step, also set irq (irq delay 1), also clock length
  '    step 5: 7457 cycles to next step, also set irq (irq delay now+29831) - don't run linear counter
  '  mode 1
  '    step 6: 7458 cycles to next step, also clock length
  '    step 7: 7456 cycles to next step
  '    step 8: 7458 cycles to next step, also clock length
  '    step 9:14910 cycles to next step
  SELECT CASE apu.Frame
    ' mode 0
    CASE 0: apu.Frame=1: apu.FrameDelay=7456: GOTO NoClockLength
    CASE 1: apu.Frame=2: apu.FrameDelay=7458
    CASE 2: apu.Frame=3: apu.FrameDelay=7457: GOTO NoClockLength
    CASE 3: apu.Frame=4: apu.FrameDelay=1:   IF apu.IRQdisable THEN EXIT SUB ELSE cpu.irq = cpu.irq OR &H40: EXIT SUB
    CASE 4: apu.Frame=5: apu.FrameDelay=1:   IF apu.IRQdisable THEN          ELSE cpu.irq = cpu.irq OR &H40 'enable frame IRQ
    CASE 5: apu.Frame=0: apu.FrameDelay=7457:IF apu.IRQdisable THEN EXIT SUB ELSE cpu.irq = cpu.irq OR &H40: EXIT SUB

    ' mode 1
    CASE 6: apu.Frame=7: apu.FrameDelay=7458
    CASE 7: apu.Frame=8: apu.FrameDelay=7456: GOTO NoClockLength
    CASE 8: apu.Frame=9: apu.FrameDelay=7458
    CASE 9: apu.Frame=6: apu.FrameDelay=14910: GOTO NoClockLength
  END SELECT

  ' Some events are invoked at 96 Hz or 120 Hz rate. Others, 192 Hz or 240 Hz.
  ' 96/120 Hz events:
  ' Length counter (all channels except DMC)
  DIM n AS INTEGER, wl AS INTEGER, s AS INTEGER
  FOR n=0 TO 3
    IF APUchannels(n).LengthCounter<>0 AND APUchannels(n).LengthCounterDisable=0 THEN
      APUchannels(n).LengthCounter = APUchannels(n).LengthCounter - 1
    END IF
  NEXT

  ' Sweeps (squares only)
  FOR n=0 TO 1
    IF APUchannels(n).SweepDelay > 0 THEN
      APUchannels(n).SweepDelay = APUchannels(n).SweepDelay - 1
    ELSE
      APUchannels(n).SweepDelay = APUchannels(n).SweepRate
      wl = APUchannels(n).WaveLength
      IF wl >= 8 AND APUchannels(n).SweepEnable<>0 AND APUchannels(n).SweepShift<>0 THEN
        s = wl \ (2 ^ APUchannels(n).SweepShift)
        ' Note: 2^SweepShift is not precalculated, because wl\(2^n) actually optimizes
        '       into wl>>n in QBC. It is faster than wl\n (integer division) would be.

        IF APUchannels(n).SweepDecrease<>0 THEN wl = wl + NOT(s) + n ELSE wl = wl + s
        IF wl < &H800 THEN APUchannels(n).WaveLength = wl
      END IF
    END IF
  NEXT

NoClockLength:
  ' 240/192 Hz events:
  ' Linear tick (triangle wave only)
  IF APUchannels(2).LengthCounterDisable<>0 THEN
    apu.LinearCounter = apu.LinearCounterInit
  ELSEIF apu.LinearCounter > 0 THEN
    apu.LinearCounter = apu.LinearCounter-1
  END IF
  ' Envelope tick (square and noise channels)
  FOR n=0 TO 3
    IF n<>2 AND APUchannels(n).EnvDecayDisable=0 THEN
      IF APUchannels(n).EnvDelay > 0 THEN
        APUchannels(n).EnvDelay = APUchannels(n).EnvDelay-1
      ELSE
        APUchannels(n).EnvDelay = APUchannels(n).EnvDecayRate
        IF APUchannels(n).Envelope > 0 OR APUchannels(n).EnvDecayLoopEnable<>0 THEN
          APUchannels(n).Envelope = (APUchannels(n).Envelope - 1) AND 15
        END IF
      END IF
    END IF
  NEXT
END SUB

FUNCTION APUtickSquare(c AS INTEGER, CyclesAccumulated AS INTEGER)
  DIM vol AS INTEGER, wl AS INTEGER

  vol = APUchannels(c).Level
  APUtickSquare = vol
  IF(apu.ChannelsEnabled AND (c+1))=0 THEN EXIT FUNCTION

  wl = (APUchannels(c).WaveLength + 1) * (2 * TurboFactor) + 1
  APUchannels(c).WaveCounter = APUchannels(c).WaveCounter - CyclesAccumulated
  WHILE APUchannels(c).WaveCounter <= 0
    APUchannels(c).WaveCounter = APUchannels(c).WaveCounter + wl
    IF wl >= 8 THEN
      APUchannels(c).phase = (APUchannels(c).phase * 2) AND &HFF
      IF APUchannels(c).phase = 0 THEN APuchannels(c).phase = 1
    END IF
  WEND

  IF ((APUchannels(c).SweepEnable=0 _
    OR APUchannels(c).SweepDecrease<>0 _
    OR wl + (wl \ (2& ^ APUchannels(c).SweepShift)) < &H800) _
   AND (APUchannels(c).DutyCycle AND APUchannels(c).phase))_
  OR APUchannels(c).LengthCounter=0 THEN
    vol = 0
  ELSE
    vol = APUchannels(c).Envelope
  END IF

  APUchannels(c).level = vol
  APUtickSquare        = vol
END FUNCTION

FUNCTION APUtickTriangle(CyclesAccumulated AS INTEGER)
  DIM vol AS INTEGER, wl AS INTEGER

  vol = APUchannels(2).Level
  APUtickTriangle = vol
  IF(apu.ChannelsEnabled AND 4)=0 THEN EXIT FUNCTION

  wl = APUchannels(2).WaveLength * TurboFactor + 1
  APUchannels(2).WaveCounter = APUchannels(2).WaveCounter - CyclesAccumulated
  WHILE APUchannels(2).WaveCounter <= 0
    APUchannels(2).WaveCounter = APUchannels(2).WaveCounter + wl
    IF APUchannels(2).LengthCounter<>0 AND apu.LinearCounter<>0 AND wl >= 3 THEN
      APUchannels(2).phase = APUchannels(2).phase + 1
    END IF
    vol = (APUchannels(2).phase AND 15)
    IF APUchannels(2).phase AND 16 THEN vol = vol XOR 15
  WEND
  APUchannels(2).level = vol
  APUtickTriangle      = vol
END FUNCTION

FUNCTION APUtickNoise(CyclesAccumulated AS INTEGER)
  DIM vol AS INTEGER, wl AS INTEGER, bit AS INTEGER

  vol = APUchannels(3).Level
  APUtickNoise = vol
  IF(apu.ChannelsEnabled AND 8)=0 THEN EXIT FUNCTION

  wl = APUnoisePeriods(apu.NoiseFreq) * TurboFactor :  IF wl = 0 THEN wl = 1
  APUchannels(3).WaveCounter = APUchannels(3).WaveCounter - CyclesAccumulated
  WHILE APUchannels(3).WaveCounter <= 0
    APUchannels(3).WaveCounter = APUchannels(3).WaveCounter + wl

    'Linear Feedback Shift Register.
    'Note: Not precalculating 2 or 64 into apu.NoiseType, or this division
    '      will not be converted into _SHR 6 and _SHR 1 respectively in QBC.
    IF apu.NoiseType THEN
      bit = apu.NoiseLFSR \ 64
    ELSE
      bit = apu.NoiseLFSR \ 2
    END IF
    apu.NoiseLFSR = (apu.NoiseLFSR \ 2) OR (&H4000 * ((apu.NoiseLFSR XOR bit)AND 1))
  WEND

  IF (apu.NoiseLFSR AND 1)<>0 OR (APUchannels(3).LengthCounter=0) THEN
    vol = 0
  ELSE
    vol = APUchannels(3).Envelope
  END IF
  APUchannels(3).level = vol
  APUtickNoise         = vol
END FUNCTION

FUNCTION APUtickDPCM(CyclesAccumulated AS INTEGER, w)
  DIM vol AS INTEGER, wl AS INTEGER
  ' vol can have values -2..129 in this function.

  vol = APUchannels(4).Level
  APUtickDPCM = vol
  IF(apu.ChannelsEnabled AND 16)=0 THEN EXIT FUNCTION

  wl = APUchannels(4).WaveLength * TurboFactor

  APUchannels(4).WaveCounter = APUchannels(4).WaveCounter - CyclesAccumulated
  DO WHILE APUchannels(4).WaveCounter <= 0
    APUchannels(4).WaveCounter = APUchannels(4).WaveCounter + wl
    IF wl = 0 THEN EXIT DO
    ' Nothing in sample buffer?
    IF APUchannels(4).phase = 0 THEN
      IF APUchannels(4).LengthCounter=0 AND apu.LoopEnabled<>0 THEN
        APUchannels(4).LengthCounter = apu.PCMlength
        apu.Address = apu.AddressInit 'Reload address
      END IF
      IF APUchannels(4).LengthCounter > 0 THEN ' Load next 8 bits if available
        DIM oldaddr AS INTEGER
        oldaddr = addr
        cpu.DMCdelay = 3 + w 'Insert a couple of delay cycles
        addr = apu.Address OR &H8000
        apu.Address = apu.Address+1
        apu.PCMbyte = RB 'Fetch byte
        addr = oldaddr
        ' Note: Is backing up the address necessary? Figure out if there's a way to avoid that.

        APUchannels(4).phase = &H80
        APUchannels(4).LengthCounter = APUchannels(4).LengthCounter-1
      ELSE 'Otherwise, disable channel or issuq IRQ
        IF apu.IRQenable THEN cpu.irq = cpu.irq OR &H80 'frame IRQ
        apu.ChannelsEnabled = apu.ChannelsEnabled AND NOT (2^4)
      END IF
    END IF
    ' Update the signal if sample buffer nonempty
    IF APUchannels(4).phase <> 0 THEN
      IF(apu.PCMbyte AND APUchannels(4).phase) THEN vol=vol+2 ELSE vol=vol-2
      APUchannels(4).phase = APUchannels(4).phase\2
      IF vol<0 THEN vol = 0 ELSE IF vol > &H7F THEN vol = &H7F
    END IF
  LOOP
  APUchannels(4).level = vol
  APUtickDPCM          = vol
END FUNCTION

FUNCTION APUmixFun!(m!, n!, d!)
  IF n! <> 0 THEN APUmixFun! = m! / n! ELSE APUmixFun! = d!
END FUNCTION

SUB APUtick(w)
  STATIC APUcycleCounter AS LONG, CyclesAccumulated AS INTEGER

  IF apu.FrameDelay = 0 THEN APUframeTick
  apu.FrameDelay = apu.FrameDelay - 1

  APUcycleCounter = APUcycleCounter + SampleRate
  IF CyclesAccumulated < &H7F00 THEN CyclesAccumulated = CyclesAccumulated + 1

  DIM a AS LONG, mix as SINGLE
  a = CLNG(1789800! * TurboFactor)
  IF APUcycleCounter >= a THEN
    APUcycleCounter = APUcycleCounter - a
    'If we're running too fast, skip some audio
    IF 1 >= 0.5 THEN EXIT SUB
  ELSEIF 1 > 0.1 THEN
    ' Don't mix audio, unless we're seriously short on audio
    EXIT SUB
  END IF

  'q0%, q1% = Tick square channels (0..15)
  'q2%      = Tick triangle channel (0..15)
  'q3%      = Tick noise channel (0..1)
  'q4%      = Tick PCM channel
  'q5%      = Tick cartridge audio
  q5% = 0

  mix =-0.5!+ APUmixFun!(95.88!,  100! + APUmixFun!(8128!, APUtickSquare(0, CyclesAccumulated) + APUtickSquare(1, CyclesAccumulated), -100!), 0!)
  mix = mix + APUmixFun!(159.79!, 100! + APUmixFun!(1!,    APUtickTriangle(CyclesAccumulated)/8227! + APUtickNoise(CyclesAccumulated)/12241! + APUtickDPCM(CyclesAccumulated,w)/22638!, -100), 0!)
  mix = mix + APUmixFun!(95.88!,  100! + APUmixFun!(32512!, (q5%), -100!), 0!)
  REM _SNDRAW mix

  CyclesAccumulated = 0
END SUB

SUB CartLoad(f$)
  DIM a AS LONG, b AS INTEGER, fd AS LONG
  DIM rom16count,vrom8count,ctrlbyte,vram1count
  PRINT "Loading ROM...";

  IF SwapFileHandle >= 0 THEN CLOSE SwapFileHandle

  fd = FREEFILE
  OPEN f$ FOR INPUT AS fd : CLOSE fd
  OPEN f$ FOR RANDOM ACCESS READ AS fd LEN=16

  FIELD #1, 16 AS bs
  GET #1 ' Read header

  IF MID$(bs, 1, 4) <> "NES"+CHR$(26) THEN ERROR 13: EXIT SUB

  b = ASC(MID$(bs,5,1)): rom16count = b
  b = ASC(MID$(bs,6,1)): vrom8count = b
  b = ASC(MID$(bs,7,1)): ctrlbyte   = b ' called "flags 6" on http://wiki.nesdev.com/w/index.php/INES
  b = ASC(MID$(bs,8,1)): MapperNum  = (b AND &HF0) OR (ctrlbyte \ 16)
  PRINT "iNES MAPPER NUMBER: ";MapperNum
  PRINT "PRG-ROM: "; (rom16count*16); " kB"
  PRINT "CHR-ROM: "; (vrom8count*16); " kB"

  prgSizePages = rom16count * 64 'number of 256-byte pages
  chrSizePages = vrom8count * 32 'number of 32-byte pages

  IF SwapROMfile THEN
    ' Leave the file open. The emulator will read sections from it while the game runs.
    SwapFileHandle = fd
    ' Remember the file begin offsets for PRG-ROM and CHR-ROM respectively.
    SwapPRGbasis   = 2
    SwapCHRbasis   = SwapPRGbasis + CLNG(rom16count) * CLNG(16384&\16)
    ' Resize these arrays to the given size in bytes, regardless of whether
    ' the array element size is INTEGER or INTEGER.
    a& = (&H8000& \ LEN(cpu.CycleCounter))-1: PRINT "PRG memory: Allocating ";a&+1;" bytes";CHR$(13)
    REDIM prgROM(0 TO a&) AS INTEGER
    a& = &H1FFF:                               PRINT "CHR memory: Allocating ";a&+1;" bytes";CHR$(13)
    REDIM chrROM(0 TO a&) AS INTEGER
    ' Total memory use of these arrays: 40 kB
    ' Set these banks to -1 so that we don't think we already loaded them
    FOR b=0 TO 7: chrBanks(b)=-1: prgBanks(b)=-1: NEXT
  ELSE
    vram1count = vrom8count*8
    IF vram1count = 0 THEN vram1count = 8': chrSizePages = 32

    a& = CLNG(rom16count) * 16384& - 1&: PRINT "PRG memory: Allocating ";a&+1;" bytes";CHR$(13)
    REDIM prgROM(0 TO a&) AS INTEGER
    a& = CLNG(vram1count) * 1024&  - 1&: PRINT "CHR memory: Allocating ";a&+1;" bytes";CHR$(13)
    REDIM chrROM(0 TO a&) AS INTEGER
    ' Note: The QuickBASIC IDE does not require a type in these REDIMs, and neither
    ' does QB64 nor QBC, but the QuickBASIC compiler does require them.

    ' Load the PRG-ROM contents, 16 bytes at time. With the GET command this
    ' is practically our only option, because we can only seek at record-size
    ' intervals, and the header is 16 bytes long.
    ' Note: For 512 kB ROM, this goes from 1 to 32768.
    FOR a=1 TO CLNG(rom16count) * CLNG(16384&\16)
      GET #1
      FOR b=1 TO 16: prgROM(a*16+b-17) = ASC(MID$(bs, b, 1)) : NEXT
    NEXT
    ' Load the CHR-ROM contents, 16 bytes at time
    FOR a=1 TO CLNG(vrom8count) * CLNG(8192&\16)
      GET #1
      FOR b=1 TO 16: chrROM(a*16+b-17) = ASC(MID$(bs, b, 1)) : NEXT
    NEXT
    CLOSE fd
  END IF

  SELECT CASE ctrlbyte AND 9
    CASE 8, 9: CartSetMirroring &o3210 'four-screen VRAM
    CASE 1:    CartSetMirroring &o1010 'VRAM: vert. mirroring / horizontal arrangement
    CASE ELSE: CartSetMirroring &o1100 'VRAM: horiz. mirroring / vertical arrangement
  END SELECT

  ' Set default memory mappings.
  CartSetCHR &H20, &H00, 0
  CartSetPRG &H40, &H40, 0
  CartSetPRG &H40, &H80, 0
  CartSetPRG &H40, &HC0,-1
  IF MapperNum = 1 THEN MapReg(0) = &H1F
  IF Mappernum = 9 THEN CartSetPRG &H20, &HA0,-3
  IF Mappernum = 41 THEN CartSetPRG &H80, &H80, 0
  IF MapperNum = 174 _
  OR MapperNum = 227 _
  OR MapperNum = 58 THEN CartSetPRG &H40, &HC0, 0: CartSetMirroring &o1010
  PRINT " done"
  EXIT SUB
END SUB

SUB CartSetMirroring(mode AS INTEGER)
  nta(0) = ((mode)     AND 7) * &H400
  nta(1) = ((mode\&o10) AND 7) * &H400
  nta(2) = ((mode\&o100) AND 7) * &H400
  nta(3) = ((mode\&o1000) AND 7) * &H400
END SUB

' PRG-ROM memory mapping function
SUB CartSetPRG(size AS INTEGER, baseaddr AS INTEGER, index AS INTEGER)
  DIM p,v,n,b,matloc&
  p = baseaddr \ prgGranularityPages
  v = (prgSizePages) + index * size

  WHILE (p < (baseaddr + size) \ prgGranularityPages) AND (p < (&H100 \ prgGranularityPages))
    v = v AND ((prgSizePages)-1)
    IF SwapROMfile = 0 THEN
      prgBanks(p) = CLNG(v) * &H100&
    ELSE
      IF prgBanks(p) <> v THEN
        prgBanks(p) = v
        GET SwapFileHandle, SwapPRGbasis + (CLNG(v) * CLNG(256\16)) - 1

        DEF SEG = VARSEG(prgROM(0))
        matloc& = ((p AND ((&H80\prgGranularityPages)-1)) * prgGranularity) + VARPTR(prgROM(0))
        '^ Note: For QuickBASIC, this only needs to be INTEGER,
        '        but in QBC it must be LONG, because VARSEG and VARPTR
        '        both return 32-bit integers which comprise the 64-bit
        '        memory address on x86_64.

        ' Read 8192 bytes from disk.
        FOR n=1 TO prgGranularity\16
          GET SwapFileHandle 'reads bs
          FOR b=1 TO 16
            POKE matloc&, ASC(MID$(bs,b,1))
            matloc&=matloc&+1
          NEXT
        NEXT
      END IF
    END IF

    p = p + 1
    v = v + prgGranularityPages
  WEND
END SUB

' CHR-ROM memory mapping function
SUB CartSetCHR(size AS INTEGER, baseaddr AS INTEGER, index AS INTEGER)
  DIM p,v,n,b,matloc%
  p = baseaddr \ chrGranularityPages
  v = (chrSizePages) + index * size

  WHILE (p < (baseaddr + size) \ chrGranularityPages) AND (p < (&H20 \ chrGranularityPages))
    v = v AND ((chrSizePages)-1)
    IF SwapROMfile = 0 THEN
      chrBanks(p) = CLNG(v) * &H100&
    ELSE
      IF chrBanks(p) <> v AND chrSizePages <> 0 THEN
        chrBanks(p) = v
        GET SwapFileHandle, SwapCHRbasis + (CLNG(v) * CLNG(256\16))-1

        ' Read 1024 bytes from disk.
        matloc% = (p * chrGranularity)AND &H1FFF
        FOR n=1 TO chrGranularity\16
          GET SwapFileHandle 'reads bs
          FOR b=1 TO 16
            chrROM(matloc%) = ASC(MID$(bs,b,1))
            matloc%=matloc%+1
          NEXT
        NEXT
      END IF
    END IF

    p = p + 1
    v = v + chrGranularityPages
  WEND
END SUB

' Here's the function that MemAccess() calls when Addr is neither in CPU's or PPU's own space.
' The game cartridge can decide what to do with the memory access.
' Usually it ends up reading the PRG-ROM, but sometimes it might read/write WRAM instead,
' or reprogram some memory mappings. The global "addr" still designates the memory address
' that is being accessed, and w=0 for read and w=1 for write.
SUB CartAccess(w)
  IF (addr AND &H8000) = 0 AND MapperNum <> 184 AND MapperNum <> 140 AND MapperNum <> 41 THEN
    IF addr >= &H6000 THEN
      ' WRAM support
      IF GraphicsSupport=0 AND w<>0 THEN PRINT CHR$(iobyte);
      IF w=0 THEN iobyte = WRAM(addr AND &H1FFF) ELSE WRAM(addr AND &H1FFF) = iobyte
      EXIT SUB
    END IF
    EXIT SUB
  END IF

  IF w = 0 THEN
    DIM rombyte AS INTEGER
    IF SwapROMfile THEN
      DEF SEG = VARSEG(prgROM(0))
      rombyte = PEEK( VARPTR(prgROM(0)) + (addr AND &H7FFF) )
    ELSE
      a& = addr
      rombyte = prgROM( prgBanks(a& \ prgGranularity) + (a& AND (prgGranularity-1)) )
    END IF

    iobyte = rombyte
    IF tracing>=3 THEN PRINT #2, USING "Read \  \ = \\"; HEXs$(CLNG(addr) AND &HFFFF&,4); HEXs$((iobyte),2)
    EXIT SUB
  END IF

  ' Note: QB fails to parse this syntax properly: test (x)*16

  ' Different cartridges have different on-board hardware.
  ' Do different things depending on the hardware (identified by MapperNum):
  SELECT CASE MapperNum
    CASE 0 ' NROM
      'nothing to do
    CASE 174: 'NTDEC 5-in-1
      CartSetCHR &H20, &H00, ((addr AND &H0E)\2)
      CartSetPRG &H40, &H80, ((addr AND &H70)\16)
      CartSetPRG &H40, &HC0, ((addr AND &H70)\16) + ((addr AND &H80)\&H80)
      CartSetMirroring &o1010 + (addr AND 1)*&o70
    CASE 225 'A few multigame carts
      CartSetCHR &H20, &H00, ((addr AND &H3F)) OR ((addr AND &H4000)\128)
      CartSetPRG &H40, &H80, (((addr AND &HFC0)\64) OR ((addr AND &H4000)\128))
      CartSetPRG &H40, &HC0, (((addr AND &HFC0)\64) OR ((addr AND &H4000)\128)) + 1 - ((addr AND &H1000)\&H1000)
      CartSetMirroring &o1010 + ((addr AND &H2000)\&H2000)*&o70
    CASE 201 'A few multigame carts
      CartSetCHR &H20, &H00, (addr AND &H0F)
      CartSetPRG &H80, &H80, (addr AND &H0F)
    CASE 200 'Some multigame carts
      CartSetCHR &H20, &H00, (addr AND &H07)
      CartSetPRG &H40, &H80, (addr AND &H07)
      CartSetPRG &H40, &HC0, (addr AND &H07)
      CartSetMirroring &o1010 + ((addr AND 8)\8)*&o70
    CASE 57 'Some multigame carts
      MapReg( (addr AND &H800)\&H800 ) = iobyte
      CartSetCHR &H20, &H00, ((MapReg(0)AND 7)OR(MapReg(1)AND 7))OR((MapReg(0)AND &H40)\8)
      CartSetPRG &H40, &H80, ((MapReg(1)AND &HE0)\32)
      CartSetPRG &H40, &HC0, ((MapReg(1)AND &HE0)\32) + ((MapReg(1) AND &H10)\&H10)
      CartSetMirroring &o1010 + ((MapReg(1) AND 8)\8)*&o70
    CASE 58 'Some multigame carts
      CartSetCHR &H20, &H00, ((addr AND &H38)\8)
      CartSetPRG &H40, &H80, (addr AND 7)
      CartSetPRG &H40, &HC0, (addr AND 7) + 1 - ((addr AND &H40)\&H40)
      CartSetMirroring &o1010 + ((addr AND &H80)\&H80)*&o70
    CASE 226 'Some multigame carts
      MapReg(addr AND 1) = iobyte
      CartSetPRG &H40, &H80, ((MapReg(0) AND &H1F) OR ((MapReg(0) AND &H80)\4) OR ((MapReg(1)AND 1)*&H40))
      CartSetPRG &H40, &HC0, ((MapReg(0) AND &H1F) OR ((MapReg(0) AND &H80)\4) OR ((MapReg(1)AND 1)*&H40)) + 1 - ((MapReg(0) AND &H20)\&H20)
      CartSetMirroring &o1010 + ((MapReg(0) AND &H40)\&H40)*&o70
    CASE 231 'Some multigame cart
      CartSetPRG &H40, &H80, (addr AND &H1E)
      CartSetPRG &H40, &HC0, (addr AND &H1E) + ((addr AND &H20)\32)
      CartSetMirroring &o1010 + ((addr AND &H80)\&H80)*&o70
    CASE 203 'Another multigame cart
      CartSetCHR &H20, &H00, (iobyte AND 3)
      CartSetPRG &H40, &H80, (iobyte\4)
      CartSetPRG &H40, &HC0, (iobyte\4)
    CASE 227 'Multigames
      CartSetMirroring &o1010 + ((addr AND 2)\2)*&o70
      ' O = addr & 0x080
      ' S = addr & 0x001             Used by in
      ' L = addr & 0x200             295-game cart
      ' OSL:      8000    C000
      ' 000=000   P       P&0x38     Galaxian
      ' 001=200   P       P|7        Contra (pages such as 24,25,26,27,30)
      ' 010=001   P&0x3E  P&0x38
      ' 011=201   P&0x3E  P|7
      ' 100=080   P       P          Any other game
      ' 101=280   P       P
      ' 110=081   P       P+1        Dig dug II
      ' 111=281   P       P+1
      a% = (((addr AND &H7C)\4) OR ((addr AND &H100)\8))
      'PRINT "OSL=";HEX$(addr AND &H281);", p=";a%;CHR$(13)
      CartSetPRG &H40, &H80, a%
      IF addr AND &H80 THEN
        CartSetPRG &H40, &HC0, a% + (addr AND 1) 'o=1, S=*, L=anything
      ELSEIF addr AND &H200 THEN
        CartSetPRG &H40, &HC0, a% OR 7           'o=0, S=anything, L=1
      ELSE
        CartSetPRG &H40, &HC0, a% AND &H38       'o=0, S=anything, L=0
      END IF
    CASE 41 ' Caltron 6-in-1
      IF (addr AND &HF800) = &H6000 THEN ' I/O @6000-67FF
        CartSetMirroring &o1010 + ((addr AND &H20)\&H20)*&o70
        CartSetPRG &H80, &H80, MapReg(0) AND 7
        MapReg(0) = addr AND 4
        MapReg(1) = (MapReg(1) AND 3) OR ((addr\2)AND &H0C)
      ELSEIF addr AND &H8000 THEN        ' I/O @8000-FFFF
        IF MapReg(0) THEN MapReg(1) = (MapReg(1) AND &H0C) OR (iobyte AND 3)
      END IF
      CartSetCHR &H20, &H00, MapReg(1)
    CASE 66 'Super Mario Bros + Duck Hunt two game cart
      CartSetCHR &H20, &H00, iobyte AND 3
      CartSetPRG &H80, &H80, (iobyte\16)AND 3
    CASE 140 'Same as 66, except that the writable range is 6000-7FFF
      IF (addr AND &HE000) = &H6000 THEN
        CartSetCHR &H20, &H00, iobyte AND 3
        CartSetPRG &H80, &H80, (iobyte\16)AND 3
      END IF
    CASE 2 ' UxROM: Rockman, Castlevania
      CartSetPRG &H40, &H80, iobyte
    CASE 3 ' CNROM: Kage, Solomon's Key
      CartSetCHR &H20, &H00, iobyte AND 3
    CASE 87 ' Goonies
      CartSetCHR &H20, &H00, iobyte\2
    CASE 89 ' Mitokoumon
      CartSetCHR &H20, &H00, ((iobyte AND &H07) + (iobyte AND &H80)\&H10)
      CartSetPRG &H40, &H80, ((iobyte AND &H70)\16)
      CartSetMirroring &o0000 + ((iobyte AND &H08)\&H08)*&o1111
    CASE 93 ' Sunsoft
      CartSetPRG &H40, &H80, ((iobyte AND &H70)\16)
    CASE 184 ' Sunsoft-1, Atlantis no Nazo (does not work yet)
      IF (addr AND &HE000) = &H6000 THEN
        CartSetCHR &H20, &H00, ((iobyte AND &H07))
        CartSetCHR &H20, &H10, ((iobyte AND &H70)\16)OR 4
      END IF
    case 71 'Micro Machines
      IF addr AND &H4000 THEN
        CartSetPrg &H40, &H80, iobyte
      END IF
    CASE 11 'Color Dreams
      CartSetPRG &H80, &H80, (iobyte AND 3)
      CartSetCHR &H20, &H00, iobyte \ &H10
    CASE 185 ' B-Wings and a few other games
      'FIXME: The copy protection thing is not implemented here, so the games will fail.
      CartSetCHR &H20, &H00, (iobyte AND 3) OR ((iobyte\4)AND &HC)
    CASE 7 ' AxROM: Rare games
      CartSetPRG &H80, &H80, iobyte AND &H0F
      CartSetMirroring &o1111 * ((iobyte \ 16) AND 1)
    CASE 34 ' BNROM
      CartSetPRG &H80, &H80, iobyte
    CASE 1 ' MMC1 (Rockman 2, Simon's Quest etc.)
      ' Registers:
      '   0 (8000..9FFF)
      '   1 (A000..BFFF)
      '   2 (C000..DFFF)
      '   3 (E000..FFFF)
      '   4 = bit counter
      '   5 = shift register
      config = 0
      IF iobyte AND &H80 THEN
        MapReg(0) = &H0C: config = 1
      ELSE
        MapReg(5) = MapReg(5) OR ((iobyte AND 1) * (2^MapReg(4)))
        MapReg(4) = MapReg(4) + 1
        config = MapReg(4) >= 5
        IF config THEN MapReg((addr AND &H6000) \ &H2000) = MapReg(5)
      END IF
      IF config THEN
        MapReg(5) = 0
        MapReg(4) = 0

        '00 -> 0000
        '01 -> 1111
        '10 -> 1100
        '11 -> 1010
        SELECT CASE MapReg(0) AND 3
          CASE 0: CartSetMirroring &o0000
          CASE 1: CartSetMirroring &o1111
          CASE 2: CartSetMirroring &o1010
          CASE 3: CartSetMirroring &o1100
        END SELECT
        IF MapReg(0) AND 16 THEN
          CartSetCHR &H10, &H00, MapReg(1)
          CartSetCHR &H10, &H10, MapReg(2)
        ELSE
          CartSetCHR &H20, &H00, MapReg(1)\2
        END IF
        SELECT CASE (MapReg(0)\4) AND 3
          '0,1: 32 kB mapping
          CASE 0, 1:  CartSetPRG &H80, &H80, (MapReg(3) AND &H0E) \ 2
          '2:   16 kB mapping at C000, 8000 is fixed in beginning
          CASE 2:     CartSetPRG &H40, &H80, 0
                      CartSetPRG &H40, &HC0, MapReg(3) AND &H0F
          '3:   16 kB mapping at 8000, C000 is fixed in end
          CASE 3:     CartSetPRG &H40, &H80, MapReg(3) AND &H0F
                      CartSetPRG &H40, &HC0, -1
        END SELECT
      END IF
    CASE 9 ' MMC2
      SELECT CASE (addr AND &H7000) \ &H1000
        CASE 2: CartSetPRG &H20, &H80, (iobyte AND &H0F)    'I/O @A000: 8 kB PRG bank select
        CASE 3: MapReg(2) = iobyte                          'I/O @B000: CHR select $0000 when MapReg(0)=0
        CASE 4: MapReg(3) = iobyte                          'I/O @C000: CHR select $0000 when MapReg(0)=1
        CASE 5: MapReg(4) = iobyte                          'I/O @D000: CHR select $1000 when MapReg(1)=0
        CASE 6: MapReg(5) = iobyte                          'I/O @E000: CHR select $1000 when MapReg(1)=1
        CASE 7: IF iobyte AND 1 THEN CartSetMirroring &o1100 ELSE CartSetMirroring &o1010
                                                            'I/O @F000: mirroring select
      END SELECT
      CartSetCHR &H10, &H00, MapReg(2 + MapReg(0))
      CartSetCHR &H10, &H10, MapReg(4 + MapReg(1))
    CASE 4 ' MMC3 (Super Mario Bros 3, Mega Man 3 etc.)
      ' Registers:
      '  0 = 2 kB CHR page 1
      '  1 = 2 kB CHR page 2
      '  2 = 1 kB CHR page 1
      '  3 = 1 kB CHR page 2
      '  4 = 1 kB CHR page 3
      '  5 = 1 kB CHR page 4
      '  6 = 8 kB PRG page 1 (at either 8000 or C000)
      '  7 = 8 kB PRG page 2 (at A000)
      '  8 = control register
      '  9 = IRQ reload value
      ' 10 = IRQ counter
      ' 11 = IRQ enable
      ' 12 = counter for PPU A12 low time
      config = MapReg(8)
      SELECT CASE (addr AND 1) + ((addr AND &H6000)\&H1000)
        CASE 0: config = iobyte               ' I/O @8000 : bank select
        CASE 1: MapReg(config AND 7) = iobyte ' I/O @8001 : bank data
        CASE 2:                               ' I/O @A000 : mirroring
                IF iobyte AND 1 THEN CartSetMirroring &o1100 ELSE CartSetMirroring &o1010
        CASE 3:                               ' I/O @A001 : PRG RAM protect, enable chip (TODO)
        CASE 4: MapReg(9) = iobyte            ' I/O @C000 : IRQ reload value
        CASE 5: MapReg(10) = 0                ' I/O @C001 : IRQ counter
        CASE 6: MapReg(11) = 0: cpu.irq = cpu.irq AND &HFE ' I/O @E000 : IRQ Disable & acknowledge any IRQ
        CASE 7: MapReg(11) = 1                ' I/O @E001 : IRQ enable
      END SELECT
      a% = (config AND &H80)\8 ' &H00 when zero, &H10 when nonzero
      CartSetCHR &H08, &H00 XOR a%, MapReg(0)\2 'At 0000 if bit zero, 1000 otherwise
      CartSetCHR &H08, &H08 XOR a%, MapReg(1)\2 'At 0800 if bit zero, 1800 otherwise
      CartSetCHR &H04, &H10 XOR a%, MapReg(2)   'At 1000 if bit zero, 0000 otherwise
      CartSetCHR &H04, &H14 XOR a%, MapReg(3)   'At 1400 if bit zero, 0400 otherwise
      CartSetCHR &H04, &H18 XOR a%, MapReg(4)   'At 1800 if bit zero, 0800 otherwise
      CartSetCHR &H04, &H1C XOR a%, MapReg(5)   'At 1C00 if bit zero, 0C00 otherwise
      a% = (config AND &H40) ' &H00 when zero, &H40 when nonzero
      CartSetPRG &H20, &H80 XOR a%, MapReg(6)   'At 8000 if bit zero, C000 otherwise
      CartSetPRG &H20, &HA0,          MapReg(7)   'At A000
      CartSetPRG &H20, &HC0 XOR a%, -2          'At C000 if bit zero, 8000 otherwise
      MapReg(8) = config
    CASE 10 ' MMC4
      SELECT CASE (addr AND &H7000) \ &H1000
        CASE 2: CartSetPRG &H40, &H80, (iobyte AND &H0F)    'I/O @A000: 16 kB PRG bank select
        CASE 3: MapReg(2) = iobyte                          'I/O @B000: CHR select $0000 when MapReg(0)=0
        CASE 4: MapReg(3) = iobyte                          'I/O @C000: CHR select $0000 when MapReg(0)=1
        CASE 5: MapReg(4) = iobyte                          'I/O @D000: CHR select $1000 when MapReg(1)=0
        CASE 6: MapReg(5) = iobyte                          'I/O @E000: CHR select $1000 when MapReg(1)=1
        CASE 7: IF iobyte AND 1 THEN CartSetMirroring &o1100 ELSE CartSetMirroring &o1010
                                                            'I/O @F000: mirroring select
      END SELECT
      CartSetCHR &H10, &H00, MapReg(2 + MapReg(0))
      CartSetCHR &H10, &H10, MapReg(4 + MapReg(1))
    CASE 5 'MMC5
      'unimplemented...
  END SELECT
END SUB

SUB CartTick
  SELECT CASE MapperNum
    CASE 9 ' MMC2
      SELECT CASE ppu.AddressLine AND &H3FFF
        CASE &H0FD8:           MapReg(0) = 0: CartSetCHR &H10, &H00, MapReg(2)
        CASE &H0FE8:           MapReg(0) = 1: CartSetCHR &H10, &H00, MapReg(3)
        CASE &H1FD8 TO &H1FDF: MapReg(1) = 0: CartSetCHR &H10, &H10, MapReg(4)
        CASE &H1FE8 TO &H1FEF: MapReg(1) = 1: CartSetCHR &H10, &H10, MapReg(5)
      END SELECT
    CASE 4 ' MMC3
      ' When A12 has been low long enough, a rising edge of
      ' A12 will trigger an increase in the scanline counter.
      IF ppu.AddressLine AND &H1000 THEN
        ' It's up now. Was it low long enough?
        IF MapReg(12) >= 8 THEN
          ' When the counter reaches zero, the counter will be reloaded with the reload-value
          ' and an IRQ will be generated.
          IF MapReg(10) = 0 THEN
            MapReg(10) = MapReg(9)
          ELSE
            MapReg(10) = MapReg(10)-1
            IF MapReg(10)=0 AND MapReg(11)<>0 THEN cpu.irq = cpu.irq OR 1 ' Activate IRQ
          END IF
          'oldcounter = MapReg(10)
          'IF oldcounter=0 THEN MapReg(10) = MapReg(9) ELSE MapReg(10) = MapReg(10)-1
          'IF oldcounter<>0 AND MapReg(10)=0 AND MapReg(11)<>0 THEN cpu.irq = cpu.irq OR 1 ' Activate IRQ
        END IF
        ' It's up now. Reset the "low" counter, so
        ' that we can only react on rising edges.
        MapReg(12) = 0
      ELSEIF MapReg(12) < 8 THEN
        ' Count how many ticks the A12 line was _low_.
        MapReg(12) = MapReg(12) + 1
      END IF
    CASE 10 ' MMC4
      SELECT CASE ppu.AddressLine AND &H3FFF
        CASE &H0FD0 TO &H0FDF: MapReg(0) = 0: CartSetCHR &H10, &H00, MapReg(2)
        CASE &H0FE0 TO &H0FEF: MapReg(0) = 1: CartSetCHR &H10, &H00, MapReg(3)
        CASE &H1FD0 TO &H1FDF: MapReg(1) = 0: CartSetCHR &H10, &H10, MapReg(4)
        CASE &H1FE0 TO &H1FEF: MapReg(1) = 1: CartSetCHR &H10, &H10, MapReg(5)
      END SELECT
  END SELECT
END SUB

FUNCTION HEXs$(value AS LONG, wid AS INTEGER)
  DIM s AS STRING
  s = HEX$(value)
  IF CINT(LEN(s)) >= wid THEN HEXs$ = s ELSE HEXs$ = STRING$(wid-LEN(s),"0") + s
END FUNCTION

SUB DisassemblyTrace(where AS INTEGER, op AS INTEGER)
  DIM b as STRING, e AS STRING, s AS STRING, m AS STRING, l AS STRING
  DIM d AS INTEGER, o AS INTEGER, t AS LONG
  DIM n AS INTEGER, dumpaddr AS INTEGER, a AS INTEGER
  IF op<0 THEN
    IF op=oRESET THEN s$="Resetting CPU"
    IF op=oNMI   THEN s$="Firing NMI"
    IF op=oIRQ   THEN s$="Firing IRQ"
    d=10
  ELSE
    d = CPUmodes(op)
    o = CPUops(op)
    s = MID$(OpcodeNames$, o*3+1, 3)
  END IF
  IF d=8 THEN d=14:  IF s="SAX" THEN s="SHA"
  IF d=15 THEN d=16: s = "SHA"
  IF d=7 THEN d=4:   s = "SHY"
  IF d=9 THEN d=14:  s = "SHX"
  IF s="JMI" THEN s="JMP": d=19
  IF s="JSR" THEN d=1
  IF s="RTS" OR s="RTI" THEN d=10
  IF s="BRK" THEN d=11

  SELECT CASE d
    CASE 11: n=1:  b="#$"
    CASE 12: n=-1: b="$"
    CASE 0: n=1: b="$"
    CASE 2: n=1: b="$":  e=",X"
    CASE 5: n=1: b="$":  e=",Y"
    CASE 13: n=1: b="($": e=",X)"
    CASE 16,17: n=1: b="($": e="),Y"
    CASE 1:     n=2: b="$"
    CASE 4,3:   n=2: b="$": e=",X"
    CASE 14,6:  n=2: b="$": e=",Y"
    CASE 19:    n=2: b="($": e=")"
  END SELECT

  m = ""
  FOR a=0 TO ABS(n)
    dumpaddr = where + a
    IF dumpaddr >= 0 AND dumpaddr < &H2000 THEN
      t = RAM(dumpaddr AND &H7FF)
    ELSE
      dumpaddr = dumpaddr AND &H7FFF
      IF SwapROMfile THEN
        DEF SEG = VARSEG(prgROM(0))
        t = PEEK( VARPTR(prgROM(0)) + (dumpaddr AND &H7FFF) )
      ELSE
        t = prgROM( prgBanks(dumpaddr \ prgGranularity) + (dumpaddr AND (prgGranularity-1)) )
      END IF
    END IF
    IF nestest THEN m = m + HEXs$((t), 2)+" " ELSE m = m + HEXs$((t), 2)
  NEXT
  IF nestest=0 THEN l = SPACE$(8) : LSET l = m : l = "|" + l + "|"

  'PRINT USING "op(###)m(##)o(##)"; op,CPUmodes(op),CPUops(op);

  l = l + s + " " + b
  FOR a=ABS(n) TO 1 STEP -1
    dumpaddr = where + a
    IF dumpaddr >= 0 AND dumpaddr < &H2000 THEN
      t = RAM(dumpaddr AND &H7FF)
    ELSE
      dumpaddr = dumpaddr AND &H7FFF
      IF SwapROMfile THEN
        DEF SEG = VARSEG(prgROM(0))
        t = PEEK( VARPTR(prgROM(0)) + (dumpaddr AND &H7FFF) )
      ELSE
        t = prgROM( prgBanks(dumpaddr \ prgGranularity) + (dumpaddr AND (prgGranularity-1)) )
      END IF
    END IF
    IF n<0 THEN 'relative addressing
      t = dumpaddr+1 + (t AND &H7F) - (t AND &H80)
      l = l + HEXs$(t,4)
    ELSE
      l = l + HEXs$(t,2)
    END IF
  NEXT
  l = l + e

  IF nestest=0 THEN
    PRINT #2, USING "\  \ A=\\ X=\\ Y=\\ P=\\ S=\\ Row ### Col ### &";_
              HEXs$(CLNG(where)AND &HFFFF&,4); HEXs$((cpu.A),2); HEXs$((cpu.X),2); HEXs$((cpu.Y),2);_
              HEXs$((Flags),2); HEXs$((cpu.S),2); ppu.Row, ppu.Column, l
  ELSE
    a = ppu.Row: IF a=261 THEN a=-1
    PRINT #2, USING "\  \  \        \\                              \A:\\ X:\\ Y:\\ P:\\ SP:\\ CYC:### SL:&";_
              HEXs$(CLNG(where)AND &HFFFF&,4); m; l; HEXs$((cpu.A),2); HEXs$((cpu.X),2); HEXs$((cpu.Y),2);_
              HEXs$(Flags OR &H20,2); HEXs$((cpu.S),2); ppu.Column; LTRIM$(STR$(a))
  END IF
END SUB

SUB PPUincrOAMposLo
  ppu.OAMposLo = (ppu.OAMposLo + 1) AND 3
END SUB
SUB PPUincrOAMposHi
  ppu.OAMposHi = (ppu.OAMposHi + 4) AND &HFC
END SUB
SUB PPUincrOAM2pos
  ppu.OAM2pos = (ppu.OAM2pos + 1) AND 31
END SUB
SUB PPUincrOAMpos
  ' Inc M, carry to N
  PPUincrOAMposLo
  IF ppu.OAMposLo = 0 THEN PPUincrOAMposHi
END SUB
FUNCTION PPUgetOAMpos
  PPUgetOAMpos = ppu.OAMposHi + ppu.OAMposLo
END FUNCTION

SUB PPUsetRowClass
  SELECT CASE ppu.Row
    CASE 0 TO 239: ppu.RowClass = 0*341: IF ppu.Show=0 THEN ppu.RowClass=2*341 'group 0 (or 2)
    CASE 261:      ppu.RowClass = 1*341: IF ppu.Show=0 THEN ppu.RowClass=8*341 'group 1 (or 8)
    CASE 240:      ppu.RowClass = 2*341 'group 2
    CASE 247:      ppu.RowClass = 3*341 'group 3
    CASE 241:      ppu.RowClass = 5*341 'group 5
    CASE 245,246:  ppu.RowClass = 6*341 'group 6
    CASE 244:      ppu.RowClass = 7*341 'group 7
    CASE ELSE:     ppu.RowClass = 4*341 'group 4
  END SELECT
END SUB

FUNCTION PPUgetVaddr
  PPUgetVaddr      = ppu.Xcoarse OR ppu.Ycoarse32 OR ppu.BaseNTA OR ((ppu.FineY AND 3) * &H1000)
END FUNCTION
FUNCTION PPUgetVaddr12bit
  PPUgetVaddr12bit = ppu.Xcoarse OR ppu.Ycoarse32 OR ppu.BaseNTA
END FUNCTION
FUNCTION PPUtestVaddrIs3Fxx
  PPUtestVaddrIs3Fxx = (ppu.BaseNTA OR ppu.Ycoarse32) >= &HF00 AND (ppu.FineY AND 3)=3
END FUNCTION

SUB PPUincrVaddrHoriz
  ppu.Xcoarse = (ppu.Xcoarse+1)AND 31: IF ppu.Xcoarse<>0 THEN EXIT SUB
  ppu.BaseNTA = ppu.BaseNTA XOR &H400
END SUB
SUB PPUincrVaddrVert
  ppu.FineY   = (ppu.FineY + 1)AND 7:  IF ppu.FineY<>0 THEN EXIT SUB
  ppu.Ycoarse = (ppu.Ycoarse+1)AND 31
  IF ppu.Ycoarse=30 THEN
    ppu.Ycoarse=0: ppu.BaseNTA = ppu.BaseNTA XOR &H800
  END IF
  ppu.Ycoarse32 = ppu.Ycoarse*32
END SUB
SUB PPUincrVaddr2007
  IF ppu.Inc=0 THEN ppu.Xcoarse = (ppu.Xcoarse+1)AND 31: IF ppu.Xcoarse<>0 THEN EXIT SUB
  ppu.Ycoarse = (ppu.Ycoarse+1)AND 31: ppu.Ycoarse32 = ppu.Ycoarse*32: IF ppu.Ycoarse<>0 THEN EXIT SUB
  ppu.BaseNTA = (ppu.BaseNTA+&H400)AND &HC00: IF ppu.BaseNTA<>0 THEN EXIT SUB
  ppu.FineY = (ppu.FineY+1)AND 7
END SUB
SUB PPUcopyVert
  ' Vert(v) = Vert(t)
  ppu.Ycoarse = ppu.YcoarseS
  ppu.Ycoarse32 = ppu.Ycoarse*32
  ppu.FineY   = ppu.FineYS
  ppu.BaseNTA = (ppu.BaseNTA AND &H400) OR (ppu.BaseNTAS AND &H800)
END SUB
SUB PPUcopyHoriz
  ' Horiz(v) = Horiz(t)
  ppu.Xcoarse = ppu.XcoarseS
  ppu.BaseNTA = (ppu.BaseNTA AND &H800) OR (ppu.BaseNTAS AND &H400)
END SUB
SUB PPUcopyVaddr
  ppu.Xcoarse = ppu.XcoarseS
  ppu.Ycoarse = ppu.YcoarseS
  ppu.Ycoarse32 = ppu.Ycoarse*32
  ppu.BaseNTA = ppu.BaseNTAS
  ppu.FineY   = ppu.FineYS
END SUB
SUB PPUshift
  ' Moves the tile and attribute shift-registers up by 1 bit.

  ' Fast way:
  'ppu.ShiftPat1  = 2*ppu.ShiftPat1
  'ppu.ShiftPat2  = 2*ppu.ShiftPat2
  'ppu.ShiftAttr1 = 2*ppu.ShiftAttr1
  'ppu.ShiftAttr2 = 2*ppu.ShiftAttr2
  ' But QuickBASIC IDE would give an "overflow error" for that.
  ' Doesn't happen in the standalone EXE though.

  ' This way avoids the "overflow error":
  DIM c%
  c% = (ppu.ShiftPat1 AND &H3FFF)*2: IF ppu.ShiftPat1 AND &H4000 THEN c%=c% OR &H8000
  ppu.ShiftPat1 = c%
  c% = (ppu.ShiftPat2 AND &H3FFF)*2: IF ppu.ShiftPat2 AND &H4000 THEN c%=c% OR &H8000
  ppu.ShiftPat2 = c%
  c% = (ppu.ShiftAttr1 AND &H3FFF)*2: IF ppu.ShiftAttr1 AND &H4000 THEN c%=c% OR &H8000
  ppu.ShiftAttr1 = c%
  c% = (ppu.ShiftAttr2 AND &H3FFF)*2: IF ppu.ShiftAttr2 AND &H4000 THEN c%=c% OR &H8000
  ppu.ShiftAttr2 = c%
  ' A shorter syntax to avoid the problem would be:
  '   ppu.ShiftPat1 = CSNG(CLNG(ppu.ShiftPat1)*2)
  ' because single->integer conversion is one of those rare situations in QuickBASIC
  ' where the range checking won't touch it. But this would be inefficient.
  '   Even this wouldn't work:  ppu.ShiftPat1 = CLNG(ppu.ShiftPat1)*2 AND &HFFFF
  '   because even though &FFFF evaluates into INTEGER -1, it would be first promoted
  '   into LONG for the AND operation. And using INT or CINT would generate the error.
END SUB
SUB PPUspriteEvaluation
  'Sprite evaluation for next scanline
  a% = OAM( PPUgetOAMpos ) ' Read OAM
  IF (ppu.OAMphase AND 7) = 2 THEN a% = a% OR 4 'Add sprite-0 flag, if Sprite0processed=false and it's phase 2
  IF(ppu.OAMphase AND SpriteTableFull)=0 THEN OAM2(ppu.OAM2pos) = a% ' Write OAM2
  SELECT CASE ppu.OAMphase AND 3
    '   LOOP:
    ' 0:   READ  OAM
    '      WRITE OAM2
    '      IF NOT Finished AND (OAM2byte in range)
    '        IF O=0 THEN SET SPoverflow
    '        incr M, O
    ' 1:     READ OAM
    '        WRITE OAM2
    '        incr M, O
    ' 2:     READ OAM
    '        WRITE OAM2
    '        incr M, O
    ' 3:     READ OAM
    '        WRITE OAM2
    '        incr M, O
    '        IF O=0 THEN OAM2writable=false
    '      ELSE
    '        IF O=0 THEN incr M
    '      incr N
    '      IF N=0 THEN Finished=true
    '
    ' OAMphase AND 4  = Sprite 0 has been processed
    ' OAMphase AND 8  = OAM2 is write-protected (and full)
    ' OAMphase AND 16 = Finished
    CASE 0:
            IF ppu.OAMphase<SpritesFinished AND((ppu.Row >= a%)AND(ppu.Row < (a%+ppu.SPsize)))THEN
              'Sprite is in range.
              IF(ppu.OAMphase AND SpriteTableFull)THEN ppu.SPoverflow = &H20
              CALL PPUincrOAMposLo: PPUincrOAM2pos: ppu.OAMphase = (ppu.OAMphase AND &H1C) OR 1
            ELSE
              'Sprite is not in range.
              ppu.OAMphase=ppu.OAMphase OR Sprite0Processed ' No longer sprite 0
              IF(ppu.OAMphase AND SpriteTableFull)THEN PPUincrOAMposLo ' buggy behavior
              GOTO OAMnextEntryPlease
            END IF
    CASE 1:   PPUincrOAMposLo: PPUincrOAM2pos: ppu.OAMphase = (ppu.OAMphase AND &H1C) OR 2
    CASE 2:   PPUincrOAMposLo: PPUincrOAM2pos: ppu.OAMphase = (ppu.OAMphase AND &H1C) OR 3
    CASE 3:   PPUincrOAMposLo: PPUincrOAM2pos: ppu.OAMphase = (ppu.OAMphase AND &H1C) OR 0
              ppu.OAMphase=ppu.OAMphase OR Sprite0Processed ' No longer sprite 0
              ' Third byte written. Is the OAM full now?
              IF ppu.OAM2pos=0 THEN ppu.OAMphase = ppu.OAMphase OR SpriteTableFull
            OAMnextEntryPlease:
              ' Next OAM entry please
              PPUincrOAMposHi
              ' Did we just wrap back to beginning of OAM? If so, set finished flag
              IF ppu.OAMposHi=0 THEN ppu.OAMphase=ppu.OAMphase OR SpritesFinished
  END SELECT
END SUB

SUB PPUaccess(w)
  IF w THEN
    ON (addr AND 7) GOTO write2001,nothing,write2003,write2004,write2005,write2006,write2007
    'GOTO write2000
    'write2000: ' write $2000
      ppu.Inc        = (ppuiobyte AND &H04)
      ppu.SPaddr     = (ppuiobyte AND &H08)*&H200 '((ppuiobyte \ &H08) AND 1) * &H1000
      ppu.BGaddr     = (ppuiobyte AND &H10)*&H100 '((ppuiobyte \ &H10) AND 1) * &H1000
      ppu.SPsize     = (ppuiobyte AND &H20)\4 + 8 '((ppuiobyte \ &H20) AND 1) * 8 + 8
     'ppu.Slave      = (ppuiobyte \ &H40) AND 1
      ppu.NMIenabled = (ppuiobyte \ &H80) AND 1
      ppu.BaseNTAS   = (ppuiobyte AND &H03) * &H400
      EXIT SUB
    write2001: 'write $2001
      ppu.Grayscale = &H3F - &HF * (ppuiobyte AND &H01) ' &H30 when grayscale, &H3F when normally
      ppu.ShowBG8   = (ppuiobyte AND &H02)
      ppu.ShowSP8   = (ppuiobyte AND &H04)
      ppu.ShowBG    = (ppuiobyte AND &H08)
      ppu.ShowSP    = (ppuiobyte AND &H10)
      ppu.EmphasisPhases = 0
      IF ppuiobyte AND &H20 THEN ppu.EmphasisPhases=ppu.EmphasisPhases OR ((&H3F03F& \ &H001) * &H40&)
      IF ppuiobyte AND &H40 THEN ppu.EmphasisPhases=ppu.EmphasisPhases OR ((&H3F03F& \ &H100) * &H40&)
      IF ppuiobyte AND &H80 THEN ppu.EmphasisPhases=ppu.EmphasisPhases OR ((&H3F03F& \ &H010) * &H40&)
      ppu.Show      = (ppu.ShowSP<>0) OR (ppu.ShowBG<>0)
      PPUsetRowClass
      EXIT SUB
    write2003: ' write $2003
      ppu.OAMposLo = ppuiobyte AND 3
      ppu.OAMposHi = ppuiobyte AND &HFC
      EXIT SUB
    write2004: ' write $2004
      a% = ppuiobyte
      IF ppu.OAMposLo = 2 THEN a% = a% AND &HE3
      OAM( PPUgetOAMpos ) = a%
      PPUincrOAMpos
      EXIT SUB
    write2005: ' write $2005
      IF ppu.OffsetToggle=0 THEN
        ppu.FineXS   = ppuiobyte AND 7
        ppu.FineXSdiv = 2& ^ (15-ppu.FineXS)
        ppu.XcoarseS = ppuiobyte \ 8
      ELSE
        ppu.FineYS   = ppuiobyte AND 7
        ppu.YcoarseS = ppuiobyte \ 8
      END IF
      ppu.OffsetToggle = ppu.OffsetToggle XOR 1
      EXIT SUB
    write2006: ' write $2006
      IF ppu.OffsetToggle=0 THEN
        ppu.YcoarseS = (ppu.YcoarseS AND &H07) OR ((ppuiobyte AND 3)*8)
        ppu.BaseNTAS = ((ppuiobyte \ 4) AND 3) * &H400
        ppu.FineYS   = (ppuiobyte \ &H10)AND 3
        'Note: ^This doesn't just leave the upper bit of FineYS untouched; it zeroes it.
        '      That is how it is supposed to go.
      ELSE
        ppu.XcoarseS = ppuiobyte AND 31
        ppu.YcoarseS = (ppu.YcoarseS AND &H18) OR (ppuiobyte \ 32)
        PPUcopyVaddr
        PRINT #2, USING "PPU 2006: Vaddr=\  \"; HEXs$((PPUgetVaddr),4)
      END IF
      ppu.OffsetToggle = ppu.OffsetToggle XOR 1
      EXIT SUB
    write2007: ' write $2007
      IF GraphicsSupport=0 AND ppuiobyte >= 32 AND ppuiobyte < 128 THEN PRINT CHR$(ppuiobyte);

      a% = PPUgetVaddr
      b% = a%
      'IF PPUtestVaddrIs3Fxx THEN
      IF (a% AND &H3F00) = &H3F00 THEN
        IF(b% AND 3)=0 THEN b% = b% AND 15
        PRAM(b% AND &H1F) = ppuiobyte AND &H3F
        ppu.AddressLine = a%
      ELSE
        ppu.AddressLine = a% OR &HC000
        ppu.ReadBuffer  = ppuiobyte OR &H100
      END IF
      IF tracing>0 THEN PRINT #2, USING "PPU 2007 write. Vaddr=\  \, line=\  \, buffer=\  \";_
                                  HEXs$((PPUgetVaddr),4),HEXs$((ppu.AddressLine),4),HEXs$((ppu.ReadBuffer),4)
    Incr2007:
      IF ppu.RowClass < 2*341 THEN PPUincrVaddrVert ELSE ppuincrVaddr2007
      EXIT SUB
  ELSE
    ON (addr AND 7) GOTO nothing,read2002,nothing,read2004,nothing,nothing,read2007
    nothing: EXIT SUB
    read2002: ' read $2002
      ppuiobyte = (ppuiobyte AND &H1F) OR ppu.SPoverflow OR ppu.SP0hit
      IF ppu.InVBlank AND 2 THEN ppuiobyte = ppuiobyte OR &H80
      ppu.InVBlank     = 0
      ppu.OffsetToggle = 0
      EXIT SUB
    read2004: ' read $2004
      a% = OAM( PPUgetOAMpos )
      'IF ppu.OAMposLo = 2 THEN a% = a% OR (ppuiobyte AND &H1C)
      ppuiobyte = a%
      EXIT SUB
    read2007: ' read $2007
      a% = PPUgetVaddr
      b% = a%
      'IF PPUtestVaddrIs3Fxx THEN
      IF (a% AND &H3F00) = &H3F00 THEN
        IF(b% AND 3)=0 THEN b% = b% AND 15
        ppuiobyte = (ppuiobyte AND &HC0) OR PRAM(b% AND &H1F)
        ppu.AddressLine = a%
      ELSE
        ppuiobyte = ppu.ReadBuffer AND &HFF
      END IF
      ppu.AddressLine = a% OR &H4000
      ppu.ReadBuffer  = ppuiobyte OR &H100
      IF tracing>0 THEN PRINT #2, USING "PPU 2007  read. Vaddr=\  \, line=\  \, buffer=\  \";_
                                  HEXs$((PPUgetVaddr),4),HEXs$((ppu.AddressLine),4),HEXs$((ppu.ReadBuffer),4)
      GOTO Incr2007
  END IF
END SUB

SUB PPUtickDoIO
  DIM a AS INTEGER, b AS INTEGER

  IF (ppu.AddressLine AND &H4000)=0 THEN EXIT SUB 'Nothing to do

  ' The PPU performs its memory I/O here.

  IF ppu.AddressLine AND &H2000 THEN
    a = ppu.AddressLine AND &H3FFF
    ' Note that 3000-3FFF is a mirror of 2000-2FFF.
    IF ppu.AddressLine AND &H8000 THEN
          NRAM( NTA((a \ ntaGranularity)AND 3) + (a AND (ntaGranularity-1)) ) = (ppu.ReadBuffer AND &HFF)
    ELSE
      b = NRAM( NTA((a \ ntaGranularity)AND 3) + (a AND (ntaGranularity-1)) )
    END IF
  ELSE
    IF SwapROMfile THEN
      IF ppu.AddressLine AND &H8000 THEN
            chrROM( ppu.AddressLine AND &H1FFF ) = (ppu.ReadBuffer AND &HFF)
      ELSE
        b = chrROM( ppu.AddressLine AND &H1FFF )
      END IF
    ELSE
      a = ppu.AddressLine AND &H3FFF
      IF ppu.AddressLine AND &H8000 THEN
            chrROM( chrBanks(a \ chrGranularity) + (a AND (chrGranularity-1)) ) = (ppu.ReadBuffer AND &HFF)
      ELSE
        b = chrROM( chrBanks(a \ chrGranularity) + (a AND (chrGranularity-1)) )
      END IF
    END IF
  END IF

  ppu.AddressLine = (ppu.AddressLine AND &H3F00)OR b
  IF ppu.ReadBuffer AND &H100 THEN ppu.ReadBuffer = b
  'PRINT #2, USING "PPU I/O: Row ### Col ### Show=## AddressLine=\  \ -> \  \, ReadBuffer=\  \"; ppu.Row,ppu.Column, ppu.Show, HEXs$((a),4),HEXs$((ppu.AddressLine),4),HEXs$(ppu.ReadBuffer,4)
END SUB

' PPUtick: Executes one tick of PPU clock.
SUB PPUtick
  CartTick

  ' On odd cycles, do possible I/O. This also deals with the buffered reads/writes of $2007!
  IF(ppu.Column AND 1)=0 THEN PPUtickDoIO

  ' Image starts at column 1.
  '  Sprite-0-hit is registered at column 2.
  '  Shifters begin shifting at column 2.
  '  Actual pixel is output at column 4.

  category% = ColumnCategories(ppu.Column + ppu.RowClass)

  IF category% AND 256 THEN
    'Columns 0..64: Clear OAM RAM
    ' On Odd tick  = Read byte from OAM, but force it as &HFF
    '    Even tick = Write byte into OAM2. Total 32 bytes written.
    ' For simplification, we just write a byte on every tick.
    ppu.OAMposLo=0
    ppu.OAMposHi=0
    ppu.OAMphase=0
    ppu.OAM2pos = (ppu.Column\2)AND 31
    OAM2(ppu.OAM2pos)=&HFF
  END IF
  IF category% AND 512 THEN
    ' Columns 65..256... On even ticks only, do sprite related activities
    PPUspriteEvaluation
  END IF
  IF category% AND 1024 THEN
    ' Push the current tile and attribute into the 32-bit shift register.
    ppu.ShiftPat1  = ppu.ShiftPat1 OR ppu.TilePat1
    ppu.ShiftPat2  = ppu.ShiftPat2 OR ppu.TilePat2
    IF ppu.TileAttr AND 1 THEN ppu.ShiftAttr1 = ppu.ShiftAttr1 OR &HFF
    IF ppu.TileAttr AND 2 THEN ppu.ShiftAttr2 = ppu.ShiftAttr2 OR &HFF
  END IF
  ON (category% \ &H800) GOTO setNTaddr,setATaddr,gotNTdata,gotATdata,_
                              setBGlo,setBGhi, gotBGlo,gotBGhi,_
                              setSPlo,setSPhi, gotSPlo,gotSPhi
  GOTO DoneColumns

setNTaddr: ppu.AddressLine = &H6000 OR PPUgetVaddr12bit:                                                      GOTO DoneColumns
setATaddr: ppu.AddressLine = &H63C0 OR ppu.BaseNTA OR (8*(ppu.Ycoarse\4)) OR (ppu.Xcoarse\4):                 GOTO DoneColumns
gotNTdata: ppu.TileNumber = (ppu.AddressLine AND &HFF) * 16:                                                  GOTO DoneColumns
gotATdata: ppu.TileAttr   = (ppu.AddressLine \ (2% ^ ((ppu.Xcoarse AND 2) + 2*(ppu.Ycoarse AND 2)))) AND 3: GOTO DoneColumns
setBGlo:   ppu.AddressLine = &H4000 OR ppu.BGaddr OR ppu.TileNumber OR ppu.FineY: GOTO DoneColumns
setBGhi:   ppu.AddressLine = &H4000 OR ppu.BGaddr OR ppu.TileNumber OR ppu.FineY OR 8: GOTO DoneColumns
gotSPlo:   'same as gotBGlo
gotBGlo:   ppu.TilePat1 = ppu.AddressLine AND &HFF: GOTO DoneColumns
gotBGhi:   ppu.TilePat2 = ppu.AddressLine AND &HFF: GOTO DoneColumns
  '+0: Y offset
  '+1: Tile index
  '+2: Attribute
  '+3: X offset
setSPhi:   ppu.AddressLine = &H4000 OR ppu.TileNumber OR 8: GOTO DoneColumns
setSPlo:
  ' We are at tick 5 now.
  ' Accuracy error: This part should have been done on tick 1:
  IF ppu.Column=261 THEN IF ppu.OAMphase AND SpriteTableFull THEN ppu.OAM3limit=8 ELSE ppu.OAM3limit = ppu.OAM2pos\4
  ppu.OAM2pos = (ppu.Column\8)AND 7
  ' Accuracy error: This part should have been done on tick 3:
  ' Copy attribute byte
  a% = OAM2(ppu.OAM2pos*4 + 2)
  ' Change the order of bits.
  ' Originally: 80=yflip, 40=xflip, 20=background, 04=sprite0, 03=color
  '      YXB..Zcc
  ' Change it such that color is in 0C.
  '      YXB1cc.Z
  a% = (a% AND &HE0) OR 16 OR (4*(a% AND 3)) OR ((a% AND 4)\4)
  OAM3Attr(ppu.OAM2pos) = a%
  ' Accuracy error: This part should have been done on tick 4:
  ppu.OAMposLo = 3
  OAM3x(ppu.OAM2pos) = &HFF
  IF ppu.OAM2pos < ppu.OAM3limit THEN OAM3x(ppu.OAM2pos) = OAM2(ppu.OAM2pos*4 + 3)
  ' This part belongs in tick 5:
  a% = ppu.Row - OAM2(ppu.OAM2pos*4 + 0) ' y offset
  c% = OAM2(ppu.OAM2pos*4 + 1) * &H10    ' bitmap memory offset

  IF (OAM3Attr(ppu.OAM2pos) AND &H80)<>0 THEN a% = a% XOR (ppu.SPsize-1)  ' Yflip
  IF ppu.SPsize=16 THEN
    ppu.TileNumber = (a% AND 7) OR (2*(a% AND 8)) OR (c% AND &HFE0) OR ((c% AND &H10) * &H100)
  ELSE
    ppu.TileNumber = (a% AND 7)                     OR c% OR ppu.SPaddr
  END IF
  ppu.AddressLine = &H4000 OR ppu.TileNumber
  GOTO DoneColumns
gotSPhi:
  ppu.TilePat2 = ppu.AddressLine AND &HFF
  IF ppu.OAM2pos < ppu.OAM3limit THEN
    a% = ppu.TilePat1
    b% = ppu.TilePat2
    ' If xflip is active, reverse the bits.
    IF OAM3Attr(ppu.OAM2pos) AND &H40 THEN
      IF LEN(a%) = 1 THEN
        ' It would be most efficient to do the bitswap to a 16-bit unit as whole.
        '     Input: FEDCBA9876543210
        '            FEDC----7654----
        '            ----BA98----3210
        '            BA98FEDC32107654
        '            BA--FE--32--76--
        '            --98--DC--10--54
        '            98BADCFE10325476
        '            9-B-D-F-1-3-5-7-
        '            -8-A-C-E-0-2-4-6
        '            89ABCDEF01234567
        '
        c& = b% * &H100& + a%
        c& = ((c& AND &HF0F0&)\16%) OR ((c& AND &H0F0F&)*16%)
        c& = ((c& AND &HCCCC&)\ 4%) OR ((c& AND &H3333&)* 4%)
        c& = ((c& AND &HAAAA&)\ 2%) OR ((c& AND &H5555&)* 2%)
        a% = c& AND &HFF%
        b% = c& \ 256&
      ELSE
        ' However, because of the lack of unsigned type and/or bitshifts in QuickBASIC,
        ' and the way that signed divisions work, this would require a 32-bit LONG type
        ' in QuickBASIC, and it would end up being 5 times slower (and longer code).
        ' Therefore, we do bit revision on both 8-bit components separately.
        '     Input:          76543210
        '     First set:      ----3210
        '                     7654
        '     First output:   32107654
        '     Second set:     32--76--
        '                     --10--54
        '     Second output:  10325476
        '     Third set:      1-3-5-7-
        '                     -0-2-4-6
        '     Third output:   01234567
        a% = ((a% AND &HF0%)\16%) OR ((a% AND &H0F%)*16%)
        a% = ((a% AND &HCC%)\ 4%) OR ((a% AND &H33%)* 4%)
        a% = ((a% AND &HAA%)\ 2%) OR ((a% AND &H55%)* 2%)
        b% = ((b% AND &HF0%)\16%) OR ((b% AND &H0F%)*16%)
        b% = ((b% AND &HCC%)\ 4%) OR ((b% AND &H33%)* 4%)
        b% = ((b% AND &HAA%)\ 2%) OR ((b% AND &H55%)* 2%)
      END IF
    END IF
    OAM3Tile1(ppu.OAM2pos) = a%
    OAM3Tile2(ppu.OAM2pos) = b%
  END IF
  'GOTO DoneColumns
DoneColumns:


  ' Determine what kind of signal to produce.
  ON category% AND 7 GOTO genSync,genBlack,genBurst,genPulse,genBorder,genGameActive,genGamePassive
  GOTO DoneGenSignal

genSync:  ppu.CurrentSignalMode = SignalSync: GOTO DoneGenSignal
genPulse: ppu.CurrentSignalMode = (PRAM(0) AND &H30) OR ppu.EmphasisPhases: GOTO DoneGenSignal
genBurst: ppu.CurrentSignalMode = SignalBurst: GOTO DoneGenSignal
genBlack: ppu.CurrentSignalMode = SignalBlack: GOTO DoneGenSignal

genBorder:
  a% = PRAM(0)
  IF PPUtestVaddrIs3Fxx THEN a% = PRAM(ppu.Xcoarse)
  ppu.CurrentSignalMode = (a% AND ppu.GrayScale) OR ppu.EmphasisPhases
  GOTO DoneGenSignal

genGamePassive:
  ppu.PixelQueue = (ppu.PixelQueue \ &H40&)
  GOTO SendPixel

genGameActive:
  ' Tile bits are: MSB is left, LSB is right.
  DIM pix AS INTEGER, showsp AS INTEGER
  pix = 0
  IF ppu.ShowBG AND (ppu.ShowBG8<>0 OR ppu.Column > 8) THEN
    ' Note: On QBC, this compiles nicely to a couple of fast bit-shifts.
    '       On QB64 (and QuickBASIC), not so much...
    '
    'a% = ((ppu.ShiftPat1a \ (2% ^ (7-ppu.FineXS)))AND 1) OR (2*((ppu.ShiftPat2a \ (2% ^ (7-ppu.FineXS)))AND 1))
    '
    'So what we do instead is this, even though it is slower on QBC:
    IF (ppu.ShiftPat1 OR ppu.ShiftPat2) AND ppu.FineXSdiv THEN
      IF ppu.ShiftPat1 AND ppu.FineXSdiv THEN pix = pix OR 1
      IF ppu.ShiftPat2 AND ppu.FineXSdiv THEN pix = pix OR 2
      IF ppu.ShiftAttr1 AND ppu.FineXSdiv THEN pix = pix OR 4
      IF ppu.ShiftAttr2 AND ppu.FineXSdiv THEN pix = pix OR 8
    END IF
  END IF

  IF ppu.Column < 256 THEN
    showsp = ppu.ShowSP AND (ppu.ShowSP8<>0 OR ppu.Column > 8)

    FOR spriteno=0 TO ppu.OAM3limit-1
      IF OAM3x(spriteno) <> 0 THEN
        OAM3x(spriteno) = (OAM3x(spriteno) - 1) AND &HFF
      ELSE
        a% = OAM3Tile1(spriteno)
        b% = OAM3Tile2(spriteno)
        both% = a% OR b%
        IF both% <> 0 THEN
          ' Load from sprite bitmap
          IF (showsp <> 0) AND ((both% AND &H80) <> 0) THEN
            'Sprite has pixel. Does the background have too?
            c% = OAM3Attr(spriteno)
            IF (pix AND 3)<>0 THEN
              'Yes. Is this sprite 0?
              IF (c% AND &H1) THEN ppu.SP0hit = &H40
              'Are we a behind-the-background sprite?
              IF (c% AND &H20)=0 THEN GOTO RenderSpritePixel
            ELSE
              'Background is blank. Render our pixel.
            RenderSpritePixel:
              pix = c% AND &H1C
              IF a% AND &H80 THEN pix = pix OR 1
              IF b% AND &H80 THEN pix = pix OR 2
            END IF
            ' Only process the first non-transparent sprite
            showsp = 0
          END IF
          OAM3Tile1(spriteno) = (a% * 2%) AND &HFF
          OAM3Tile2(spriteno) = (b% * 2%) AND &HFF
        END IF
      END IF
    NEXT
  END IF
  ppu.PixelQueue = (ppu.PixelQueue\&H40&) OR (PRAM(pix AND &H1F) * &H40000&)
  IF ppu.Column < 4 THEN GOTO DoneGenSignal
  'GOTO SendPixel
SendPixel:
  'ppu.CurrentSignalMode = (((ppu.Row*32)\240)AND 3) * &H10 + ((ppu.Column-4)*16\256) + &H40 * ((ppu.Row*8)\240)
  'IF RND<0.05 THEN
  '  ppu.CurrentSignalMode = INT(RND*&H40&)
  '  IF RND<0.5 THEN
  '    a% = INT(RND*8)
  '    IF a% AND 1 THEN ppu.CurrentSignalMode=ppu.CurrentSignalMode OR ((&H3F03F& \ &H001) * &H40&)
  '    IF a% AND 2 THEN ppu.CurrentSignalMode=ppu.CurrentSignalMode OR ((&H3F03F& \ &H100) * &H40&)
  '    IF a% AND 4 THEN ppu.CurrentSignalMode=ppu.CurrentSignalMode OR ((&H3F03F& \ &H010) * &H40&)
  '  END IF
  'END IF
  ppu.CurrentSignalMode = (ppu.PixelQueue AND ppu.Grayscale) OR ppu.EmphasisPhases
  IF GraphicsSupport=4 THEN PSET(ppu.Column, ppu.Row), &H040404 * (ppu.CurrentSignalMode AND 63)
  GOTO DoneGenSignal

DoneGenSignal:
  STATIC skipcounter AS INTEGER

  IF GraphicsSupport = 3 THEN
    SELECT CASE ppu.CurrentSignalMode
      CASE SignalSync:  rgb& = &HFF0000
      CASE SignalBlack: rgb& = &H000060
      CASE SignalBurst: rgb& = &HFF4000
      CASE ELSE:        rgb& = &H030303*(ppu.CurrentSignalMode AND &H3F)
    END SELECT
    'LINE(ppu.Column*ScanlineMultiple, ppu.Row*ScanlineMultiple)-((ppu.Column+1)*ScanlineMultiple-1,(ppu.Row+1)*ScanlineMultiple-1),rgb&,BF
    IF (ppu.Row MOD 10)=0 THEN rgb& = rgb& + &H008000&
    FOR a% = 1 TO ScanlineMultiple
      FOR b% = 1 TO ScanlineMultiple
        PSET(ppu.Column*ScanlineMultiple+a%-1,ppu.Row*ScanlineMultiple+b%-1), rgb&
    NEXT b%, a%
  ELSEIF GraphicsSupport >= 1 AND GraphicsSupport <> 4 THEN
    IF skipcounter = 0 THEN PPUrender ppu.CurrentSignalMode
  END IF

  ' Miscellaneous timed events
  ' On scanlines 0-239 and 261, the following events happen:
  '   On Column 8, 16, 24, ..., 256, and also 328, 336  (for a total of 34 times???)
  '           Inc Horiz(v)
  '   On Column 256
  '           Inc Vert(v)
  '   On Column 257
  '           Horiz(v) = Horiz(t)
  IF category% AND 8 THEN PPUincrVaddrHoriz 'IncH : increment Horiz of Vaddr
  IF category% AND 16 THEN PPUincrVaddrVert 'IncV : increment Vert of Vaddr
  IF category% AND 32 THEN PPUcopyHoriz 'CopyH : reset Horiz of Taddr to Vaddr
  IF category% AND 64 THEN PPUcopyVert 'CopyV  : reset Vert of Taddr to Vaddr
  IF category% AND 128 THEN PPUshift 'Shift (Reload shifter)

  IF ppu.InVBlank = 1 THEN ppu.InVBlank = 3
  IF ppu.InVBlank =-1 THEN ppu.InVBlank = 0
  SELECT CASE ppu.Column
    CASE 1:
      WHILE LEN(INKEY$): WEND ' Flush keyboard buffer
      IF ppu.Row = 241 THEN
        STATIC FrameCounter AS INTEGER
        STATIC TimingSum    AS SINGLE, PrevTimer AS SINGLE, SkipTrend AS SINGLE
        DIM CurTimer AS SINGLE, Rate AS DOUBLE, TargetRate AS DOUBLE
        ppu.InVBlank = 1

        ' Automatic framerate throttling
        IF FrameSkip = 0 THEN
          CurTimer = TIMER
          IF PrevTimer=0 THEN PrevTimer = CurTimer
          a% = 1 + UBOUND(FrameTimings,1) ' Number of frames whose average we're calculating
          TimingSum = TimingSum - FrameTimings(FrameCounter)
          FrameTimings(FrameCounter) = CurTimer - PrevTimer
          TimingSum = TimingSum + FrameTimings(FrameCounter)
          FrameCounter = (FrameCounter+1) MOD a%

          ' Calculate the framerate we are getting.
          ' Optimal value for single frame is 1 / 60.0988.
          ' The framerate we are getting is 1 / (TimingSum / a%)
          '                         i.e. a% / TimingSum
          Rate       = a% / TimingSum
          TargetRate = 60.098813897442292797# * TurboFactor
          'PRINT "Rate = ";Rate;" Timings=";CurTimer-PrevTimer;" sum=";TimingSum;" trend=";SkipTrend;CHR$(13)

          IF (Rate < TargetRate OR SkipTrend<1) AND (SkipTrend<AbsoluteMaximumFrameSkip) THEN
            i!=1
            IF Rate < TargetRate/2 THEN
              IF SkipTrend<100 THEN i!=1 ELSE IF SkipTrend<300 THEN i!=0.5 ELSE i!=0.3
            ELSE
              i!=0.1
            END IF
            SkipTrend=SkipTrend+i!
            IF SkipTrend >= MaxFrameSkipBeforeSlowingDown AND TurboFactor > 0.1 THEN TurboFactor = TurboFactor * 0.9
          ELSE
            SkipTrend   = SkipTrend - 0.1
            TurboFactor = TurboFactor * 1.1
          END IF
          IF Rate >= TargetRate*0.75 AND SkipTrend < GoodFrameSkipBeforeSpeedingUp AND TurboFactor < 1 THEN TurboFactor = TurboFactor * 1.1
          IF TurboFactor > 1 THEN TurboFactor = 1

          'IF Rate >= TargetRate * 1.5 THEN
          '  Running too fast. TODO: Implement some kind of delay.
          'END IF

          PrevTimer = CurTimer
        ELSE
          SkipTrend = FrameSkip
        END IF
        IF skipcounter<=0 THEN skipcounter=SkipTrend: REM display
        skipcounter=skipcounter-1
      END IF
      IF ppu.Row = 261 THEN
        ppu.InVBlank = -1: ppu.SPoverflow = 0: ppu.SP0hit = 0
      END IF
      ppu.Column = 2
    CASE 0, 2 TO 339 'IS <340
      ppu.Column = ppu.Column + 1
    CASE ELSE
      ppu.Column = 0
      IF ppu.Row < 261 THEN
        ppu.Row    = ppu.Row+1
      ELSE
        ppu.Row=0
        IF (ppu.FrameCount AND 1)=1 AND ppu.Show<>0 THEN ppu.Column = 1
        ppu.CycleCount = ppu.CycleCount MOD (12*8*5)

        IF tracing>=0 THEN
          FOR a%=0 TO 3
            PRINT #2, "NTA ";a%
            FOR b%=0 TO 29
              FOR c%=0 TO 31: PRINT #2, CHR$(NRAM(a% * &H400& + b%*32 + c%)); : NEXT
              PRINT #2, ""
            NEXT
          NEXT
          PRINT #2, "PRAM:": FOR c%=0 TO 31:PRINT #2, CHR$(PRAM(c%));:NEXT: PRINT #2, ""
          PRINT #2, "OAM:":  FOR c%=0 TO &HFF:PRINT #2, CHR$(OAM(c%));:NEXT: PRINT #2, ""
          PRINT #2, "OAM2:": FOR c%=0 TO &H1F:PRINT #2, CHR$(OAM2(c%));:NEXT: PRINT #2, ""
        END IF
        ppu.FrameCount = ppu.FrameCount + 1
        'IF ppu.FrameCount >= 300 THEN END
      END IF
      PPUsetRowClass
  END SELECT

  cpu.nmi = (cpu.nmi AND 6) OR -((ppu.InVBlank=3 OR ppu.InVBlank=1) AND ppu.NMIenabled<>0)

  ppu.CycleCount = ppu.CycleCount + 1
END SUB

' PPUrender: Generates eight half-cycles worth NTSC signal.
SUB PPUrender(mode AS LONG)
  DIM a AS INTEGER, v AS INTEGER, PhaseBitmask as INTEGER

  SELECT CASE mode
    CASE SignalSync
      FOR a=0 TO 7: TelevisionDecode SignalSyncLo: NEXT
    CASE SignalBlack
      FOR a=0 TO 7: TelevisionDecode SignalLuma1Lo: NEXT
    CASE SignalBurst
      PhaseBitmask = 2 ^ ((ppu.CycleCount*8 - 8) MOD 12)
      'No de-emphasis bits handling here
      FOR a=0 TO 7
        PhaseBitmask = PhaseBitmask+PhaseBitmask
        v = SignalBurstHi
        IF PhaseBitmask >= &H40 THEN
          IF PhaseBitmask = &H1000 THEN PhaseBitmask=1 ELSE v = SignalBurstLo
        END IF
        TelevisionDecode v
      NEXT
    CASE ELSE
      DIM emp AS INTEGER, lo AS INTEGER, hi AS INTEGER

      emp  = mode AND &H3F
      lo   = SignalLo(emp)
      hi   = SignalHi(emp)
      emp  = mode \ &H40
      PhaseBitmask = 2 ^ ((ppu.CycleCount*8 - (mode AND &H0F)) MOD 12)

      FOR a=0 TO 7
        PhaseBitmask = PhaseBitmask+PhaseBitmask
        v=hi
        IF PhaseBitmask >= &H40 THEN
          IF PhaseBitmask = &H1000 THEN PhaseBitmask=1 ELSE v=lo
        END IF

        IF PhaseBitmask AND emp THEN v = v - v\4 'Approximately 0.746

        TelevisionDecode v
      NEXT
  END SELECT
END SUB

' TelevisionDecode:
' For authenticity, we do the rendering using pure composite NTSC signal,
' without using any variables from the PPU; not even the Row and Column coordinates.
' Basically we are simulating a television here!
' This function is always called eight times per each PPUtick, i.e. 45 million times in second.
SUB TelevisionDecode(level AS INTEGER)
  STATIC SyncLength AS INTEGER, Waiting AS INTEGER, Previous AS INTEGER
  STATIC DecodePhase AS INTEGER, ColorPhase AS INTEGER
  STATIC DecodePhaseY AS INTEGER, DecodePhaseI AS INTEGER
  STATIC Phase2 AS INTEGER', Phase3 AS INTEGER, Phase4 AS INTEGER
  STATIC SumY AS INTEGER,SumI AS INTEGER, SumQ AS INTEGER
  STATIC CurX AS INTEGER, CurY AS INTEGER, PixelCarry AS INTEGER
  'STATIC SignalHistory(0 TO 11) -- doesn't work in QB64; made a shared variable instead.

  STATIC RecordedFrame AS STRING, Recording AS INTEGER, RecordingX AS INTEGER, RecordingY AS INTEGER
  IF Recording=0 THEN
    OPEN "ntsclog.bin" FOR OUTPUT AS #15
    RecordedFrame = SPACE$(3384& * 240)
    Recording = 1
  END IF

  'STATIC noisetimer#
  'noisetimer#=noisetimer# + 1e-3
  'level = level + (SGN(RND-.5)*RND*RND*RND*(5*COS(noisetimer#*1.4))) * SIN(noisetimer#)
  'IF RND < 1e-3 THEN level = level + 95*(RND-.5)

  IF GraphicsSupport=2 THEN
    STATIC counter AS INTEGER
    IF (counter AND 1)=0 THEN
      DIM xx,yy
      xx = ppu.Column*4+counter\2
      yy = ppu.Row*2
      PSET(xx,yy+0), &H010101 * (255*level\125)
      PSET(xx,yy+1), &H010101 * (255*level\125)
    END IF
    counter=(counter+1) AND 7
    EXIT SUB
  END IF

  DecodePhase  = DecodePhase-1:  IF DecodePhase<0  THEN DecodePhase =SignalBufferWidth-1
  DecodePhaseY = DecodePhaseY-1: IF DecodePhaseY<0 THEN DecodePhaseY=SignalBufferWidth-1
  DecodePhaseI = DecodePhaseI-1: IF DecodePhaseI<0 THEN DecodePhaseI=SignalBufferWidth-1

  IF level < 10 THEN ' Sync signal ( < 0.15 )
    SELECT CASE SyncLength
      ' A short sync (25*8 = 200)  signifies new scanline
      CASE 30
        IF Waiting=0 THEN
          ' Beginning of new scanline.
          IF GraphicsSupport=5 AND CurY < 240 THEN
            ' If we are in a VGA tweaked mode, send the
            ' rendered scanline to the display card now.
            waiting = CurY * 80 ' VGA memory address
            DEF SEG = &HA000
            FOR Phase2=0 TO 3   ' Phase2=Plane number
              OUT &H3C4, 2: OUT &H3C5, 2% ^ Phase2
              SumY=Phase2       ' Pixel array position
              FOR CurX=0 TO 79
                POKE waiting+CurX, mode13pixels(SumY)
                SumY=SumY+4
              NEXT
            NEXT
          END IF
          CurY=CurY+1
          Waiting=-1
          PixelCarry=0
          CurX=0
          RecordingX = 0
          RecordingY = RecordingY + 1
        END IF
        SyncLength = SyncLength + 1
      ' A long sync (318*8 = 2544) signifies vertical retrace
      CASE 1000
        CurY=0
        'static framelimit as long
        'framelimit=framelimit+1
        'if(framelimit >= 500) then end
        IF Recording AND 2 THEN
          PRINT #15, RecordedFrame;
          Recording = 1
          RecordingY = 0
          RecordingX = 0
        END IF
      CASE ELSE
        SyncLength = SyncLength + 1
    END SELECT
    ' Never interpret sync as video signal.
    EXIT SUB
  END IF
  ' Just in case there is noise, don't immediately zero the sync-counter
  ' when non-sync happens.
  IF SyncLength > 0 THEN SyncLength = SyncLength-1

  ' If we are waiting, look for two things:
  '    - Pulse. The pulse is anything that goes above colorburst level.
  '    - Colorburst. Basically do FFT (or something!) for the whole signal,
  '                  and try to (correctly) guess the phase of the signal.
  SELECT CASE Waiting
    CASE IS <0
      IF level >= 64 THEN ' >= 1.0
        ' Got the pulse!
        Waiting = Waiting - 1
        ' Did we get a wide enough pulse?
        IF Waiting <= -6 THEN
          Waiting = LeftDelay
          DecodePhase  = (DecodePhase + SignalBufferWidth - ColorPhase) MOD 12
          DecodePhaseY = (DecodePhase + SignalBufferWidth - YTuningQuality) MOD SignalBufferWidth
          DecodePhaseI = (DecodePhase + SignalBufferWidth -IQTuningQuality) MOD SignalBufferWidth
          SumY = 0
          SumI = 0
          SumQ = 0
        END IF
      ELSE
        ' Detect rising edges (any time it goes from <0.5 to >0.5)
        IF (level >= 32) AND (Previous < 32) THEN
          ' Take the average of several samples.
          'p = DecodePhase MOD 12
          'ColorPhase=(Phase2+Phase3+Phase4) \ 3
          'Phase2=Phase3:Phase3=Phase4:Phase4=p

          'Or, just take two samples and choose the former.
          ColorPhase=Phase2:Phase2=DecodePhase
        END IF
        Previous = level
      END IF
    CASE IS >0
      Waiting = Waiting-1
    CASE ELSE
      ' Actual rendering happens!

      ' Note: You can add/subtract a constant offset from "level",
      '       but it will not change the outcome at all.
      '       Basically the DC component of "level" is ignored alltogether.

      DIM oldspot1 AS INTEGER, oldspot2 AS INTEGER, spot1 AS INTEGER, spot2 AS INTEGER

      Recording = Recording OR 2
      IF 1 + RecordingX + RecordingY*3384 <= LEN(RecordedFrame) THEN
        ASC(RecordedFrame, 1 + RecordingX + RecordingY*3384) = level
        RecordingX = RecordingX + 1
      END IF

      oldspot1 = SignalHistory(DecodePhaseY)
      oldspot2 = SignalHistory(DecodePhaseI)
      SignalHistory(DecodePhase) = level

      spot1 = level - oldspot1
      spot2 = level - oldspot2

      SumY = SumY + spot1
      SumI = SumI + spot2 * ScaledSine(DecodePhase+3)
      SumQ = SumQ + spot2 * ScaledSine(DecodePhase+0)

      PixelCarry = PixelCarry + PixelCarryHi
      IF PixelCarry >= PixelCarryLo THEN
        PixelCarry = PixelCarry - PixelCarryLo
        IF CurX < ScreenWidth AND CurY*ScanlineMultiple < ScreenHeight THEN
          IF GraphicsSupport=5 THEN
            ' MODE 13

            ' 1 level:   0
            '     0
            ' 2 levels:  ((CurX XOR CurY) AND 1)
            '     01
            '     10
            ' 4 levels:  ((CurY AND 1)*3) XOR ((CurX AND 1)*2)
            '     02
            '     31
            ' 8 levels:  ((CurX AND 1)*4) XOR (CurX AND 2) XOR ((CurY AND 1)*3)
            '     03
            '     47
            '     21
            '     65
            ' 16 levels: (CurX AND 2) XOR ((CurY AND 2)*3\2) XOR ((CurY AND 1)*12) XOR ((CurX AND 1)*8)
            '     082A
            '     C4E6
            '     3B19
            '     F7D5
            xx = CurX AND 1
            yy = CurY AND 1
            mode13pixels(CurX) = YUVtoRGBpaletted(SumY,SumI,SumQ, (xx+xx) XOR (yy+yy+yy))
          ELSE
            xx = SumY
            FOR yy = 1 TO ScanlineMultiple
              PSET(CurX, CurY*ScanlineMultiple + yy-1), YUVtoRGB&(xx,SumI,SumQ)
              xx = xx - xx\10 'Fade the Y a bit: A subtle scanline effect (y *= 0.9)
            NEXT
          END IF
          CurX = CurX + 1
        END IF
      END IF
  END SELECT
END SUB

'FUNCTION ttt(t AS INTEGER)
'  STATIC mi,ma
'  IF t < mi THEN mi=t: PRINT "New mi: ";mi;CHR$(13)
'  IF t > ma THEN ma=t: PRINT "New ma: ";ma;CHR$(13)
'  'New ma: 291
'  'New mi: -92
'  ttt = t
'END FUNCTION

FUNCTION YUVtoRGB&(yin AS INTEGER, iin AS INTEGER, qin AS INTEGER)
  'DIM rv AS INTEGER, gv AS INTEGER, bv AS INTEGER
  'DIM r AS SINGLE, g AS SINGLE, b AS SINGLE
  'DIM y AS SINGLE, i AS SINGLE, q AS SINGLE

  'r = yin*9.05797e-4 + iin* 6.23769e-5 + qin* 4.10775e-5
  'g = yin*9.05797e-4 + iin*-1.8102e-5  + qin*-4.18769e-5
  'b = yin*9.05797e-4 + iin*-7.30267e-5 + qin* 1.12583e-4

  'y = yin / Ymultiplier
  'i = iin
  'q = qin
  'r = y + i * ( 0.946882!/IQmultiplier) + q * ( 0.623557!/IQmultiplier)
  'IF r < 1e-3 THEN rv = 0 ELSE IF r >= 1 THEN rv = 255 ELSE rv = CINT(255*EXP(GammaMultiplier*LOG(r))) 'r ^ (2.2/1.8)
  'g = y + i * (-0.274788!/IQmultiplier) + q * (-0.635691!/IQmultiplier)
  'IF g < 1e-3 THEN gv = 0 ELSE IF g >= 1 THEN gv = 255 ELSE gv = CINT(255*EXP(GammaMultiplier*LOG(g))) 'g ^ (2.2/1.8)
  'b = y + i * (-1.108545!/IQmultiplier) + q * ( 1.709007!/IQmultiplier)
  'IF b < 1e-3 THEN bv = 0 ELSE IF b >= 1 THEN bv = 255 ELSE bv = CINT(255*EXP(GammaMultiplier*LOG(b))) 'b ^ (2.2/1.8)

  ' Using integer arithmetic only, producings results in ColorTranslationTableLo..*Hi range:

  DIM ytmp
  ytmp = yin*13\75  'IntegerColorPrecision/Ymultiplier.
  '                  Maximum multiplication is 32767/(SignalBufferWidth-YTuningQuality)*(SignalLuma3Hi-SignalLuma1Lo)
  '                  which is 29.
  '
  ' For I & Q terms, maximum multiplication is 32767/((SignalBufferWidth-IQTuningQuality)*(SignalLuma3Hi-SignalLuma1Lo))
  '                  which is 1.3.
  YUVtoRGB& = TranslateColor((ytmp + iin\83    + qin\127 )) * &H010000& _
            + TranslateColor((ytmp + iin\-287  + qin\-124)) * &H0100& _
            + TranslateColor((ytmp + iin\-71   + qin\46  ))
END FUNCTION

FUNCTION YUVtoRGBpaletted(yin AS INTEGER, iin AS INTEGER, qin AS INTEGER, bayer AS INTEGER)
  'DIM rv AS INTEGER, gv AS INTEGER, bv AS INTEGER
  'DIM r AS SINGLE, g AS SINGLE, b AS SINGLE
  'DIM y AS SINGLE, i AS SINGLE, q AS SINGLE
  'y = yin / Ymultiplier
  'i = iin
  'q = qin
  'bay! = bayer / 4.0
  'r = y + i * ( 0.946882!/IQmultiplier) + q * ( 0.623557!/IQmultiplier)
  'IF r < 1e-3 THEN rv = 0 ELSE rv = CINT(bay! + 4*EXP(GammaMultiplier*LOG(r))): IF rv>4 THEN rv=4 'r ^ (2.2/1.8)
  'g = y + i * (-0.274788!/IQmultiplier) + q * (-0.635691!/IQmultiplier)
  'IF g < 1e-3 THEN gv = 0 ELSE gv = CINT(bay! + 5*EXP(GammaMultiplier*LOG(g))): IF gv>5 THEN gv=5 'g ^ (2.2/1.8)
  'b = y + i * (-1.108545!/IQmultiplier) + q * ( 1.709007!/IQmultiplier)
  'IF b < 1e-3 THEN bv = 0 ELSE bv = CINT(bay! + 7*EXP(GammaMultiplier*LOG(b))): IF bv>7 THEN bv=7 'b ^ (2.2/1.8)
  'YUVtoRGBpaletted = 16 + bv + gv*8 + rv*48

  'Observed limits for iin & qin: -6712..6762
  'Observed limits for yin:       -192..3000
  DIM ytmp
  ytmp = yin*13\75

  YUVtoRGBpaletted = TranslateRedBayer(  (ytmp + iin\83    + qin\127),  bayer) _
                   + TranslateGreenBayer((ytmp + iin\-287  + qin\-124), bayer) _
                   + TranslateBlueBayer( (ytmp + iin\-71   + qin\46),   bayer)
END FUNCTION
